// Maxwell (GM20B) shader translation to Metal Shading Language (macOS) or Vulkan GLSL (Windows; compiled to
// SPIR-V at runtime with shaderc). ShaderKey.glsl selects the dialect; the MSL output does not depend on it.
//
// GLSL contract (what the Vulkan renderer binds):
//  - `#version 460`, entry point `main`. Descriptor set: vertex 0, fragment 1, compute 0.
//  - hardware cbuf k -> binding k: `layout(std140, set=S, binding=k) uniform CB<k> { uvec4 cb<k>[N]; };`
//    (anonymous block). N = max(cbuf_size[k] / 16, highest constant-index vec4 + 1), and at least 4096 when
//    cbuf_dynamic has bit k (the renderer binds up to 64 KB). Register-indexed reads are clamped to N - 1.
//  - global memory (LDG/STG) -> binding GMEM_BUFFER_INDEX (17):
//    `layout(std430, set=S, binding=17) [readonly] buffer GMem { uint w[]; } gmem_;`, 32-bit words relative to
//    maxwell_gmem_base - or, with maxwell_gmem_window, to the start of the renderer's window onto the heap:
//    `uniform GBase { uvec4 gbase; };` at binding GBASE_BUFFER_INDEX (22) holds its offset from maxwell_gmem_base (.x)
//    and its size (.y); accesses outside it read 0 and store nothing.
//    With maxwell_gmem_windows = N > 1 there are N of them: window 0 at binding 17 (`gmem_`), window i at
//    GMEM_LOW_INDEX + i - 1 (`gmem<i>_`), and `uniform GBase { uvec4 gbase[N]; }` holds each one's offset (.x) and size
//    (.y) in 32-bit words (size 0: not there). gm_ld / gm_st / gm_and / gm_or find the one an address is in.
//    `readonly` unless the shader stores (needs vertexPipeline/fragmentStoresAndAtomics then);
//    byte / short stores are atomicAnd + atomicOr on the containing word.
//  - rscale table -> binding 18: `uniform RScale { vec4 rscale[65]; };` (std140, the MSL buffer 18 contents).
//  - texture slot i (ShaderInfo.tex[i]) -> binding 32 + i, a combined image sampler: sampler1D/2D/3D/Cube/
//    1DArray/2DArray/CubeArray, or its *Shadow variant when tex[i].shadow.
//  - vertex inputs `layout(location=i) in vec4|ivec4|uvec4 a<i>;` (key->attr_kind); varyings: location i =
//    generic attribute i, `vec4 v<i>` (fragment side flat / noperspective as in MSL); `invariant gl_Position`;
//    gl_PointSize when writes_point_size. Fragment outputs `layout(location=rt) out vec4|ivec4|uvec4 c<rt>;`,
//    gl_FragDepth when writes_depth.
//  - clip space exactly as the MSL output (key->flip_y / depth_minus_one epilogue unchanged): the renderer uses
//    a negative-height viewport so Vulkan matches Metal's y-up NDC, clip z in [0, 1].
//  - compute: `layout(local_size_x_id = 0, local_size_y_id = 1, local_size_z_id = 2) in;` (spec constants 0..2).
//  - extensions: GL_EXT_shader_explicit_arithmetic_types_int64 (64-bit carry / address math -> shaderInt64),
//    GL_KHR_shader_subgroup_basic/_shuffle/_shuffle_relative (SHFL, FSWZADD lane: fragment/compute subgroup
//    support), GL_EXT_texture_shadow_lod (explicit-LOD array / cube shadow lookups).
//  - not in GLSL: the maxwell_dbg_vs position dump (buffer 29) is MSL only.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { STAGE_VERTEX = 0, STAGE_FRAGMENT = 1, STAGE_GEOMETRY = 2, STAGE_TESS_CTRL = 3, STAGE_TESS_EVAL = 4,
       STAGE_COMPUTE = 5 };

