// GLSL -> SPIR-V (shaderc), descriptor layouts from the SPIR-V itself, translated NVN programs, built-in shaders.
#include <pthread.h>
#include <stdatomic.h>
#include <shaderc/shaderc.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "shaders.h"

void vk_shaders_init(void) {  // (compilers are per thread: check shaderc works at all)
    shaderc_compiler_t c = shaderc_compiler_initialize();
    if (!c) FATAL("shaderc_compiler_initialize failed\n");
    shaderc_compiler_release(c);
}

static shaderc_shader_kind kind_of(int stage) {
    return stage == STAGE_VERTEX ? shaderc_vertex_shader : stage == STAGE_FRAGMENT ? shaderc_fragment_shader :
           stage == STAGE_GEOMETRY ? shaderc_geometry_shader : shaderc_compute_shader;
}

// SPIR-V disk cache: cache/spirv/<hash of stage + source>.spv, so a known shader costs a file read instead of a
// GLSL compile (the driver's pipeline cache only covers the step after this one).
// The Vulkan version SPIR-V is made for: the device's (1.3: SPIR-V 1.6, 1.2: 1.5, 1.1: 1.3). LARECOMP_VK_SPIRV=1.1|1.2:
// an older one (a test)
static uint32_t spirv_api(void) {
    static int forced = -1;
    if (forced < 0) {
        const char *e = getenv("LARECOMP_VK_SPIRV");
        forced = e && !strcmp(e, "1.1") ? 1 : e && !strcmp(e, "1.2") ? 2 : 0;
    }
    uint32_t a = g_vk.api ? g_vk.api : VK_API_VERSION_1_3;
    if (g_vk.gl) a = VK_API_VERSION_1_2;  // (OpenGL, through SPIRV-Cross: SPIR-V 1.5, where discard is discard - not demote)
    if (forced && VK_MAKE_API_VERSION(0, 1, forced, 0) < a) a = VK_MAKE_API_VERSION(0, 1, forced, 0);
    return a;
}

static uint64_t src_hash(const char *src, int stage) {
    uint64_t h = (0xcbf29ce484222325ull ^ (uint64_t)stage) + 3;  // + version of the post-processing (no_contraction)
    for (const char *p = src; *p; p++) { h ^= (uint8_t)*p; h *= 0x100000001B3ull; }
    // (older SPIR-V for a Vulkan 1.1 / 1.2 device: cached apart, by whether discard is demote. 1.3 devices: as before)
    if (spirv_api() < VK_API_VERSION_1_3) h = (h ^ spirv_api() ^ (g_vk.demote ? 1u << 31 : 0) ^ (g_vk.gl ? 1u << 30 : 0)) * 0x100000001B3ull;
    return h;
}

// (OpenGL) The translator's relative and xor subgroup shuffles as plain ones by lane: SPIRV-Cross writes only those
// for OpenGL (NV_shader_thread_shuffle). NULL: nothing to change.
static char *with_gl_shuffles(const char *src) {
    if (!g_vk.gl || !strstr(src, "subgroupShuffle")) return NULL;
    static const char defs[] =
        "#define subgroupShuffleUp(v, d) subgroupShuffle((v), gl_SubgroupInvocationID - (d))\n"
        "#define subgroupShuffleDown(v, d) subgroupShuffle((v), gl_SubgroupInvocationID + (d))\n"
        "#define subgroupShuffleXor(v, m) subgroupShuffle((v), gl_SubgroupInvocationID ^ (m))\n";
    const char *at = src, *e;
    for (const char *p = src; (e = strstr(p, "#extension")); p = e + 1) at = e;  // (after the last #extension line)
    const char *nl = strchr(at, '\n');
    if (!nl) return NULL;
    size_t head = (size_t)(nl + 1 - src), n = strlen(src);
    char *out = malloc(n + sizeof defs);
    memcpy(out, src, head);
    memcpy(out + head, defs, sizeof defs - 1);
    memcpy(out + head + sizeof defs - 1, src + head, n - head + 1);
    return out;
}

// For SPIR-V older than 1.6, `discard` as `demote` where the device has it (VK_EXT_shader_demote_to_helper_invocation).
// SPIR-V 1.6 makes discard a demote (OpDemoteToHelperInvocation) and that is what the game's shaders run with on a
// Vulkan 1.3 device; older SPIR-V makes it OpKill, which cost NVIDIA's driver ~16 ms more GPU time per frame in the
// first rooms (alpha-tested draws): the same shaders, 45 fps instead of 60. NULL: nothing to change.
static char *with_demote(const char *src, int stage) {
    if (stage != STAGE_FRAGMENT || spirv_api() >= VK_API_VERSION_1_3 || !g_vk.demote || !strstr(src, "discard")) return NULL;
    const char *nl = strchr(src, '\n');
    if (strncmp(src, "#version", 8) || !nl) return NULL;
    static const char ext[] = "#extension GL_EXT_demote_to_helper_invocation : require\n";
    size_t n = strlen(src);
    char *out = malloc(n + sizeof ext + 64), *o = out;
    memcpy(o, src, (size_t)(nl + 1 - src)), o += nl + 1 - src;
    memcpy(o, ext, sizeof ext - 1), o += sizeof ext - 1;
    for (const char *p = nl + 1; *p;) {  // (whole words: "discard" -> "demote")
        bool word = !strncmp(p, "discard", 7) && !(p[7] == '_' || (p[7] >= '0' && p[7] <= '9') || ((p[7] | 32) >= 'a' && (p[7] | 32) <= 'z')) &&
                    !(p[-1] == '_' || (p[-1] >= '0' && p[-1] <= '9') || ((p[-1] | 32) >= 'a' && (p[-1] | 32) <= 'z'));
        if (word) { memcpy(o, "demote", 6), o += 6, p += 7; }
        else *o++ = *p++;
    }
    *o = 0;
    return out;
}

static shaderc_env_version spirv_env(void) {
    uint32_t a = spirv_api();
    return a >= VK_API_VERSION_1_3 ? shaderc_env_version_vulkan_1_3
         : a >= VK_API_VERSION_1_2 ? shaderc_env_version_vulkan_1_2 : shaderc_env_version_vulkan_1_1;
}

static uint32_t *cache_load(uint64_t h, size_t *nwords) {
    char path[64];
    snprintf(path, sizeof path, "cache/spirv/%016llx.spv", (unsigned long long)h);
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint32_t *d = n > 20 && n % 4 == 0 ? malloc((size_t)n) : NULL;
    if (d && fread(d, 1, (size_t)n, f) != (size_t)n) { free(d); d = NULL; }
    fclose(f);
    if (d && d[0] != 0x07230203) { free(d); d = NULL; }
    if (d) *nwords = (size_t)n / 4;
    return d;
}

