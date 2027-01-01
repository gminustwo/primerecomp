// Vulkan backend for the NVN layer (Windows, Linux, and macOS through MoltenVK). It began as a port of LAS Recomp's Metal
// renderer: comments that compare with Metal refer to that.
// Files: device.c (instance, window, swapchain, present, screenshots, ImGui hooks), textures.c (images, uploads,
// views), exec.c (command execution: passes, draws, clears, copies, compute), shaders.c (GLSL -> SPIR-V, programs,
// pipelines). Mirrors the Metal backend's behaviour; differences are noted where they happen.
//
// Synchronisation model: every image lives in VK_IMAGE_LAYOUT_GENERAL, and a full memory barrier separates
// render passes, copies and dispatches (Metal tracks these hazards itself). Submissions are numbered; a timeline
// semaphore signals each number, which is what NVN fences (renderer_fence_seq / renderer_wait_seq) wait for.
#pragma once
#include <stdbool.h>
#include <stdint.h>
#ifdef __APPLE__
#define VK_ENABLE_BETA_EXTENSIONS  // (VK_KHR_portability_subset: MoltenVK, device.c)
#endif
// VKGL (the Makefile: Windows; Linux with VKGL=1): Vulkan functions through pointers (vkfn.h) - the system's loader or
// the Vulkan-on-OpenGL layer (runtime/nvn/gl). Elsewhere the program links the loader as before.
#if defined(VKGL) && !defined(VK_NO_PROTOTYPES)
#define VK_NO_PROTOTYPES
#endif
#include <vulkan/vulkan.h>
#ifdef VKGL
#include "vkfn.h"
#endif
#if __has_include(<vma/vk_mem_alloc.h>)
#include <vma/vk_mem_alloc.h>
#else
#include <vk_mem_alloc.h>  // (Debian / Ubuntu libvulkan-memory-allocator-dev)
#endif

#include "../nvn.h"
#include "../maxwell/shader.h"