enum { RT_KIND_DUAL = 3 };  // (ShaderKey.rt_kind[1])

enum { TEXTYPE_1D, TEXTYPE_2D, TEXTYPE_3D, TEXTYPE_CUBE, TEXTYPE_2D_ARRAY, TEXTYPE_CUBE_ARRAY, TEXTYPE_1D_ARRAY,
       TEXTYPE_BUFFER, TEXTYPE_2D_MS };

typedef struct {
    uint8_t attr_kind[32];  // vertex inputs: 0 float, 1 signed int, 2 unsigned int
    uint8_t rt_kind[8];     // fragment outputs: 0 float, 1 signed int, 2 unsigned int; rt_kind[1] = RT_KIND_DUAL (GLSL):
                            // dual-source blending into target 0, RT1's output is its second colour (location 0, index 1)
    bool depth_minus_one;   // NVN depth mode [-1,1]: remap clip z
    bool flip_y;            // lower-left window origin
    uint8_t x_mode;         // bit 0: mirror the image left to right (mirror mode's scene composite); bit 1 (vertex,
                            // GLSL): ultrawide edge stretch - clip x divided by rscale[0].x, vertices at the left /
                            // right edge (|x / w| > 0.995) put on the window's edge instead (Vulkan exec.c: UI boxed
                            // into the 16:9 middle); bit 2: the same up and down (a window taller than 16:9), clip y
                            // and rscale[0].y; bit 3: spread up and down there - what's past 0.33 of the box's half height
                            // moves out to the window's top or bottom as it is, what's between is drawn out to follow
                            // (the HUD's frame, the helmet's); bit 4: clip x and y times rscale[0].xy (the arm
                            // cannon at a field of view wider than the view's). (In the padding after flip_y: keys without it hash as before -
                            // shader caches stay valid.)
    uint8_t gs_follows;     // vertex, GLSL: a geometry shader takes the outputs (it does the clip space epilogue)
    uint32_t vs_out_mask;   // fragment: varyings the vertex shader provides (geometry: its inputs; fragment after a
                            // geometry shader: the geometry shader's outputs)
    uint8_t glsl;           // emit Vulkan GLSL (see the contract above) instead of MSL
    uint8_t gs_in;          // geometry: the input primitive - 0 points, 1 lines, 2 triangles, 3 lines with
                            // adjacency, 4 triangles with adjacency (the draw's)
    uint16_t layer_attr;    // vertex, GLSL: gl_Layer = int(the output attribute at this byte offset) - what the
                            // program's passthrough geometry shader would do (0: none)
    uint8_t gs_lib;         // GLSL, a geometry shader run by the vertex shader (no geometry shaders on the device:
                            // runtime/nvn/vulkan/exec.c gs_emul_sources). Geometry: only `void gs_main()`, its cbufs
                            // (gcb<i>, set 2) and outputs (gs_pos, gs_v<i>), no prelude; the caller defines gs_in_pos(i)
                            // / gs_in_v<i>(i) (an input vertex's) and gs_emit() / gs_end(). Vertex (with gs_follows): the
                            // entry point is vs_main(), the outputs are plain globals the geometry shader reads.
    uint8_t xfb;            // geometry, GLSL: transform feedback - each triangle its strips make is written to the
                            // bound buffer in the guest heap (gmem_), the words XfbMap lists per vertex, its slot taken
                            // from XfbCount (exec.c xfb_*); vertex: the program's (the geometry shader's key copies it).
                            // (Was the padding: keys without it hash as before.)
    uint16_t cb1_at;        // the stage's compiler constants (c1) are at the blob + cb1_at * 256, where the translation
                            // reads its BRX jump tables (maxwell_jump_tables); 0: not read. (In the padding after gs_lib:
                            // keys without it hash as before - shader records and caches stay valid.)
} ShaderKey;