static void cache_store(uint64_t h, const uint32_t *spv, size_t nwords) {
    static int made;
    if (!made) { made = 1; mkdir("cache", 0755); mkdir("cache/spirv", 0755); }
    char path[64], tmp[80];
    snprintf(path, sizeof path, "cache/spirv/%016llx.spv", (unsigned long long)h);
    snprintf(tmp, sizeof tmp, "%s.%llx", path, (unsigned long long)(uintptr_t)&made ^ (unsigned long long)(uintptr_t)spv);
    FILE *f = fopen(tmp, "wb");
    if (!f) return;
    bool ok = fwrite(spv, 4, nwords, f) == nwords;
    fclose(f);
    if (!ok || rename(tmp, path) != 0) remove(tmp);  // (another thread may have stored it first)
}

// Vertex shaders: every float add/sub/mul/div/fma gets NoContraction, so no compiler fuses or splits them. Depth
// pre-pass and colour pass are different shaders computing the same position, and the colour pass tests EQUAL:
// any difference in fusing leaves holes (foliage flickered black). GLSL's `precise gl_Position` only covers what
// glslang traces back from the position, which the translated register code defeats.
static bool float_arith(const uint32_t *w, uint32_t wc, uint32_t op) {
    switch (op) {
    case 127: case 129: case 131: case 133: case 136:  // FNegate FAdd FSub FMul FDiv
    case 142: case 143: case 144: case 145: case 146: case 148:  // vector/matrix products, Dot
        return true;
    case 12: return wc >= 5 && w[4] == 50;  // ExtInst GLSL.std.450 Fma
    default: return false;
    }
}

static uint32_t *no_contraction(uint32_t *spv, size_t *nwords) {
    enum { OP_DECORATE = 71, DEC_NO_CONTRACTION = 42 };
    size_t n = *nwords, insert = 0, count = 0;
    uint32_t bound = spv[3];
    uint8_t *done = calloc(bound, 1);  // already decorated (glslang does it for what it traces from precise)
    for (size_t i = 5; i < n;) {
        uint32_t wc = spv[i] >> 16, op = spv[i] & 0xFFFF;
        if (!wc) break;
        if (!insert && op >= 19 && op <= 39) insert = i;  // first type declaration: end of the annotations
        if (op == OP_DECORATE && wc >= 3 && spv[i + 2] == DEC_NO_CONTRACTION && spv[i + 1] < bound) done[spv[i + 1]] = 1;
        i += wc;
    }
    for (size_t i = 5; i < n;) {
        uint32_t wc = spv[i] >> 16, op = spv[i] & 0xFFFF;
        if (!wc) break;
        if (float_arith(spv + i, wc, op) && spv[i + 2] < bound && !done[spv[i + 2]]) count++;
        i += wc;
    }
    if (!insert || !count) { free(done); return spv; }
    uint32_t *out = malloc((n + count * 3) * 4);
    memcpy(out, spv, insert * 4);
    size_t o = insert;
    for (size_t i = 5; i < n;) {
        uint32_t wc = spv[i] >> 16, op = spv[i] & 0xFFFF;
        if (!wc) break;
        if (float_arith(spv + i, wc, op) && spv[i + 2] < bound && !done[spv[i + 2]]) {
            done[spv[i + 2]] = 1;
            out[o++] = 3u << 16 | OP_DECORATE;
            out[o++] = spv[i + 2];  // result id
            out[o++] = DEC_NO_CONTRACTION;
        }
        i += wc;
    }
    memcpy(out + o, spv + insert, (n - insert) * 4);
    *nwords = o + (n - insert);
    free(done);
    free(spv);
    return out;
}

// SPIR-V words of src, or NULL (error logged with the source). *nwords set on success. Thread-safe: one shaderc
// compiler per thread (a shared one behind a lock serialised all the pipeline workers).
// No spirv-opt by default: it rewrote the depth pre-pass and colour-pass vertex shaders differently enough that
// their depths stopped matching (EQUAL test: black holes in foliage), and it was most of the compile time; the
// driver optimises anyway. LARECOMP_VK_OPT=1 turns it back on (experiments).
uint32_t *vk_glsl_to_spirv(const char *src, int stage, const char *name, size_t *nwords) {
    uint64_t h = src_hash(src, stage);
    static int nocache = -1;
    if (nocache < 0) nocache = getenv("LARECOMP_VK_NO_SPIRV_CACHE") != NULL;
    uint32_t *out = nocache ? NULL : cache_load(h, nwords);
    if (out) return out;
    static __thread shaderc_compiler_t comp;
    if (!comp) comp = shaderc_compiler_initialize();
    shaderc_compile_options_t o = shaderc_compile_options_initialize();
    shaderc_compile_options_set_target_env(o, shaderc_target_env_vulkan, spirv_env());
    shaderc_compile_options_set_optimization_level(o, getenv("LARECOMP_VK_OPT") ? shaderc_optimization_level_performance
                                                                                  : shaderc_optimization_level_zero);
    uint64_t t0 = plat_now_ns();
    char *patched = with_demote(src, stage);
    if (!patched) patched = with_gl_shuffles(src);
    const char *text = patched ? patched : src;
    shaderc_compilation_result_t r = shaderc_compile_into_spv(comp, text, strlen(text), kind_of(stage), name, "main", o);
    free(patched);
    shaderc_compile_options_release(o);
    {   // the slow ones (a first visit's waits; issue #61: the gallery's lighting shaders)
        uint64_t took = plat_now_ns() - t0;
        static _Atomic int nslow;
        if (took > 250000000ull && atomic_fetch_add(&nslow, 1) < 40)
            LOG("[shader] slow GLSL compile: %.2f s (%s, %zu KB of GLSL -> %zu KB of SPIR-V)\n", took / 1e9, name,
                strlen(src) / 1024, shaderc_result_get_length(r) / 1024);
    }
    if (shaderc_result_get_compilation_status(r) != shaderc_compilation_status_success) {
        static int nlog;
        if (nlog++ < 20) LOG("[shader] %s: GLSL compile failed:\n%s\n%s\n", name, shaderc_result_get_error_message(r), src);
    } else {
        size_t n = shaderc_result_get_length(r);
        out = malloc(n);
        memcpy(out, shaderc_result_get_bytes(r), n);
        *nwords = n / 4;
        if (stage == STAGE_VERTEX) out = no_contraction(out, nwords);
        if (!nocache) cache_store(h, out, *nwords);
    }
    shaderc_result_release(r);
    return out;
}