void vk_device_fault_report(void);
#define VK_CHECK(x) do { VkResult r_ = (x); if (r_ != VK_SUCCESS) { if (r_ == VK_ERROR_DEVICE_LOST) vk_device_fault_report(); \
    FATAL("%s failed: %d (%s:%d)\n", #x, r_, __FILE__, __LINE__); } } while (0)

typedef struct {
    VkInstance inst;
    VkPhysicalDevice phys;
    VkDevice dev;
    VkQueue queue;
    uint32_t qfam;
    VmaAllocator vma;
    VkPhysicalDeviceProperties props;
    VkPipelineCache pcache;
    VkSemaphore timeline;      // value = last completed submission number
    VkCommandPool pool;        // render thread only
    bool custom_border, divisor, host_import;
    bool qsparse;       // the queue binds sparse memory (VK_QUEUE_SPARSE_BINDING_BIT)
    bool address;  // shaders may read a buffer by its device address (bufferDeviceAddress)
    bool lean_pipes;  // pipelines hold much memory: those out of use are freed (exec.c pipes_retire)
    bool flat_stacks;  // no local arrays in shaders (translate.c maxwell_flat_stacks)
    bool no_int64;  // no 64-bit integers in shaders (translate.c maxwell_no_int64)
    bool dmabuf_import;  // the guest heap as dma-bufs in a sparse buffer (exec.c gmem_import_dmabuf)
    uint64_t max_alloc;  // largest single allocation / buffer / storage buffer range (maxMemoryAllocationSize,
                         // maxBufferSize, maxStorageBufferRange): the heap window's most (exec.c gmem_want)
    bool output_layer;  // vertex shaders may write gl_Layer (shaderOutputLayer)
    bool tex_nonuniform;  // sampler arrays indexed per pixel (shaderSampledImageArrayNonUniformIndexing: the translator's
                          // bindless texture arrays; without it those programs are left out)
    bool occlusion_precise;  // occlusion queries count samples (occlusionQueryPrecise), not just any-passed
    bool geometry;  // geometry shaders (geometryShader): programs with one are translated with it (else exec.c gs_emul)
    bool clip_distance;  // gl_ClipDistance (shaderClipDistance): vertex shaders' clip distances kept (maxwell_clip_distances)
    int radv_rdna;  // Mesa's RADV on an RDNA 3 GPU: 3 (GFX11: NAVI3x, the 7x0M / 8x0M APUs), RDNA 4: 4 (GFX12: RX 9000), else 0.
                    // exec.c leaves out the game's FXAA passes there: the map's and the visor's glow's
    // Vulkan 1.1 / 1.2 drivers (compat.c): the version the device is used at, and which of the 1.2 / 1.3 parts the
    // backend relies on it has (core or as an extension). Without one, compat.c does the same another way.
    uint32_t api;        // VK_API_VERSION_1_1 .. 1_3
    bool dyn_rendering;  // dynamic rendering; else render passes and framebuffers
    bool sync2;          // synchronization2; else the original barriers and submits
    bool eds;            // extended dynamic state 1 and 2; else that state is part of each pipeline (exec.c DynKey)
    bool timeline_sem;   // timeline semaphores; else a fence per submission stands in for the timeline
    bool mirror_clamp;   // VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE (else mirrored repeat)
    bool demote;         // shaderDemoteToHelperInvocation: older SPIR-V's discard made a demote (shaders.c with_demote)
    bool gl;             // the device is the Vulkan-on-OpenGL layer (runtime/nvn/gl): Video > Graphics API, or no Vulkan
    // window
    VkSurfaceKHR surface;
    VkSwapchainKHR swapchain;
    VkFormat sc_format;
    VkColorSpaceKHR sc_colorspace;
    VkFormat sdr_format;   // the SDR swapchain's format: ImGui draws in it (in an HDR frame, into an image of its own)
    bool colorspace_ext;   // VK_EXT_swapchain_colorspace: HDR swapchains can be made
    bool hdr_offered;      // the window's surface lists an HDR format (the Video tab says so)
    int hdr_out;           // HDR_OUT_*: the swapchain is HDR, and how (hdr.c)
    VkExtent2D sc_extent;
    uint32_t sc_count;
    VkImage sc_images[8];
    VkImageView sc_views[8];
} VkG;
extern VkG g_vk;

// ---- Vulkan 1.1 / 1.2 drivers (compat.c)
// The backend calls the Vulkan 1.3 functions below by their core names. These macros send them to the device's own
// functions (core, or the KHR / EXT ones) when it has them, else to compat.c's stand-ins: barriers and submits in
// the original form, a fence per submission for the timeline semaphore, and no-ops for the extended dynamic state
// (the state is then baked into pipelines). Pipelines get a render pass where there's no dynamic rendering, and a
// destroyed image view takes its framebuffers along.
typedef struct {
    PFN_vkCmdPipelineBarrier2 CmdPipelineBarrier2;
    PFN_vkQueueSubmit2 QueueSubmit2;
    PFN_vkCmdWriteTimestamp2 CmdWriteTimestamp2;
    PFN_vkWaitSemaphores WaitSemaphores;
    PFN_vkGetSemaphoreCounterValue GetSemaphoreCounterValue;
    PFN_vkCmdBeginRendering CmdBeginRendering;
    PFN_vkCmdEndRendering CmdEndRendering;
    PFN_vkCmdSetCullMode CmdSetCullMode;
    PFN_vkCmdSetFrontFace CmdSetFrontFace;
    PFN_vkCmdSetPrimitiveTopology CmdSetPrimitiveTopology;
    PFN_vkCmdSetDepthTestEnable CmdSetDepthTestEnable;
    PFN_vkCmdSetDepthWriteEnable CmdSetDepthWriteEnable;
    PFN_vkCmdSetDepthCompareOp CmdSetDepthCompareOp;
    PFN_vkCmdSetStencilTestEnable CmdSetStencilTestEnable;
    PFN_vkCmdSetStencilOp CmdSetStencilOp;
    PFN_vkCmdSetDepthBiasEnable CmdSetDepthBiasEnable;
    PFN_vkCmdSetPrimitiveRestartEnable CmdSetPrimitiveRestartEnable;
    PFN_vkCmdSetRasterizerDiscardEnable CmdSetRasterizerDiscardEnable;
} VkFns;
extern VkFns g_vkf;
void vk_compat_load(void);  // (device.c, once the device is made) fills g_vkf
const char *vk_compat_summary(void);  // what runs another way on this device, for the log ("" when nothing)
// Begin rendering. formats: the color attachments' formats (VK_FORMAT_UNDEFINED where there's no view), ds: the depth /
// stencil attachment's, samples: theirs - what a render pass needs where there's no dynamic rendering.
void vk_begin_rendering(VkCommandBuffer cb, const VkRenderingInfo *ri, const VkFormat *formats, VkFormat ds, uint32_t samples);
void vk_end_rendering(VkCommandBuffer cb);
// The render pass a pipeline made for these attachments is compatible with (render passes only: ImGui's pipelines)
VkRenderPass vk_compat_render_pass(uint32_t ncolor, const VkFormat *formats, VkFormat ds, uint32_t samples);
VkResult vk_compat_create_graphics_pipelines(VkDevice dev, VkPipelineCache cache, uint32_t n,
                                             const VkGraphicsPipelineCreateInfo *ci, const VkAllocationCallbacks *a,
                                             VkPipeline *out);
void vk_compat_destroy_image_view(VkDevice dev, VkImageView v, const VkAllocationCallbacks *a);
#ifndef VK_COMPAT_IMPL
#define vkCmdPipelineBarrier2(...) g_vkf.CmdPipelineBarrier2(__VA_ARGS__)
#define vkQueueSubmit2(...) g_vkf.QueueSubmit2(__VA_ARGS__)
#define vkCmdWriteTimestamp2(...) g_vkf.CmdWriteTimestamp2(__VA_ARGS__)
#define vkWaitSemaphores(...) g_vkf.WaitSemaphores(__VA_ARGS__)
#define vkGetSemaphoreCounterValue(...) g_vkf.GetSemaphoreCounterValue(__VA_ARGS__)
#define vkCmdSetCullMode(...) g_vkf.CmdSetCullMode(__VA_ARGS__)
#define vkCmdSetFrontFace(...) g_vkf.CmdSetFrontFace(__VA_ARGS__)
#define vkCmdSetPrimitiveTopology(...) g_vkf.CmdSetPrimitiveTopology(__VA_ARGS__)
#define vkCmdSetDepthTestEnable(...) g_vkf.CmdSetDepthTestEnable(__VA_ARGS__)
#define vkCmdSetDepthWriteEnable(...) g_vkf.CmdSetDepthWriteEnable(__VA_ARGS__)
#define vkCmdSetDepthCompareOp(...) g_vkf.CmdSetDepthCompareOp(__VA_ARGS__)
#define vkCmdSetStencilTestEnable(...) g_vkf.CmdSetStencilTestEnable(__VA_ARGS__)
#define vkCmdSetStencilOp(...) g_vkf.CmdSetStencilOp(__VA_ARGS__)
#define vkCmdSetDepthBiasEnable(...) g_vkf.CmdSetDepthBiasEnable(__VA_ARGS__)
#define vkCmdSetPrimitiveRestartEnable(...) g_vkf.CmdSetPrimitiveRestartEnable(__VA_ARGS__)
#define vkCmdSetRasterizerDiscardEnable(...) g_vkf.CmdSetRasterizerDiscardEnable(__VA_ARGS__)
#define vkCreateGraphicsPipelines(...) vk_compat_create_graphics_pipelines(__VA_ARGS__)
#define vkDestroyImageView(...) vk_compat_destroy_image_view(__VA_ARGS__)
// (begin and end rendering by vk_begin_rendering / vk_end_rendering: a render pass needs the formats)
#define vkCmdBeginRendering(...) vk_begin_rendering_needs_formats
#define vkCmdEndRendering(...) vk_end_rendering(__VA_ARGS__)
#endif

// ---- submissions (exec.c)
// Work is recorded into the current command buffer; uploads go into a separate one that runs first.
VkCommandBuffer vk_cmd(void);         // current command buffer (outside any rendering unless exec.c began one)
VkCommandBuffer vk_upload_cmd(void);  // upload command buffer of the pending submission
uint64_t vk_pending_seq(void);        // number the pending submission will get
uint64_t vk_completed_seq(void);
void vk_wait_seq(uint64_t seq);
VkFormat vk_depth24_stencil8(void);  // (textures.c) NVN's DEPTH24_STENCIL8 on this device: D24S8, or D32S8 (AMD)
void vk_full_barrier(VkCommandBuffer cb);
void vk_end_pass(void);
void vk_submit_extra(VkSemaphore wait, VkSemaphore signal, VkCommandBuffer extra);  // submit + one more cb (present)

// Transient GPU-visible memory that lives until the submission it was allocated for completes.
typedef struct { VkBuffer buf; uint64_t off; void *ptr; } VkSpan;
VkSpan vk_transient(uint64_t size, uint64_t align);
VkSpan vk_transient_copy(const void *data, uint64_t size, uint64_t align);
VkSpan vk_readback(uint64_t size);  // host-cached GPU -> CPU staging (read right after the copy completes)
bool vk_transient_sysmem(void);  // the ring has a chunk in system memory (no resizable BAR)
// device-local memory for the submission being recorded, GPU access only (ptr NULL; buf NULL: no memory)
VkSpan vk_gpu_scratch(uint64_t size, uint64_t align);
VkDescriptorSet vk_alloc_set(VkDescriptorSetLayout layout);
void vk_layout_needs(VkDescriptorSetLayout l, uint32_t need[8]);  // (shaders.c: how many of each descriptor type)

// ---- ASTC decoded on the GPU (astc_gpu.c), for GPUs without ASTC: a span of the transient ring holds the blocks
// and the RGBA8 texels they decode to
bool vk_astc_gpu_ready(void);  // false: decode on the CPU (no compute decoder, or LARECOMP_ASTC_CPU)
uint64_t vk_astc_gpu_align(void);  // the span's alignment
void vk_astc_gpu_bind(VkCommandBuffer cb, VkBuffer buf, uint64_t off, uint64_t size);
void vk_astc_gpu_dispatch(VkCommandBuffer cb, uint64_t in_off, uint64_t out_off, uint32_t w, uint32_t h, uint32_t bw,
                          uint32_t bh, bool srgb);  // offsets from the span's start
void vk_astc_gpu_stage(VkCommandBuffer cb, VkSpan from, VkSpan to, uint64_t size);  // blocks -> GPU scratch, then decode
void vk_astc_gpu_barrier(VkCommandBuffer cb);  // the dispatches' texels -> the copies that read them
void vk_astc_gpu_selftest(void);  // LARECOMP_ASTC_SELFTEST
void vk_astc_gpu_check_note(const uint8_t *blocks, uint32_t w, uint32_t h, uint32_t bw, uint32_t bh, bool srgb);
void vk_astc_gpu_check_run(void);  // LARECOMP_ASTC_CHECK: after a present

// ---- textures (textures.c)
typedef struct TexBackend {
    VkImage image;
    VmaAllocation mem;
    VkFormat format;
    VkImageViewType base_type;
    uint32_t width, height, depth, layers, levels, samples;
    VkImageAspectFlags aspect;
    bool gpu_owned, uploaded, dynamic;
    uint64_t data_hash, sample_hash, checked_frame, full_frame;
    uint64_t hash_ticket;  // a first upload's data_hash still being worked out by a fill thread (textures.c tex_fill)
    uint32_t wgen;  // page write tracking generation at the last upload check (textures.c)
    bool scalable, presented;
    uint32_t rs_gen;  // the output scale's generation it was last checked at (textures.c tex_backend_for)
    bool ui_layer;  // a full-size layer a mesh lays over a presented image (the HUD's minimap): that mesh is boxed
                    // like UI, not filled like the scene's composite (exec.c ui_boxed)
    uint64_t touched_frame, frame_cleared;
    uint32_t level_gen;
    float sx, sy;
    void *pending_rgba;  // host-produced pixels (video) waiting to be uploaded on the render thread
    uint32_t pending_w, pending_h, pending_stride;
    uint8_t astc_bw, astc_bh;  // ASTC without GPU support: decoded to RGBA8 on upload (runtime/nvn/astc.c)
    bool astc_srgb;
    uint8_t *sparse;     // sparse textures: their bytes gathered from the virtual pool's mapped pages
    uint32_t sparse_gen; // the pool's mapping generation those bytes reflect
    uint64_t sparse_hot; // (no write tracking) looked at closely at every check until this frame: the mapping just changed
    uint64_t sparse_mhash, sparse_mapped;  // (no write tracking) the mapped pages' hash and size at the last gather
    // sparse 3D textures, uploaded page by page (textures.c upload_sparse_pages): per page of the texture, the host
    // address it was mapped to at the last upload (0: unmapped), its bytes' hash then (no write tracking), and whether
    // it was written since (sparse_changed)
    uint64_t *pg_addr, *pg_hash;
    uint8_t *pg_dirty;
    // textures.c: NVN textures over the same storage with the same shape share this image
    int refs;
    bool shared;  // listed in the share table under key
    struct { uint64_t addr, stride; uint32_t target, scalable, width, height, depth, levels, format, samples; } key;
    struct TexBackend *share_next;
    bool hdr;             // one of the game's sRGB targets, made RGBA16F for HDR output (textures.c hdr_target)
    bool movie;           // a movie's frames are decoded into it (runtime/hle/movie.c: renderer_upload_rgba)
    int16_t glyph;        // one of the game's button prompt icons (runtime/hle/glyphs.c): its id + 1, else 0
    uint32_t glyph_gen;   // the icons' generation it was drawn for (a newer one: uploaded again)
    // texture mods (texmods.c): the image is a replacement (mod: its size over the game's in mod_sx / mod_sy, for the
    // shaders' texel lookups), or one is loading (mod_img); mod_key: the name of the data last uploaded
    bool mod;
    uint64_t mod_key;
    bool suit;            // one of Samus' suits (suitmods.c): its replacement is made here, for suit_gen's colours
    uint32_t suit_gen;
    float mod_sx, mod_sy;
    struct ModImage *mod_img;
    // video memory (textures.c vram_count): the image's allocation, its kind (VRAM_*), whether it's in system memory
    // and, for ASTC unpacked to RGBA8, the game's packed size
    uint8_t late;  // its largest levels still to be unpacked (textures.c vk_textures_late): views start below them
    uint64_t vram_size, vram_packed;
    uint8_t vram_kind;
    bool vram_host;
} TexBackend;

TexBackend *vk_tex(NvnTexture *t, bool for_render);  // backend image (uploads CPU contents unless for_render)
void vk_tex_whole(TexBackend *b);  // the levels vk_textures_late still owes it, now
VkFormat vk_format(uint32_t nvn_format);
// View of t (optionally through an NVN texture view) for rendering or sampling.
VkImageView vk_view(NvnTexture *t, const NvnTextureView *v, bool has_view, bool render, int want_textype);
uint32_t vk_render_layers(NvnTexture *t, const NvnTextureView *v, bool has_view);  // layers a render view binds
int vk_live_textures(void);  // NVN textures with a backend (stats)
int vk_live_images(void);    // their images (shared ones count once)
VkImageView vk_image_view(TexBackend *b, VkImageViewType type, VkFormat fmt, uint32_t lv0, uint32_t nlv, uint32_t ly0,
                          uint32_t nly, VkComponentMapping sw, VkImageAspectFlags aspect);
VkImageView vk_dummy_view(int textype);
VkSampler vk_sampler(NvnSamplerDesc *d);
VkSampler vk_default_sampler(bool linear);
void vk_image_init_layout(VkCommandBuffer cb, VkImage img, VkImageAspectFlags aspect);
// Destruction once every submission that may use the object has completed.
void vk_defer_image(VkImage img, VmaAllocation mem);
void vk_views_forget(TexBackend *b);  // drop (deferred) the cached views of an image being replaced
uint64_t vk_frame_counter(void);

// ---- shaders / pipelines (shaders.c)
VkShaderModule vk_compile_glsl(const char *src, int stage, const char *name);  // NULL on failure (logged)
VkShaderModule vk_builtin_shader(const char *name);  // internal shaders (clear, copy, present)

// ---- HDR output (hdr.c)
enum { HDR_OUT_NONE, HDR_OUT_SCRGB, HDR_OUT_PQ, HDR_OUT_TEST /* (LARECOMP_HDR_TEST: on the SDR swapchain) */ };
int vk_hdr_choose(const VkSurfaceFormatKHR *f, uint32_t n, VkSurfaceFormatKHR *out);  // an HDR format of these (HDR_OUT_*)
float vk_hdr_shoulder(void);   // the patched tonemapper's peak over paper white (0: not an HDR frame)
float vk_hdr_wide(void);       // the patched tonemapper's Wide color, 0..1 (0: not an HDR frame)
float vk_hdr_ui_nits(void);    // HDR: the nits of the game image's 1.0 - the HUD's white (HUD brightness)
float vk_hdr_scene_gain(void); // the patched tonemapper's scale for the world (0: not an HDR frame, or 1)
bool vk_hdr_frame(void);       // the frame being drawn is HDR (its rendering is into the composite)
void vk_hdr_frame_begin(VkCommandBuffer cb, const float clear[4]);
void vk_hdr_frame_resume(VkCommandBuffer cb);
void vk_hdr_frame_finish(VkCommandBuffer cb, VkImageView sc_view);
void vk_hdr_menu_begin(VkCommandBuffer cb);
void vk_stereo_menu_begin(VkCommandBuffer cb, uint32_t w, uint32_t h);
void vk_stereo_menu_end(VkCommandBuffer cb);
void vk_hdr_menu_end(VkCommandBuffer cb);
VkSpan vk_hdr_shot_copy(VkCommandBuffer cb, uint64_t extra);
void vk_hdr_shot_convert(const VkSpan *s, uint8_t *rgba, uint32_t *w, uint32_t *h);
void vk_hdr_shot_check(const VkSpan *s, uint32_t w, uint32_t h);
VkPipeline vk_hdr_pipeline(const char *vs, const char *fs, VkFormat fmt, bool blend);
void vk_hdr_draw(VkCommandBuffer cb, VkPipeline p, VkImageView src, const float pc[16]);
bool hdr_patch_tonemap(char **src);

// ---- device / window (device.c)
void vk_save_png(const char *path, const uint8_t *rgba, uint32_t w, uint32_t h);