typedef struct {
    uint32_t handle_offset;  // byte offset of the texture handle in the bound texture cbuf
    uint8_t type;            // TEXTYPE_*
    bool shadow, is_array, is_image, bindless;
    uint32_t bindless_cbuf, bindless_offset;
    // (GLSL) count > 1: an array of bindless textures (`ta<i>[count]`, indexed per pixel: nonuniformEXT), element k's
    // handle at bindless_offset + k * bindless_stride - a TEX.B handle from a record array (one per light)
    uint32_t count, bindless_stride;
} ShaderTexture;

typedef struct {
    int stage;
    char *msl;              // complete MSL or GLSL source (MSL entry "main0", GLSL "main"); NULL on failure
    uint32_t cbuf_mask;     // hardware constant buffers read
    uint32_t cbuf_size[18];
    uint32_t cbuf_dynamic;  // cbufs indexed with a register: bind the whole buffer
    int ntex;
    ShaderTexture tex[64];
    uint32_t attr_mask;     // vertex: input attributes; fragment: input varyings
    uint32_t out_mask;      // vertex: output varyings; fragment: render targets written
    bool writes_depth, uses_discard, writes_point_size;
    bool uses_gmem;         // global memory access: bind the guest heap at GMEM_BUFFER_INDEX
    bool uses_gmem_map;     // (GLSL compute only) gmem loads look their address up in GMap (uniform, binding
                            // GMAP_BUFFER_INDEX) and read GFast (storage, GFAST_BUFFER_INDEX) - a device-local copy of the
                            // dispatch's storage buffers - when found, stores too (copied back after the dispatch).
                            // runtime/nvn/vulkan/exec.c
    bool uses_gmem_store;   // writes global memory (STG)
    bool uses_rscale;       // reads the resolution-scale table (fragment/compute buffer 18): float4 [0] = render
                            // target scale, [1 + i] = allocation scale of texture i
    uint32_t local_mem;     // bytes of local memory
    uint32_t num_insts;
    int gs_emits;           // geometry: the vertices it emits (OUT), -1 when it branches (how many then: unknown)
    char error[256];        // set when translation fails
    // (GLSL) images written with SUST: storage image i at binding IMAGE_BINDING + i. Bound: the handle in the image
    // bindings (handle_offset as for textures); bindless: in cbuf bindless_cbuf at bindless_offset.
    int nimg;
    ShaderTexture img[8];
} ShaderInfo;

#define IMAGE_BINDING 100

// Global memory (LDG/STG) is addressed through one buffer that wraps the guest heap.
#define GMEM_BUFFER_INDEX 17
// (GLSL compute, Vulkan) the fast copy of a dispatch's storage buffers: its address table and its data
#define GMAP_BUFFER_INDEX 20
#define GFAST_BUFFER_INDEX 21
// (GLSL, maxwell_gmem_window) where the global memory buffer sits in the heap: gbase.x = its offset from
// maxwell_gmem_base, .y = its size (exec.c gmem_info: on macOS only the part holding the game's memory pools; where
// the heap is larger than the device's largest allocation, its top - exec.c gmem_windowed)
#define GBASE_BUFFER_INDEX 22
// (GLSL, maxwell_gmem_windows > 1) the windows after the first: bindings 25 to 31
#define GMEM_LOW_INDEX 25
#define GMEM_WINDOWS_MAX 8
// (GLSL geometry, ShaderKey.xfb) transform feedback: XfbCount { uint prims, written, bytes; } (storage: primitives
// made, written, bytes written) and XfbMap { uvec4 xfb_hdr; uvec4 xfb_map[XFB_WORDS / 4]; } (uniform: hdr.x = the
// buffer's start as a word of gmem_, .y = words per vertex, .z = primitives that fit; map[k] = output attribute (0x1c
// position, 0x20 + i generic i) << 2 | component of word k, 0xFFFFFFFF: zero)
#define XFB_BUFFER_INDEX 23
#define XFB_MAP_INDEX 24
#define XFB_WORDS 32
#define GMAP_MAX 16  // ranges in the table (GMap { uvec4 gmap[GMAP_MAX + 1]; }: [i] = addr lo, addr hi, size, word offset;
                     // [GMAP_MAX].x = count)