// (debug) LARECOMP_VK_SPIRV_NONCE=<text>: an OpModuleProcessed "<text>" in each module, so the driver's own shader
// cache can't know it - a first build timed as a new player's (NVIDIA's cache outlives build/cache)
static uint32_t *with_nonce(const uint32_t *spv, size_t *nwords) {
    static const char *nonce = (const char *)1;
    if (nonce == (const char *)1) nonce = getenv("LARECOMP_VK_SPIRV_NONCE");
    if (!nonce || *nwords < 6) return NULL;
    size_t at = 0;
    for (size_t i = 5; i < *nwords;) {  // before the first annotation (or type): the end of the debug section
        uint32_t wc = spv[i] >> 16, op = spv[i] & 0xFFFF;
        if (!wc) return NULL;
        if (op == 71 || op == 72 || op == 73 || op == 74 || op == 332 || op == 5632 || (op >= 19 && op <= 39)) { at = i; break; }
        i += wc;
    }
    if (!at) return NULL;
    size_t len = strlen(nonce), sw = len / 4 + 1;  // (the string, nul-terminated, in whole words)
    uint32_t *out = calloc(*nwords + 1 + sw, 4);
    memcpy(out, spv, at * 4);
    out[at] = (uint32_t)(1 + sw) << 16 | 330;  // OpModuleProcessed
    memcpy(out + at + 1, nonce, len);
    memcpy(out + at + 1 + sw, spv + at, (*nwords - at) * 4);
    *nwords += 1 + sw;
    return out;
}

VkShaderModule vk_module(const uint32_t *spv, size_t nwords) {
    uint32_t *tagged = with_nonce(spv, &nwords);
    VkShaderModuleCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO, .codeSize = nwords * 4,
                                   .pCode = tagged ? tagged : spv};
    VkShaderModule m;
    VkResult r = vkCreateShaderModule(g_vk.dev, &ci, NULL, &m);
    free(tagged);
    return r == VK_SUCCESS ? m : VK_NULL_HANDLE;
}

VkShaderModule vk_compile_glsl(const char *src, int stage, const char *name) {
    size_t n;
    uint32_t *spv = vk_glsl_to_spirv(src, stage, name, &n);
    if (!spv) return VK_NULL_HANDLE;
    VkShaderModule m = vk_module(spv, n);
    free(spv);
    return m;
}

// ================================================================== reflection
// Just enough SPIR-V parsing to list the descriptor bindings a module declares (set, binding, type).
enum { OP_TYPE_IMAGE = 25, OP_TYPE_SAMPLER = 26, OP_TYPE_SAMPLED_IMAGE = 27, OP_TYPE_ARRAY = 28, OP_TYPE_RUNTIME_ARRAY = 29,
       OP_TYPE_STRUCT = 30, OP_TYPE_POINTER = 32, OP_CONSTANT = 43, OP_VARIABLE = 59, OP_DECORATE = 71 };
enum { DEC_BLOCK = 2, DEC_BUFFER_BLOCK = 3, DEC_BINDING = 33, DEC_SET = 34 };
enum { SC_UNIFORM_CONSTANT = 0, SC_UNIFORM = 2, SC_STORAGE_BUFFER = 12 };

int vk_reflect(const uint32_t *spv, size_t n, VkBindingInfo *out, int max) {
    if (n < 5 || spv[0] != 0x07230203) return 0;
    uint32_t bound = spv[3];
    int32_t *binding = malloc(bound * sizeof *binding), *set = malloc(bound * sizeof *set);
    uint8_t *flags = calloc(bound, 1);    // 1 Block, 2 BufferBlock
    uint32_t *op = calloc(bound, sizeof *op), *ref = calloc(bound, sizeof *ref), *sc = calloc(bound, sizeof *sc);
    uint32_t *val = calloc(bound, sizeof *val), *len = calloc(bound, sizeof *len);  // (constants; arrays' length ids)
    for (uint32_t i = 0; i < bound; i++) binding[i] = set[i] = -1;
    for (size_t i = 5; i < n;) {
        uint32_t wc = spv[i] >> 16, o = spv[i] & 0xFFFF;
        if (!wc) break;
        const uint32_t *w = spv + i;
        if (o == OP_DECORATE && wc >= 3 && w[1] < bound) {
            if (w[2] == DEC_BINDING && wc >= 4) binding[w[1]] = (int32_t)w[3];
            else if (w[2] == DEC_SET && wc >= 4) set[w[1]] = (int32_t)w[3];
            else if (w[2] == DEC_BLOCK) flags[w[1]] |= 1;
            else if (w[2] == DEC_BUFFER_BLOCK) flags[w[1]] |= 2;
        } else if ((o == OP_TYPE_IMAGE || o == OP_TYPE_SAMPLER || o == OP_TYPE_SAMPLED_IMAGE || o == OP_TYPE_STRUCT) && wc >= 2 && w[1] < bound) {
            op[w[1]] = o;
            if (o == OP_TYPE_IMAGE && wc >= 8 && w[7] == 2) flags[w[1]] |= 4;  // Sampled = 2: a storage image
        } else if ((o == OP_TYPE_ARRAY || o == OP_TYPE_RUNTIME_ARRAY) && wc >= 3 && w[1] < bound) {
            op[w[1]] = o;
            ref[w[1]] = w[2];
            if (o == OP_TYPE_ARRAY && wc >= 4) len[w[1]] = w[3];
        } else if (o == OP_CONSTANT && wc >= 4 && w[2] < bound) {
            val[w[2]] = w[3];
        } else if (o == OP_TYPE_POINTER && wc >= 4 && w[1] < bound) {
            op[w[1]] = o;
            sc[w[1]] = w[2];
            ref[w[1]] = w[3];
        } else if (o == OP_VARIABLE && wc >= 4 && w[2] < bound && w[1] < bound) {
            op[w[2]] = o;
            ref[w[2]] = w[1];  // pointer type
            sc[w[2]] = w[3];
        }
        i += wc;
    }
    int cnt = 0;
    for (uint32_t id = 0; id < bound && cnt < max; id++) {
        if (op[id] != OP_VARIABLE || binding[id] < 0) continue;
        uint32_t t = ref[ref[id]];  // pointee
        uint32_t count = 1;  // (an array of descriptors: the translator's bindless texture arrays)
        if (t < bound && op[t] == OP_TYPE_ARRAY && len[t] < bound && val[len[t]] > 1) count = val[len[t]];
        while (t < bound && (op[t] == OP_TYPE_ARRAY || op[t] == OP_TYPE_RUNTIME_ARRAY)) t = ref[t];
        VkDescriptorType dt;
        if (t >= bound) continue;
        if (op[t] == OP_TYPE_SAMPLED_IMAGE) dt = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        else if (op[t] == OP_TYPE_IMAGE) dt = flags[t] & 4 ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
        else if (op[t] == OP_TYPE_SAMPLER) dt = VK_DESCRIPTOR_TYPE_SAMPLER;
        else if (op[t] == OP_TYPE_STRUCT && (sc[id] == SC_STORAGE_BUFFER || (flags[t] & 2))) dt = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        else if (op[t] == OP_TYPE_STRUCT && sc[id] == SC_UNIFORM) dt = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        else continue;
        out[cnt++] = (VkBindingInfo){(uint32_t)(set[id] < 0 ? 0 : set[id]), (uint32_t)binding[id], dt, count};
    }
    free(binding); free(set); free(flags); free(op); free(ref); free(sc); free(val); free(len);
    return cnt;
}

// What each layout made here holds, per descriptor type (VK_DESCRIPTOR_TYPE_SAMPLER .. STORAGE_BUFFER: 0 to 7), for the
// pools its sets come from (exec.c vk_alloc_set). Kept: layouts live as long as the program.
static struct LayoutNeeds { VkDescriptorSetLayout l; uint16_t n[8]; } *layout_needs;
static int layout_n, layout_cap;
static pthread_mutex_t layout_lock = PTHREAD_MUTEX_INITIALIZER;

void vk_layout_needs(VkDescriptorSetLayout l, uint32_t need[8]) {  // (zeros: one of the built-in passes')
    memset(need, 0, 8 * sizeof *need);
    pthread_mutex_lock(&layout_lock);
    for (int i = layout_n - 1; i >= 0; i--)
        if (layout_needs[i].l == l) {
            for (int t = 0; t < 8; t++) need[t] = layout_needs[i].n[t];
            break;
        }
    pthread_mutex_unlock(&layout_lock);
}

VkDescriptorSetLayout vk_set_layout(const VkBindingInfo *b, int n, uint32_t set, VkShaderStageFlags stages) {
    VkDescriptorSetLayoutBinding lb[96];
    uint32_t k = 0;
    for (int i = 0; i < n && k < 96; i++)
        if (b[i].set == set)
            lb[k++] = (VkDescriptorSetLayoutBinding){b[i].binding, b[i].type, b[i].count > 1 ? b[i].count : 1, stages, NULL};
    VkDescriptorSetLayoutCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, .bindingCount = k, .pBindings = lb};
    VkDescriptorSetLayout l;
    VK_CHECK(vkCreateDescriptorSetLayout(g_vk.dev, &ci, NULL, &l));
    pthread_mutex_lock(&layout_lock);
    if (layout_n == layout_cap) layout_needs = realloc(layout_needs, (size_t)(layout_cap = layout_cap ? layout_cap * 2 : 512) * sizeof *layout_needs);
    struct LayoutNeeds *ln = &layout_needs[layout_n++];
    *ln = (struct LayoutNeeds){.l = l};
    for (uint32_t i = 0; i < k; i++) if ((uint32_t)lb[i].descriptorType < 8) ln->n[lb[i].descriptorType] += (uint16_t)lb[i].descriptorCount;
    pthread_mutex_unlock(&layout_lock);
    return l;
}