extern uint64_t maxwell_gmem_base, maxwell_gmem_size;
extern bool maxwell_gmem_window;  // (GLSL) global memory is a window onto the heap: GBase says where (set by the renderer)
extern int maxwell_gmem_windows;  // (GLSL, with it) how many windows: more than 1 where one buffer can't hold all the
                                  // game's memory pools (exec.c gmem_nwin); 0 or 1: one
extern bool maxwell_gmem_address;  // (GLSL, with it) the windows read by their device addresses, GBase's gbase[i].zw, in
                                   // place of storage buffers: exec.c vk_heap_share
extern bool maxwell_flat_stacks;  // (GLSL) the control flow stacks without arrays: Adreno backs a local array with a buffer
                                  // of several MB for each pipeline (1 GB for the 430 of two rooms)
extern bool maxwell_no_int64;  // (GLSL) the device has no shaderInt64: carries and addresses in pairs of 32-bit words
// (GLSL vertex, not before a geometry shader) the clip distances a shader writes (attributes 0x2c0 - 0x2dc) as
// gl_ClipDistance: the renderer sets it where the device has them (shaderClipDistance); else they're left out as before
extern bool maxwell_clip_distances;
// Debug: when translating the shader whose code starts at maxwell_dbg_code, output register
// maxwell_dbg_reg as captured after the instruction at maxwell_dbg_pc (greyscale, all targets).
extern const uint8_t *maxwell_dbg_code;
extern uint32_t maxwell_dbg_pc;
extern int maxwell_dbg_reg;
// Debug: the vertex shader at maxwell_dbg_vs writes each vertex's position to buffer 18 (slot iid*8+vid).
extern const uint8_t *maxwell_dbg_vs;
#define DBG_VS_BUFFER_INDEX 29

// code: shader binary (with the 0x50-byte SPH header for graphics stages)
ShaderInfo *maxwell_translate(const uint8_t *code, size_t max_size, int stage, const ShaderKey *key);
// The bytes of a graphics stage's blob from 0 that maxwell_translate reads (header, SPH, the instructions through the
// word its end scan stops at, and with key->cb1_at the jump tables in the constants after them): with the key, all a
// translation depends on - the same bytes give the same source, translated with that as max_size too
// (runtime/nvn/vulkan/exec.c's shader record). 0 if max_size has no room for code.
size_t maxwell_code_size(const uint8_t *code, size_t max_size, int stage, const ShaderKey *key);
// The bytes of the compiler constants (c1) a stage's BRX jump tables take, from c1's start - what a key's cb1_at lets the
// translation read to label just the tables' cases (translate.c); 0: no BRX, or one that isn't a jump table it knows.
uint32_t maxwell_jump_tables(const uint8_t *code, size_t max_size, int stage);
void maxwell_free(ShaderInfo *s);

// vsim.c: a straight-line vertex shader (attribute loads / stores, float MOV / ADD / MUL / FMA) run on the CPU, for
// where a draw's vertices land. Build: NULL for any other shader. Run: attr[i] = generic attribute i, cbuf[k] / its
// size = hardware constant buffer k (NULL: unbound); pos = the clip-space position; false if a read is out of range.
typedef struct VsSim VsSim;
VsSim *maxwell_vsim_build(const uint8_t *code, size_t max_size);
void maxwell_vsim_free(VsSim *s);
uint32_t maxwell_vsim_attrs(const VsSim *s);  // attributes read (bit i: attribute i)
uint32_t maxwell_vsim_cbufs(const VsSim *s);  // constant buffers read
bool maxwell_vsim_run(const VsSim *s, const float attr[32][4], const uint8_t *const cbuf[18], const uint32_t cbuf_size[18],
                      float pos[4]);