// ================================================================== built-in shaders
static const char *builtin_src(const char *name, int *stage) {
    if (!strcmp(name, "present.vert")) {
        *stage = STAGE_VERTEX;
        // pv[0].x: flip (lower-left origin), pv[1]: uv crop (origin, size). Fullscreen triangle; Vulkan NDC y points down.
        return "#version 450\n"
               "layout(push_constant) uniform P { vec4 a; vec4 crop; } pc;\n"
               "layout(location = 0) out vec2 uv;\n"
               "void main() {\n"
               "  vec2 p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);\n"
               "  gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);\n"
               "  vec2 u = vec2(p.x, pc.a.x > 0.5 ? 1.0 - p.y : p.y);\n"
               "  uv = pc.crop.xy + u * pc.crop.zw;\n"
               "}\n";
    }
    // g.x: gamma (the Display tab's; 1 = none), on the sRGB-encoded bytes as they go to the window
    if (!strcmp(name, "present.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(push_constant) uniform P { layout(offset = 32) vec4 g; } pc;\n"
               "layout(location = 0) in vec2 uv;\n"
               "layout(location = 0) out vec4 o;\n"
               "void main() {\n"
               "  vec3 c = texture(t, uv).rgb;\n"
               "  if (pc.g.x != 1.0) c = pow(clamp(c, 0.0, 1.0), vec3(1.0 / pc.g.x));\n"
               "  o = vec4(c, 1.0);\n"
               "}\n";
    }
    if (!strcmp(name, "copy.frag")) {  // (as present.frag, alpha too: texture mods' dumps, exec.c save_texture)
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(location = 0) in vec2 uv;\n"
               "layout(location = 0) out vec4 o;\n"
               "void main() { o = texture(t, uv); }\n";
    }
    // ---- post passes before the present (Video tab "Anti-aliasing" / "Upscaler"): exec.c vk_present_draw.
    // Each draws a fullscreen triangle into an image the size of its output; push constants: two vec4.
    if (!strcmp(name, "post.vert")) {
        *stage = STAGE_VERTEX;
        return "#version 450\n"
               "void main() {\n"
               "  vec2 p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);\n"
               "  gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);\n"
               "}\n";
    }
    // SMAA 1x (third_party/smaa, runtime/nvn/smaa_data.c): the reference SMAA.hlsl in its GLSL mode, High preset,
    // with an entry point per pass. a = SMAA_RT_METRICS (1 / size, size). The vertex-stage offset helpers run per
    // pixel here. Luma edges (t0 = colour) -> blending weights (t0 = edges, t1 = area, t2 = search) -> neighbourhood
    // blending (t0 = colour, t1 = weights). Vulkan's texture origin is top-left, as SMAA expects (no flips).
    if (!strncmp(name, "smaa_", 5)) {
        *stage = STAGE_FRAGMENT;
        static char *src[3];
        int k = !strcmp(name, "smaa_edge.frag") ? 0 : !strcmp(name, "smaa_weight.frag") ? 1 : !strcmp(name, "smaa_blend.frag") ? 2 : -1;
        if (k < 0) return NULL;
        if (!src[k]) {
            extern const char smaa_hlsl_src[];
            static const char *head =
                "#version 450\n"
                "layout(push_constant) uniform P { vec4 a; vec4 b; } pc;\n"
                "#define SMAA_RT_METRICS pc.a\n"
                "#define SMAA_GLSL_4\n"
                "#define SMAA_PRESET_HIGH\n";
            static const char *mains[3] = {
                "layout(set = 0, binding = 0) uniform sampler2D t0;\n"
                "layout(location = 0) out vec4 o;\n"
                "void main() {\n"
                "  vec2 uv = gl_FragCoord.xy * SMAA_RT_METRICS.xy;\n"
                "  vec4 off[3];\n"
                "  SMAAEdgeDetectionVS(uv, off);\n"
                "  o = vec4(SMAALumaEdgeDetectionPS(uv, off, t0), 0.0, 0.0);\n"
                "}\n",
                "layout(set = 0, binding = 0) uniform sampler2D t0;\n"
                "layout(set = 0, binding = 1) uniform sampler2D t1;\n"
                "layout(set = 0, binding = 2) uniform sampler2D t2;\n"
                "layout(location = 0) out vec4 o;\n"
                "void main() {\n"
                "  vec2 uv = gl_FragCoord.xy * SMAA_RT_METRICS.xy, pix;\n"
                "  vec4 off[3];\n"
                "  SMAABlendingWeightCalculationVS(uv, pix, off);\n"
                "  o = SMAABlendingWeightCalculationPS(uv, pix, off, t0, t1, t2, vec4(0.0));\n"
                "}\n",
                "layout(set = 0, binding = 0) uniform sampler2D t0;\n"
                "layout(set = 0, binding = 1) uniform sampler2D t1;\n"
                "layout(location = 0) out vec4 o;\n"
                "void main() {\n"
                "  vec2 uv = gl_FragCoord.xy * SMAA_RT_METRICS.xy;\n"
                "  vec4 off;\n"
                "  SMAANeighborhoodBlendingVS(uv, off);\n"
                "  o = vec4(SMAANeighborhoodBlendingPS(uv, off, t0, t1).rgb, 1.0);\n"
                "}\n"};
            size_t n = strlen(head) + strlen(smaa_hlsl_src) + strlen(mains[k]) + 1;
            src[k] = malloc(n);
            snprintf(src[k], n, "%s%s%s", head, smaa_hlsl_src, mains[k]);
        }
        return src[k];
    }
    // AMD FidelityFX Super Resolution 1 (MIT), EASU: edge-adaptive upscale. a = (in / out scale xy, offset zw),
    // b.xy = input size. 12 taps around the source pixel, direction / edge length from luma, Lanczos-2-like
    // weights stretched along the edge, clamped to the nearest 4 (no ringing).
    if (!strcmp(name, "easu.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(push_constant) uniform P { vec4 a; vec4 b; } pc;\n"
               "layout(location = 0) out vec4 o;\n"
               "vec3 tap(ivec2 p) { return texelFetch(t, clamp(p, ivec2(0), ivec2(pc.b.xy) - 1), 0).rgb; }\n"
               "float lum(vec3 c) { return c.g + 0.5 * (c.r + c.b); }\n"
               "void setf(inout vec2 dir, inout float len, float w, float lA, float lB, float lC, float lD, float lE) {\n"
               "  float dx = lD - lB, dy = lE - lA;\n"
               "  float lx = clamp(abs(dx) / max(max(abs(lD - lC), abs(lC - lB)), 1.0 / 65536.0), 0.0, 1.0);\n"
               "  float ly = clamp(abs(dy) / max(max(abs(lE - lC), abs(lC - lA)), 1.0 / 65536.0), 0.0, 1.0);\n"
               "  dir += vec2(dx, dy) * w;\n"
               "  len += (lx * lx + ly * ly) * w;\n"
               "}\n"
               "void tapf(inout vec3 ac, inout float aw, vec2 off, vec2 dir, vec2 len2, float lob, float clp, vec3 c) {\n"
               "  vec2 v = vec2(dot(off, dir), dot(off, vec2(-dir.y, dir.x))) * len2;\n"
               "  float d2 = min(dot(v, v), clp);\n"
               "  float wb = 0.4 * d2 - 1.0, wa = lob * d2 - 1.0;\n"
               "  wb *= wb; wa *= wa;\n"
               "  float w = (1.5625 * wb - 0.5625) * wa;\n"
               "  ac += c * w; aw += w;\n"
               "}\n"
               "void main() {\n"
               "  vec2 pp = floor(gl_FragCoord.xy) * pc.a.xy + pc.a.zw;\n"
               "  vec2 fpf = floor(pp); pp -= fpf;\n"
               "  ivec2 fp = ivec2(fpf);\n"
               "  //    b c\n"
               "  //  e f g h\n"
               "  //  i j k l\n"
               "  //    n o\n"
               "  vec3 bC = tap(fp + ivec2(0, -1)), cC = tap(fp + ivec2(1, -1));\n"
               "  vec3 eC = tap(fp + ivec2(-1, 0)), fC = tap(fp), gC = tap(fp + ivec2(1, 0)), hC = tap(fp + ivec2(2, 0));\n"
               "  vec3 iC = tap(fp + ivec2(-1, 1)), jC = tap(fp + ivec2(0, 1)), kC = tap(fp + ivec2(1, 1)), lC = tap(fp + ivec2(2, 1));\n"
               "  vec3 nC = tap(fp + ivec2(0, 2)), oC = tap(fp + ivec2(1, 2));\n"
               "  float bL = lum(bC), cL = lum(cC), eL = lum(eC), fL = lum(fC), gL = lum(gC), hL = lum(hC);\n"
               "  float iL = lum(iC), jL = lum(jC), kL = lum(kC), lL = lum(lC), nL = lum(nC), oL = lum(oC);\n"
               "  vec2 dir = vec2(0.0);\n"
               "  float len = 0.0;\n"
               "  setf(dir, len, (1.0 - pp.x) * (1.0 - pp.y), bL, eL, fL, gL, jL);\n"
               "  setf(dir, len, pp.x * (1.0 - pp.y), cL, fL, gL, hL, kL);\n"
               "  setf(dir, len, (1.0 - pp.x) * pp.y, fL, iL, jL, kL, nL);\n"
               "  setf(dir, len, pp.x * pp.y, gL, jL, kL, lL, oL);\n"
               "  float dr = dot(dir, dir);\n"
               "  bool zro = dr < 1.0 / 32768.0;\n"
               "  dir = zro ? vec2(1.0, 0.0) : dir * inversesqrt(dr);\n"
               "  len = len * 0.5; len *= len;\n"
               "  float stretch = dot(dir, dir) / max(abs(dir.x), abs(dir.y));\n"
               "  vec2 len2 = vec2(1.0 + (stretch - 1.0) * len, 1.0 - 0.5 * len);\n"
               "  float lob = 0.5 - 0.29 * len, clp = 1.0 / lob;\n"
               "  vec3 mn = min(min(fC, gC), min(jC, kC)), mx = max(max(fC, gC), max(jC, kC));\n"
               "  vec3 ac = vec3(0.0);\n"
               "  float aw = 0.0;\n"
               "  tapf(ac, aw, vec2(0.0, -1.0) - pp, dir, len2, lob, clp, bC);\n"
               "  tapf(ac, aw, vec2(1.0, -1.0) - pp, dir, len2, lob, clp, cC);\n"
               "  tapf(ac, aw, vec2(-1.0, 1.0) - pp, dir, len2, lob, clp, iC);\n"
               "  tapf(ac, aw, vec2(0.0, 1.0) - pp, dir, len2, lob, clp, jC);\n"
               "  tapf(ac, aw, vec2(0.0, 0.0) - pp, dir, len2, lob, clp, fC);\n"
               "  tapf(ac, aw, vec2(-1.0, 0.0) - pp, dir, len2, lob, clp, eC);\n"
               "  tapf(ac, aw, vec2(1.0, 1.0) - pp, dir, len2, lob, clp, kC);\n"
               "  tapf(ac, aw, vec2(2.0, 1.0) - pp, dir, len2, lob, clp, lC);\n"
               "  tapf(ac, aw, vec2(2.0, 0.0) - pp, dir, len2, lob, clp, hC);\n"
               "  tapf(ac, aw, vec2(1.0, 0.0) - pp, dir, len2, lob, clp, gC);\n"
               "  tapf(ac, aw, vec2(1.0, 2.0) - pp, dir, len2, lob, clp, oC);\n"
               "  tapf(ac, aw, vec2(0.0, 2.0) - pp, dir, len2, lob, clp, nC);\n"
               "  o = vec4(min(mx, max(mn, ac / aw)), 1.0);\n"
               "}\n";
    }
    // Video tab "Scaling filter" (exec.c post_process): the game image to its size in the window by a filter, one axis
    // per pass. a.xy = the input's size, a.z = the output's length along the axis, a.w = the axis (0 x, 1 y); b.x = the
    // filter (exec.c FILTER_*: 2 nearest, 3 cubic with b.y = B, b.z = C - Mitchell-Netravali: Catmull-Rom 0 / 0.5,
    // Mitchell 1/3 / 1/3, B-spline 1 / 0, zero tangent 0 / 0 - 4 Lanczos 3, 5 Gaussian, 6 area). Smaller than the input
    // (supersampling) the kernel widens to the pixel's footprint, so it averages instead of skipping texels; area takes
    // each texel by how much of the pixel it covers. The negative lobes' overshoot is clamped.
    if (!strcmp(name, "resample.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(push_constant) uniform P { vec4 a; vec4 b; } pc;\n"
               "layout(location = 0) out vec4 o;\n"
               "float cubic(float x, float B, float C) {\n"
               "  x = abs(x);\n"
               "  if (x < 1.0) return ((12.0 - 9.0 * B - 6.0 * C) * x * x * x + (-18.0 + 12.0 * B + 6.0 * C) * x * x + 6.0 - 2.0 * B) / 6.0;\n"
               "  if (x < 2.0) return ((-B - 6.0 * C) * x * x * x + (6.0 * B + 30.0 * C) * x * x + (-12.0 * B - 48.0 * C) * x + 8.0 * B + 24.0 * C) / 6.0;\n"
               "  return 0.0;\n"
               "}\n"
               "float sinc(float x) { return abs(x) < 1e-4 ? 1.0 : sin(3.14159265 * x) / (3.14159265 * x); }\n"
               "void main() {\n"
               "  int axis = int(pc.a.w), f = int(pc.b.x);\n"
               "  ivec2 op = ivec2(gl_FragCoord.xy), lim = ivec2(pc.a.xy) - 1;\n"
               "  float scale = (axis == 0 ? pc.a.x : pc.a.y) / pc.a.z;\n"
               "  float c = (float(axis == 0 ? op.x : op.y) + 0.5) * scale - 0.5;\n"
               "  int other = axis == 0 ? op.y : op.x;\n"
               "  if (f == 2) {\n"
               "    int i = int(floor(c + 0.5));\n"
               "    o = texelFetch(t, axis == 0 ? ivec2(clamp(i, 0, lim.x), other) : ivec2(other, clamp(i, 0, lim.y)), 0);\n"
               "    return;\n"
               "  }\n"
               "  float st = max(scale, 1.0), h = 0.5 * scale;\n"
               "  float r = f == 6 ? h + 0.5 : (f == 4 ? 3.0 : 2.0) * st;\n"
               "  int i0 = int(floor(c - r)) + 1, i1 = min(int(floor(c + r)), i0 + 63);\n"
               "  vec4 acc = vec4(0.0);\n"
               "  float ws = 0.0;\n"
               "  for (int i = i0; i <= i1; i++) {\n"
               "    float x = (float(i) - c) / st, w;\n"
               "    if (f == 6) w = max(0.0, min(float(i) + 0.5, c + h) - max(float(i) - 0.5, c - h));\n"
               "    else if (f == 4) w = abs(x) < 3.0 ? sinc(x) * sinc(x / 3.0) : 0.0;\n"
               "    else if (f == 5) w = exp(-2.0 * x * x);\n"
               "    else w = cubic(x, pc.b.y, pc.b.z);\n"
               "    acc += w * texelFetch(t, axis == 0 ? ivec2(clamp(i, 0, lim.x), other) : ivec2(other, clamp(i, 0, lim.y)), 0);\n"
               "    ws += w;\n"
               "  }\n"
               "  o = vec4(clamp(acc.rgb / ws, 0.0, 1.0), 1.0);\n"
               "}\n";
    }
    // FSR 1 RCAS: contrast-adaptive sharpening of the EASU output, or of the image at any size (Video tab
    // "Sharpening"), same size out. a.x = sharpness (exp2(-stops)),
    // b.xy = image size. The lobe is limited so the result stays inside the neighbours' range; noise is damped.
    if (!strcmp(name, "rcas.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(push_constant) uniform P { vec4 a; vec4 b; } pc;\n"
               "layout(location = 0) out vec4 o;\n"
               "vec3 tap(ivec2 p) { return texelFetch(t, clamp(p, ivec2(0), ivec2(pc.b.xy) - 1), 0).rgb; }\n"
               "float lum(vec3 c) { return c.g + 0.5 * (c.r + c.b); }\n"
               "void main() {\n"
               "  ivec2 ip = ivec2(gl_FragCoord.xy);\n"
               "  //    b\n"
               "  //  d e f\n"
               "  //    h\n"
               "  vec3 b = tap(ip + ivec2(0, -1)), d = tap(ip + ivec2(-1, 0)), e = tap(ip), f = tap(ip + ivec2(1, 0)), h = tap(ip + ivec2(0, 1));\n"
               "  float bL = lum(b), dL = lum(d), eL = lum(e), fL = lum(f), hL = lum(h);\n"
               "  float nz = 0.25 * (bL + dL + fL + hL) - eL;\n"
               "  float rng = max(max(max(bL, dL), max(eL, fL)), hL) - min(min(min(bL, dL), min(eL, fL)), hL);\n"
               "  nz = 1.0 - 0.5 * clamp(abs(nz) / max(rng, 1.0 / 65536.0), 0.0, 1.0);\n"
               "  vec3 mn4 = min(min(b, d), min(f, h)), mx4 = max(max(b, d), max(f, h));\n"
               "  vec3 hitMin = min(mn4, e) / max(4.0 * mx4, vec3(1.0 / 65536.0));\n"
               "  vec3 hitMax = (1.0 - max(mx4, e)) / min(4.0 * mn4 - 4.0, vec3(-1.0 / 65536.0));\n"
               "  vec3 lobeRGB = max(-hitMin, hitMax);\n"
               "  float lobe = max(-(0.25 - 1.0 / 16.0), min(max(lobeRGB.r, max(lobeRGB.g, lobeRGB.b)), 0.0)) * pc.a.x * nz;\n"
               "  o = vec4((lobe * (b + d + f + h) + e) / (4.0 * lobe + 1.0), 1.0);\n"
               "}\n";
    }
    // ---- HDR output (hdr.c): the shared transfer functions, then the passes
#define HDR_FUNCS                                                                                                 \
    "vec3 srgb_dec(vec3 c) { return mix(c / 12.92, pow((c + 0.055) / 1.055, vec3(2.4)), step(vec3(0.04045), c)); }\n" \
    "const mat3 to2020 = mat3(0.6274040, 0.0690970, 0.0163916, 0.3292820, 0.9195400, 0.0880132,\n"               \
    "                         0.0433136, 0.0113612, 0.8955950);\n"                                                \
    "const mat3 from2020 = mat3(1.6604910, -0.1245505, -0.0181508, -0.5876411, 1.1328999, -0.1005789,\n"         \
    "                           -0.0728499, -0.0083494, 1.1187297);\n"                                            \
    "vec3 pq_enc(vec3 nits) {\n"                                                                                 \
    "  vec3 y = pow(clamp(nits / 10000.0, 0.0, 1.0), vec3(0.1593017578125));\n"                                 \
    "  return pow((0.8359375 + 18.8515625 * y) / (1.0 + 18.6875 * y), vec3(78.84375));\n"                       \
    "}\n"                                                                                                         \
    "vec3 pq_dec(vec3 e) {\n"                                                                                    \
    "  vec3 p = pow(clamp(e, 0.0, 1.0), vec3(1.0 / 78.84375));\n"                                               \
    "  return 10000.0 * pow(max(p - 0.8359375, 0.0) / (18.8515625 - 18.6875 * p), vec3(1.0 / 0.1593017578125));\n" \
    "}\n"
    // AMD FSR 3 / 4 (exec.c): the scene's depth (a depth-aspect view, any depth format) as an R32_SFLOAT image
    if (!strcmp(name, "depth_r32.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(location = 0) out vec4 o;\n"
               "void main() { o = vec4(texelFetch(t, ivec2(gl_FragCoord.xy), 0).r, 0.0, 0.0, 1.0); }\n";
    }
    // DLSS / FSR 3 / 4 (exec.c dlss_mv): the camera's motion vectors, in pixels - where each pixel was the last frame
    // minus where it is now, without this frame's jitter. t: the scene's depth (OpenGL clip space through the depth
    // range [a.z, 1]; under a.z: the gun, the helmet, the HUD, which move with the camera: zero); m: this frame's clip
    // space -> the last frame's; a.xy: the image's size, a.w: 1 = its rows go bottom-up (lower-left origin); b.xy: this
    // frame's jitter in pixels (as the viewport was shifted); b.z: 1 = h (the game image before the HUD) and g (as it
    // is) are bound: where they differ, the HUD drew - zero
    if (!strcmp(name, "motion.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(set = 0, binding = 1) uniform sampler2D h;\n"
               "layout(set = 0, binding = 2) uniform sampler2D g;\n"
               "layout(push_constant) uniform P { mat4 m; vec4 a; vec4 b; } pc;\n"
               "layout(location = 0) out vec4 o;\n"
               "void main() {\n"
               "  float d = texelFetch(t, ivec2(gl_FragCoord.xy), 0).r;\n"
               "  if (d < pc.a.z - 0.0001) { o = vec4(0.0); return; }\n"
               "  if (pc.b.z > 0.5) {\n"
               "    vec3 e = abs(texelFetch(g, ivec2(gl_FragCoord.xy), 0).rgb - texelFetch(h, ivec2(gl_FragCoord.xy), 0).rgb);\n"
               "    if (max(e.r, max(e.g, e.b)) > 1.5 / 255.0) { o = vec4(0.0); return; }\n"
               "  }\n"
               "  vec2 uv = (gl_FragCoord.xy - pc.b.xy) / pc.a.xy;\n"
               "  float z = (d - pc.a.z) / (1.0 - pc.a.z) * 2.0 - 1.0;\n"
               "  vec2 n = vec2(uv.x * 2.0 - 1.0, pc.a.w > 0.5 ? uv.y * 2.0 - 1.0 : 1.0 - uv.y * 2.0);\n"
               "  vec4 q = pc.m * vec4(n, z, 1.0);\n"
               "  if (q.w <= 0.0) { o = vec4(0.0); return; }\n"
               "  vec2 n2 = q.xy / q.w;\n"
               "  vec2 uv2 = vec2(n2.x * 0.5 + 0.5, pc.a.w > 0.5 ? n2.y * 0.5 + 0.5 : 0.5 - n2.y * 0.5);\n"
               "  o = vec4((uv2 - uv) * pc.a.xy, 0.0, 1.0);\n"
               "}\n";
    }
    // FSR 3 / 4's reactive mask (exec.c fsr_reactive): how much the HUD changed each pixel - h: the game image before
    // the HUD, g: as it is - 0 where it didn't, up to 0.9 (AMD's advice: never quite 1) where it drew outright. How far
    // each color is outside what the world has there and next to it: the visor's glass shifts the picture by a fraction
    // of a pixel, and compared pixel by pixel every hard edge of the world counted as HUD too - FSR dropped its history
    // there, and edges, cables and the floor's grilles shimmered (issue #221)
    if (!strcmp(name, "hud_reactive.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D h;\n"
               "layout(set = 0, binding = 1) uniform sampler2D g;\n"
               "layout(location = 0) out vec4 o;\n"
               "void main() {\n"
               "  ivec2 p = ivec2(gl_FragCoord.xy), m = textureSize(h, 0) - 1;\n"
               "  vec3 c = texelFetch(g, p, 0).rgb, lo = vec3(1e9), hi = vec3(-1e9);\n"
               "  for (int y = -1; y <= 1; y++)\n"
               "    for (int x = -1; x <= 1; x++) {\n"
               "      vec3 w = texelFetch(h, clamp(p + ivec2(x, y), ivec2(0), m), 0).rgb;\n"
               "      lo = min(lo, w); hi = max(hi, w);\n"
               "    }\n"
               "  vec3 e = max(max(lo - c, c - hi), vec3(0.0));\n"
               "  o = vec4(0.9 * smoothstep(1.5 / 255.0, 24.0 / 255.0, max(e.r, max(e.g, e.b))), 0.0, 0.0, 1.0);\n"
               "}\n";
    }
    // The game's image (post pass, before SMAA / FSR / DLSS) as PQ, in BT.2020 (Wide color's colors past BT.709 are
    // linear BT.709 with a channel below 0: inside BT.2020 they're all positive). a.x: 1 = its texels are sRGB-encoded
    // bytes (else linear); a.y: the image's 1.0 in nits (the HUD's white: hdr.c vk_hdr_ui_nits)
    if (!strcmp(name, "hdr_encode.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(push_constant) uniform P { vec4 a; vec4 b; } pc;\n"
               "layout(location = 0) out vec4 o;\n" HDR_FUNCS
               "void main() {\n"
               "  vec3 c = texelFetch(t, ivec2(gl_FragCoord.xy), 0).rgb;\n"
               "  if (pc.a.x > 0.5) c = srgb_dec(c);\n"
               "  o = vec4(pq_enc(max(to2020 * c, 0.0) * pc.a.y), 1.0);\n"
               "}\n";
    }
    // The game's image into the frame's composite (linear, 1.0 = the HUD's white), with present.vert. m.x: what its
    // texels are - 0 linear, 1 sRGB-encoded bytes, 2 PQ (hdr_encode, SMAA / FSR); m.y: the HUD's white, nits; m.z: 1 =
    // into an SDR window image instead, sRGB-encoded (a frame of linear texels that goes out as SDR after all).
    // Kept inside BT.2020, so Wide color's colors (hdr.c) stay as they are: linear BT.709 with a channel below 0.
    // n.x: gamma (the Display tab's; 1 = none), on black .. paper white as SDR has it (sRGB-encoded), the highlights
    // above left as they are; n.y: the composite's units times this = paper white's (paper white = 1): the HUD's
    // brightness / 100, or 1 for an SDR window image
    if (!strcmp(name, "present_hdr.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(push_constant) uniform P { layout(offset = 32) vec4 m; vec4 n; } pc;\n"
               "layout(location = 0) in vec2 uv;\n"
               "layout(location = 0) out vec4 o;\n" HDR_FUNCS
               "void main() {\n"
               "  vec3 c = texture(t, uv).rgb;\n"
               "  if (pc.m.x > 1.5) c = from2020 * (pq_dec(c) / pc.m.y);\n"
               "  else if (pc.m.x > 0.5) c = srgb_dec(c);\n"
               "  c = from2020 * max(to2020 * c, 0.0);\n"
               "  if (pc.n.x != 1.0) {\n"
               "    vec3 l = clamp(c * pc.n.y, 0.0, 1.0);\n"
               "    vec3 e = mix(l * 12.92, 1.055 * pow(l, vec3(1.0 / 2.4)) - 0.055, step(vec3(0.0031308), l));\n"
               "    c += (srgb_dec(pow(e, vec3(1.0 / pc.n.x))) - l) / pc.n.y;\n"
               "  }\n"
               "  if (pc.m.z > 0.5) { c = clamp(c, 0.0, 1.0); c = mix(c * 12.92, 1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055, step(vec3(0.0031308), c)); }\n"
               "  o = vec4(c, 1.0);\n"
               "}\n";
    }
    // The overlay menu's image (premultiplied, sRGB-encoded, the window's size) over the composite at paper white
    if (!strcmp(name, "hdr_ui.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(location = 0) out vec4 o;\n" HDR_FUNCS
               "void main() {\n"
               "  vec4 u = texelFetch(t, ivec2(gl_FragCoord.xy), 0);\n"
               "  o = u.a > 0.0 ? vec4(srgb_dec(clamp(u.rgb / u.a, 0.0, 1.0)) * u.a, u.a) : vec4(0.0);\n"
               "}\n";
    }
    // The same over one eye of a stereoscopic window (hdr.c vk_stereo_menu_end): m.x: 1 linear (an HDR frame), 0 as it
    // is; m.yz: 1 / the eye's part of the window, m.w: where it starts
    if (!strcmp(name, "stereo_ui.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(push_constant) uniform P { layout(offset = 32) vec4 m; } pc;\n"
               "layout(location = 0) out vec4 o;\n" HDR_FUNCS
               "void main() {\n"
               "  vec4 u = textureLod(t, vec2(gl_FragCoord.x - pc.m.w, gl_FragCoord.y) * pc.m.yz, 0.0);\n"
               "  o = pc.m.x < 0.5 ? u : u.a > 0.0 ? vec4(srgb_dec(clamp(u.rgb / u.a, 0.0, 1.0)) * u.a, u.a) : vec4(0.0);\n"
               "}\n";
    }
    // The composite into the HDR swapchain. m.x: 1 scRGB (linear BT.709, 1.0 = 80 nits), 2 HDR10 (BT.2020, PQ),
    // 3 (LARECOMP_HDR_TEST) sRGB-encoded, paper white = 1; m.y: the composite's 1.0 (the HUD's white), m.z: peak,
    // m.w: paper white, nits. A channel below 0: a
    // color past BT.709 (Wide color) - scRGB as it is, HDR10 inside BT.2020 then.
    if (!strcmp(name, "hdr_out.frag")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\n"
               "layout(set = 0, binding = 0) uniform sampler2D t;\n"
               "layout(push_constant) uniform P { layout(offset = 32) vec4 m; } pc;\n"
               "layout(location = 0) out vec4 o;\n" HDR_FUNCS
               "void main() {\n"
               "  vec3 nits = texelFetch(t, ivec2(gl_FragCoord.xy), 0).rgb * pc.m.y;\n"
               "  if (pc.m.x > 2.5) { vec3 c = clamp(nits / pc.m.w, 0.0, 1.0);\n"
               "    o = vec4(mix(c * 12.92, 1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055, step(vec3(0.0031308), c)), 1.0); }\n"
               "  else if (pc.m.x > 1.5) o = vec4(pq_enc(clamp(to2020 * nits, 0.0, pc.m.z)), 1.0);\n"
               "  else o = vec4(clamp(nits, -pc.m.z, pc.m.z) / 80.0, 1.0);\n"
               "}\n";
    }
#undef HDR_FUNCS
    if (!strcmp(name, "clear.vert")) {
        *stage = STAGE_VERTEX;
        return "#version 450\n"
               "layout(push_constant) uniform P { vec4 c; vec4 d; } pc;\n"
               "void main() {\n"
               "  vec2 p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);\n"
               "  gl_Position = vec4(p * 2.0 - 1.0, pc.d.x, 1.0);\n"
               "}\n";
    }
    // clear.frag.<f|i|u><index>: writes the push-constant colour to colour target <index>
    if (!strncmp(name, "clear.frag.", 11)) {
        *stage = STAGE_FRAGMENT;
        static __thread char buf[512];
        char k = name[11];
        int idx = atoi(name + 12);
        const char *ty = k == 'i' ? "ivec4" : k == 'u' ? "uvec4" : "vec4";
        const char *cv = k == 'i' ? "floatBitsToInt(pc.c)" : k == 'u' ? "floatBitsToUint(pc.c)" : "pc.c";
        snprintf(buf, sizeof buf,
                 "#version 450\n"
                 "layout(push_constant) uniform P { vec4 c; vec4 d; } pc;\n"
                 "layout(location = %d) out %s o;\n"
                 "void main() { o = %s; }\n", idx, ty, cv);
        return buf;
    }
    if (!strcmp(name, "clear.frag.none")) {
        *stage = STAGE_FRAGMENT;
        return "#version 450\nvoid main() {}\n";
    }
    return NULL;
}

VkShaderModule vk_builtin_shader(const char *name) {
    static struct { char name[32]; VkShaderModule m; } cache[64];
    static int n;
    for (int i = 0; i < n; i++) if (!strcmp(cache[i].name, name)) return cache[i].m;
    int stage = 0;
    const char *src = builtin_src(name, &stage);
    if (!src) FATAL("no built-in shader %s\n", name);
    VkShaderModule m = vk_compile_glsl(src, stage, name);
    if (!m) FATAL("built-in shader %s failed to compile\n", name);
    if (n < 64) { snprintf(cache[n].name, sizeof cache[n].name, "%s", name); cache[n++].m = m; }
    return m;
}
