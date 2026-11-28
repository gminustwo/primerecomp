// Vulkan on OpenGL (vkgl.h): shader modules, descriptor sets, pipeline layouts and pipelines. A pipeline's stages are
// turned from SPIR-V into GLSL 4.50 by SPIRV-Cross, each (set, binding) given the GL binding point its pipeline layout
// assigns it (per kind: uniform buffers from 1 - the push constants' block is 0 - storage buffers, textures, images in
// the order of the layout's sets and bindings), then compiled and linked on the calling thread (a lent context).
#include <pthread.h>
#include <stdio.h>
#include <spirv_cross/spirv_cross_c.h>

#include "vkgl_internal.h"

// ================================================================== shader modules, pipeline cache
typedef struct { uint32_t *spv; size_t n; } VkglModule;

static VkResult VKAPI_CALL gl_CreateShaderModule(VkDevice d, const VkShaderModuleCreateInfo *ci, const VkAllocationCallbacks *a, VkShaderModule *out) {
    (void)d, (void)a;
    VkglModule *m = calloc(1, sizeof *m);
    m->n = ci->codeSize / 4;
    m->spv = malloc(ci->codeSize);
    memcpy(m->spv, ci->pCode, ci->codeSize);
    *out = (VkShaderModule)m;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyShaderModule(VkDevice d, VkShaderModule mod, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    VkglModule *m = (VkglModule *)mod;
    if (m) free(m->spv), free(m);
}
static VkResult VKAPI_CALL gl_CreatePipelineCache(VkDevice d, const VkPipelineCacheCreateInfo *ci, const VkAllocationCallbacks *a, VkPipelineCache *out) {
    (void)d, (void)ci, (void)a;
    static int dummy;
    *out = (VkPipelineCache)(uintptr_t)&dummy;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_GetPipelineCacheData(VkDevice d, VkPipelineCache c, size_t *size, void *data) {
    (void)d, (void)c, (void)data;
    *size = 0;
    return VK_SUCCESS;
}

// ================================================================== descriptor set layouts, pools, sets
static uint8_t kind_of(VkDescriptorType t) {
    switch (t) {
    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER: case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC: return VKGL_UBO;
    case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC: return VKGL_SSBO;
    case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE: return VKGL_IMG;
    default: return VKGL_TEX;
    }
}

static int binding_cmp(const void *a, const void *b) {
    const VkglBinding *x = a, *y = b;
    return x->binding < y->binding ? -1 : x->binding > y->binding;
}

static VkResult VKAPI_CALL gl_CreateDescriptorSetLayout(VkDevice d, const VkDescriptorSetLayoutCreateInfo *ci, const VkAllocationCallbacks *a,
                                                        VkDescriptorSetLayout *out) {
    (void)d, (void)a;
    VkglSetLayout *l = calloc(1, sizeof *l + ci->bindingCount * sizeof(VkglBinding));
    l->n = ci->bindingCount;
    for (uint32_t i = 0; i < l->n; i++) {
        const VkDescriptorSetLayoutBinding *b = &ci->pBindings[i];
        l->b[i] = (VkglBinding){b->binding, b->descriptorCount, b->descriptorType, kind_of(b->descriptorType), 0};
    }
    qsort(l->b, l->n, sizeof l->b[0], binding_cmp);
    for (uint32_t i = 0; i < l->n; i++) l->b[i].base = l->total, l->total += l->b[i].count;
    *out = (VkDescriptorSetLayout)l;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyDescriptorSetLayout(VkDevice d, VkDescriptorSetLayout l, const VkAllocationCallbacks *a) { (void)d, (void)a; free((void *)l); }

const VkglBinding *vkgl_binding(const VkglSetLayout *l, uint32_t binding) {
    uint32_t lo = 0, hi = l->n;
    while (lo < hi) {
        uint32_t mid = (lo + hi) / 2;
        if (l->b[mid].binding == binding) return &l->b[mid];
        if (l->b[mid].binding < binding) lo = mid + 1; else hi = mid;
    }
    return NULL;
}

// A pool is an arena: sets come from its chunks and go only when it's reset or destroyed (individually freed sets are
// left until then - ImGui's few)
typedef struct Chunk { struct Chunk *next; size_t used, cap; uint8_t data[]; } Chunk;
typedef struct { Chunk *chunks; } VkglPool;

static VkResult VKAPI_CALL gl_CreateDescriptorPool(VkDevice d, const VkDescriptorPoolCreateInfo *ci, const VkAllocationCallbacks *a, VkDescriptorPool *out) {
    (void)d, (void)ci, (void)a;
    *out = (VkDescriptorPool)calloc(1, sizeof(VkglPool));
    return VK_SUCCESS;
}
static void pool_free(VkglPool *p) {
    for (Chunk *c = p->chunks, *n; c; c = n) { n = c->next; free(c); }
    p->chunks = NULL;
}
static void VKAPI_CALL gl_DestroyDescriptorPool(VkDevice d, VkDescriptorPool pool, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    if (pool) pool_free((VkglPool *)pool), free((void *)pool);
}
static VkResult VKAPI_CALL gl_ResetDescriptorPool(VkDevice d, VkDescriptorPool pool, VkDescriptorPoolResetFlags f) {
    (void)d, (void)f;
    VkglPool *p = (VkglPool *)pool;
    // (keep the first chunk, emptied: most resets refill about as much)
    Chunk *keep = p->chunks;
    if (keep) {
        for (Chunk *c = keep->next, *n; c; c = n) { n = c->next; free(c); }
        keep->next = NULL, keep->used = 0;
    }
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_AllocateDescriptorSets(VkDevice d, const VkDescriptorSetAllocateInfo *ai, VkDescriptorSet *out) {
    (void)d;
    VkglPool *p = (VkglPool *)ai->descriptorPool;
    for (uint32_t i = 0; i < ai->descriptorSetCount; i++) {
        VkglSetLayout *l = (VkglSetLayout *)ai->pSetLayouts[i];
        size_t size = (sizeof(VkglSet) + l->total * sizeof(VkglDesc) + 15) & ~(size_t)15;
        Chunk *c = p->chunks;
        if (!c || c->used + size > c->cap) {
            size_t cap = size > (256u << 10) ? size : (256u << 10);
            Chunk *n = malloc(sizeof *n + cap);
            n->used = 0, n->cap = cap;
            // (the full one goes behind the new: a reset keeps the newest)
            n->next = c;
            p->chunks = c = n;
        }
        VkglSet *s = (VkglSet *)(c->data + c->used);
        c->used += size;
        memset(s, 0, size);
        s->layout = l;
        out[i] = (VkDescriptorSet)s;
    }
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_FreeDescriptorSets(VkDevice d, VkDescriptorPool p, uint32_t n, const VkDescriptorSet *s) {
    (void)d, (void)p, (void)n, (void)s;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_UpdateDescriptorSets(VkDevice d, uint32_t nw, const VkWriteDescriptorSet *w, uint32_t nc, const VkCopyDescriptorSet *cp) {
    (void)d, (void)nc, (void)cp;
    for (uint32_t i = 0; i < nw; i++) {
        VkglSet *s = (VkglSet *)w[i].dstSet;
        const VkglBinding *b = vkgl_binding(s->layout, w[i].dstBinding);
        if (!b) continue;
        uint32_t idx = b->base + w[i].dstArrayElement;
        for (uint32_t k = 0; k < w[i].descriptorCount && idx + k < s->layout->total; k++) {
            VkglDesc *e = &s->d[idx + k];
            e->type = w[i].descriptorType;
            switch (w[i].descriptorType) {
            case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
            case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
                e->buf = (VkglBuffer *)w[i].pBufferInfo[k].buffer;
                e->off = w[i].pBufferInfo[k].offset, e->range = w[i].pBufferInfo[k].range;
                break;
            default:
                e->view = (VkglView *)w[i].pImageInfo[k].imageView;
                if (w[i].descriptorType == VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER || w[i].descriptorType == VK_DESCRIPTOR_TYPE_SAMPLER)
                    e->smp = (VkglSampler *)w[i].pImageInfo[k].sampler;
            }
        }
    }
}

// ================================================================== pipeline layouts: every descriptor's GL binding point
static VkResult VKAPI_CALL gl_CreatePipelineLayout(VkDevice d, const VkPipelineLayoutCreateInfo *ci, const VkAllocationCallbacks *a, VkPipelineLayout *out) {
    (void)d, (void)a;
    VkglPipeLayout *l = calloc(1, sizeof *l);
    l->nsets = ci->setLayoutCount < VKGL_MAX_SETS ? ci->setLayoutCount : VKGL_MAX_SETS;
    uint32_t next[VKGL_KINDS] = {VKGL_PUSH_SLOT + 1, 0, 0, 0};
    for (uint32_t s = 0; s < l->nsets; s++) {
        VkglSetLayout *sl = (VkglSetLayout *)ci->pSetLayouts[s];
        l->sets[s] = sl;
        if (!sl) continue;
        l->slot[s] = calloc(sl->total ? sl->total : 1, sizeof(uint32_t));
        for (uint32_t b = 0; b < sl->n; b++)
            for (uint32_t e = 0; e < sl->b[b].count; e++) l->slot[s][sl->b[b].base + e] = next[sl->b[b].kind]++;
    }
    for (uint32_t i = 0; i < ci->pushConstantRangeCount; i++) {
        uint32_t end = ci->pPushConstantRanges[i].offset + ci->pPushConstantRanges[i].size;
        if (end > l->push_size) l->push_size = end;
    }
    *out = (VkPipelineLayout)l;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyPipelineLayout(VkDevice d, VkPipelineLayout pl, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    VkglPipeLayout *l = (VkglPipeLayout *)pl;
    if (!l) return;
    for (uint32_t s = 0; s < l->nsets; s++) free(l->slot[s]);
    free(l);
}

// ================================================================== SPIR-V -> GLSL
static __thread char spvc_last[256];  // (the last error: an attempt that fails quietly, then the other way - to_glsl)
static void spvc_err(void *u, const char *e) {
    (void)u;
    snprintf(spvc_last, sizeof spvc_last, "%s", e);
}

// Replaces every `from` in *s (malloc'd) with `to`
static void subst(char **s, const char *from, const char *to) {
    size_t nf = strlen(from), nt = strlen(to), n = 0;
    for (const char *p = *s; (p = strstr(p, from)); p += nf) n++;
    if (!n) return;
    char *out = malloc(strlen(*s) + n * (nt > nf ? nt - nf : 0) + 1), *o = out;
    const char *p = *s, *q;
    while ((q = strstr(p, from))) {
        memcpy(o, p, (size_t)(q - p)), o += q - p;
        memcpy(o, to, nt), o += nt;
        p = q + nf;
    }
    strcpy(o, p);
    free(*s);
    *s = out;
}

// GLSL written with Vulkan semantics (SPIRV-Cross writes subgroup shuffles only so), made OpenGL's: push constants a
// uniform block at binding 0, specialization constants plain ones (their values were set), the work group size
// literal, Vulkan's vertex and instance numbers GL's. The subgroup functions stay: GL_KHR_shader_subgroup (NVIDIA's
// OpenGL has it).
static void vulkan_to_gl(char **s, const VkSpecializationInfo *spec) {
    subst(s, "layout(push_constant, std430) uniform", "layout(binding = 0, std140) uniform");
    subst(s, "layout(push_constant, std140) uniform", "layout(binding = 0, std140) uniform");
    subst(s, "layout(push_constant) uniform", "layout(binding = 0, std140) uniform");
    for (int id = 0; id < 8; id++) {
        char from[48];
        snprintf(from, sizeof from, "layout(constant_id = %d) const", id);
        subst(s, from, "const");
        static const char *const axis[3] = {"x", "y", "z"};
        for (int a = 0; a < 3; a++) {
            snprintf(from, sizeof from, "local_size_%s_id = %d", axis[a], id);
            if (!strstr(*s, from)) continue;
            uint32_t v = 1;
            for (uint32_t k = 0; spec && k < spec->mapEntryCount; k++)
                if (spec->pMapEntries[k].constantID == (uint32_t)id && spec->pMapEntries[k].size == 4)
                    memcpy(&v, (const uint8_t *)spec->pData + spec->pMapEntries[k].offset, 4);
            char to[48];
            snprintf(to, sizeof to, "local_size_%s = %u", axis[a], v);
            subst(s, from, to);
        }
    }
    if (strstr(*s, "gl_InstanceIndex")) {
        subst(s, "gl_InstanceIndex", "(gl_InstanceID + gl_BaseInstanceARB)");
        subst(s, "#version 450\n", "#version 450\n#extension GL_ARB_shader_draw_parameters : require\n");
    }
    subst(s, "gl_VertexIndex", "gl_VertexID");
}

// GLSL for one stage of a pipeline with layout l (malloc'd), or NULL (logged). clip: the clip distances it writes.
// prefix: the stage's, put in front of its resources' names - a GL program has one namespace for the uniform blocks and
// samplers of all its stages, where Vulkan's sets keep the vertex shader's CB3 apart from the fragment shader's.
static char *to_glsl_as(const VkglModule *m, const VkglPipeLayout *l, const VkSpecializationInfo *spec, int *clip,
                       const char *prefix, bool vulkan, uint32_t *inputs) {
    spvc_context ctx;
    if (spvc_context_create(&ctx) != SPVC_SUCCESS) return NULL;
    spvc_context_set_error_callback(ctx, spvc_err, NULL);
    spvc_parsed_ir ir;
    spvc_compiler comp;
    char *out = NULL;
    if (spvc_context_parse_spirv(ctx, m->spv, m->n, &ir) != SPVC_SUCCESS ||
        spvc_context_create_compiler(ctx, SPVC_BACKEND_GLSL, ir, SPVC_CAPTURE_MODE_TAKE_OWNERSHIP, &comp) != SPVC_SUCCESS)
        goto done;
    spvc_compiler_options o;
    spvc_compiler_create_compiler_options(comp, &o);
    spvc_compiler_options_set_uint(o, SPVC_COMPILER_OPTION_GLSL_VERSION, 450);
    spvc_compiler_options_set_bool(o, SPVC_COMPILER_OPTION_GLSL_ES, SPVC_FALSE);
    spvc_compiler_options_set_bool(o, SPVC_COMPILER_OPTION_GLSL_VULKAN_SEMANTICS, vulkan ? SPVC_TRUE : SPVC_FALSE);
    spvc_compiler_options_set_bool(o, SPVC_COMPILER_OPTION_GLSL_EMIT_PUSH_CONSTANT_AS_UNIFORM_BUFFER, SPVC_TRUE);
    spvc_compiler_options_set_bool(o, SPVC_COMPILER_OPTION_FIXUP_DEPTH_CONVENTION, SPVC_FALSE);  // (glClipControl)
    spvc_compiler_options_set_bool(o, SPVC_COMPILER_OPTION_FLIP_VERTEX_Y, SPVC_FALSE);
    spvc_compiler_install_compiler_options(comp, o);
    // (gl_FragCoord counts window rows from memory row 0, as Vulkan's does: no origin_upper_left)
    spvc_compiler_unset_execution_mode(comp, SpvExecutionModeOriginUpperLeft);
    spvc_resources res;
    spvc_compiler_create_shader_resources(comp, &res);
    if (inputs && !strcmp(prefix, "vs_")) {  // (vertex inputs: GL has 16 locations, Maxwell 32 - compacted when past 16)
        const spvc_reflected_resource *list;
        size_t n;
        spvc_resources_get_resource_list_for_type(res, SPVC_RESOURCE_TYPE_STAGE_INPUT, &list, &n);
        uint32_t mask = 0;
        for (size_t i = 0; i < n; i++) {
            unsigned loc = spvc_compiler_get_decoration(comp, list[i].id, SpvDecorationLocation);
            if (loc < 32) mask |= 1u << loc;
        }
        *inputs = mask;
        if (mask >> 16)
            for (size_t i = 0; i < n; i++) {
                unsigned loc = spvc_compiler_get_decoration(comp, list[i].id, SpvDecorationLocation);
                if (loc < 32) spvc_compiler_set_decoration(comp, list[i].id, SpvDecorationLocation, (unsigned)__builtin_popcount(mask & ((1u << loc) - 1)));
            }
    }
    static const spvc_resource_type types[] = {SPVC_RESOURCE_TYPE_UNIFORM_BUFFER, SPVC_RESOURCE_TYPE_STORAGE_BUFFER,
                                               SPVC_RESOURCE_TYPE_SAMPLED_IMAGE, SPVC_RESOURCE_TYPE_STORAGE_IMAGE,
                                               SPVC_RESOURCE_TYPE_SEPARATE_IMAGE};
    for (size_t t = 0; t < sizeof types / sizeof *types; t++) {
        const spvc_reflected_resource *list;
        size_t n;
        spvc_resources_get_resource_list_for_type(res, types[t], &list, &n);
        for (size_t i = 0; i < n; i++) {
            unsigned set = spvc_compiler_get_decoration(comp, list[i].id, SpvDecorationDescriptorSet);
            unsigned binding = spvc_compiler_get_decoration(comp, list[i].id, SpvDecorationBinding);
            const VkglBinding *b = set < l->nsets && l->sets[set] ? vkgl_binding(l->sets[set], binding) : NULL;
            spvc_compiler_unset_decoration(comp, list[i].id, SpvDecorationDescriptorSet);
            spvc_compiler_set_decoration(comp, list[i].id, SpvDecorationBinding, b ? l->slot[set][b->base] : 0);
            char nm[256];
            snprintf(nm, sizeof nm, "%s%s", prefix, list[i].name && *list[i].name ? list[i].name : "r");
            spvc_compiler_set_name(comp, list[i].id, nm);
            if (types[t] == SPVC_RESOURCE_TYPE_UNIFORM_BUFFER || types[t] == SPVC_RESOURCE_TYPE_STORAGE_BUFFER) {
                const char *bn = spvc_compiler_get_name(comp, list[i].base_type_id);
                snprintf(nm, sizeof nm, "%s%s_%u_%u", prefix, bn && *bn ? bn : "B", set, binding);
                spvc_compiler_set_name(comp, list[i].base_type_id, nm);
            }
        }
    }
    {
        const spvc_reflected_resource *list;
        size_t n;
        spvc_resources_get_resource_list_for_type(res, SPVC_RESOURCE_TYPE_PUSH_CONSTANT, &list, &n);
        for (size_t i = 0; i < n; i++) {
            spvc_compiler_set_decoration(comp, list[i].id, SpvDecorationBinding, VKGL_PUSH_SLOT);
            char nm[128];
            snprintf(nm, sizeof nm, "%spush", prefix);
            spvc_compiler_set_name(comp, list[i].base_type_id, nm);
            snprintf(nm, sizeof nm, "%spc", prefix);
            spvc_compiler_set_name(comp, list[i].id, nm);
        }
    }
    if (spec) {
        const spvc_specialization_constant *sc;
        size_t n;
        spvc_compiler_get_specialization_constants(comp, &sc, &n);
        for (size_t i = 0; i < n; i++)
            for (uint32_t k = 0; k < spec->mapEntryCount; k++)
                if (spec->pMapEntries[k].constantID == sc[i].constant_id && spec->pMapEntries[k].size == 4) {
                    uint32_t v;
                    memcpy(&v, (const uint8_t *)spec->pData + spec->pMapEntries[k].offset, 4);
                    spvc_constant_set_scalar_u32(spvc_compiler_get_constant_handle(comp, sc[i].id), 0, 0, v);
                }
    }
    const char *src;
    if (spvc_compiler_compile(comp, &src) != SPVC_SUCCESS) goto done;
    out = strdup(src);
    if (vulkan) vulkan_to_gl(&out, spec);
    if (clip) {  // (the declarations': "float gl_ClipDistance[N];" - the largest)
        *clip = 0;
        for (const char *c = out; (c = strstr(c, "float gl_ClipDistance[")); c++) {
            int k = atoi(c + 22);
            if (k > *clip) *clip = k;
        }
    }
done:
    spvc_context_destroy(ctx);
    return out;
}

static char *to_glsl(const VkglModule *m, const VkglPipeLayout *l, const VkSpecializationInfo *spec, int *clip, const char *prefix,
                     uint32_t *inputs) {
    spvc_last[0] = 0;
    char *out = to_glsl_as(m, l, spec, clip, prefix, false, inputs);
    if (!out && strstr(spvc_last, "Vulkan semantics")) out = to_glsl_as(m, l, spec, clip, prefix, true, inputs);
    if (!out) {
        static _Atomic int n;
        if (atomic_fetch_add(&n, 1) < 20) LOG("[gl] SPIRV-Cross: %s\n", spvc_last);
    }
    return out;
}

static GLuint compile(GLenum stage, const char *src, const char *what) {
    GLuint s = gl_CreateShader(stage);
    gl_ShaderSource(s, 1, &src, NULL);
    gl_CompileShader(s);
    GLint ok = 0;
    gl_GetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        static _Atomic int n;
        int k = atomic_fetch_add(&n, 1);
        char log[4096] = "";
        GLsizei len = 0;
        gl_GetShaderInfoLog(s, sizeof log, &len, log);
        for (GLsizei i = 0; i < len; i++) if (log[i] == '\n' || log[i] == '\r') log[i] = ' ';  // (one line)
        if (k < 20) LOG("[gl] %s shader failed to compile: %s\n", what, log);
        const char *dump = getenv("LARECOMP_GL_DUMP");  // (debug) a folder: each failed shader's GLSL and log there
        if (dump && k < 200) {
            char path[1024];
            snprintf(path, sizeof path, "%s/fail_%03d_%s.glsl", dump, k, what);
            FILE *f = fopen(path, "wb");
            if (f) { fprintf(f, "// %s\n%s", log, src); fclose(f); }
        }
        gl_DeleteShader(s);
        return 0;
    }
    return s;
}

// Programs by their stages' GLSL: a GL program holds no blend, depth or vertex input state, so the pipelines Vulkan
// makes per such state share one (and its compile). Programs are shared between the contexts.
typedef struct Prog {
    uint64_t hash;
    size_t len;
    GLuint prog;
    GLint base_instance_loc;
    int clip, refs;
    uint32_t inputs;  // the vertex shader's input locations (compacted by rank where some lie past 15: to_glsl)
    struct Prog *next;
} Prog;
static Prog *progs[1024];
static pthread_mutex_t prog_lock = PTHREAD_MUTEX_INITIALIZER;

// The program of these stages (a reference taken), or NULL (logged)
static Prog *get_program(const VkPipelineShaderStageCreateInfo *st, uint32_t n, const VkglPipeLayout *l) {
    char *src[4] = {0};
    GLenum stage[4];
    uint32_t ns = 0;
    int clip = 0;
    uint32_t inputs = 0;
    uint64_t h = 0xcbf29ce484222325ull;
    size_t len = 0;
    Prog *pr = NULL;
    for (uint32_t i = 0; i < n && ns < 4; i++) {
        stage[ns] = st[i].stage == VK_SHADER_STAGE_VERTEX_BIT ? GL_VERTEX_SHADER : st[i].stage == VK_SHADER_STAGE_FRAGMENT_BIT ? GL_FRAGMENT_SHADER
                  : st[i].stage == VK_SHADER_STAGE_GEOMETRY_BIT ? GL_GEOMETRY_SHADER : GL_COMPUTE_SHADER;
        int c = 0;
        src[ns] = to_glsl((const VkglModule *)st[i].module, l, st[i].pSpecializationInfo, &c,
                          stage[ns] == GL_VERTEX_SHADER ? "vs_" : stage[ns] == GL_FRAGMENT_SHADER ? "fs_" : stage[ns] == GL_GEOMETRY_SHADER ? "gs_" : "cs_",
                          &inputs);
        if (!src[ns]) goto out;
        if (stage[ns] == GL_VERTEX_SHADER || stage[ns] == GL_GEOMETRY_SHADER) clip = c;
        h = (h ^ stage[ns]) * 0x100000001B3ull;
        for (const char *q = src[ns]; *q; q++) h = (h ^ (uint8_t)*q) * 0x100000001B3ull;
        len += strlen(src[ns]);
        ns++;
    }
    pthread_mutex_lock(&prog_lock);
    for (pr = progs[h & 1023]; pr && (pr->hash != h || pr->len != len); pr = pr->next) {}
    if (pr) pr->refs++;
    pthread_mutex_unlock(&prog_lock);
    if (pr) goto out;
    vkgl_enter();
    GLuint sh[4] = {0}, prog = 0;
    uint32_t nc = 0;
    for (; nc < ns; nc++) {
        sh[nc] = compile(stage[nc], src[nc], stage[nc] == GL_VERTEX_SHADER ? "vertex" : stage[nc] == GL_FRAGMENT_SHADER ? "fragment"
                                         : stage[nc] == GL_GEOMETRY_SHADER ? "geometry" : "compute");
        if (!sh[nc]) break;
    }
    if (nc == ns) {
        prog = gl_CreateProgram();
        for (uint32_t i = 0; i < ns; i++) gl_AttachShader(prog, sh[i]);
        gl_LinkProgram(prog);
        GLint ok = 0;
        gl_GetProgramiv(prog, GL_LINK_STATUS, &ok);
        if (!ok) {
            static _Atomic int nl;
            if (atomic_fetch_add(&nl, 1) < 10) {
                char log[2048];
                gl_GetProgramInfoLog(prog, sizeof log, NULL, log);
                LOG("[gl] program failed to link: %s\n", log);
            }
            gl_DeleteProgram(prog);
            prog = 0;
        }
    }
    for (uint32_t i = 0; i < ns; i++) if (sh[i]) { if (prog) gl_DetachShader(prog, sh[i]); gl_DeleteShader(sh[i]); }
    GLint bil = prog ? gl_GetUniformLocation(prog, "SPIRV_Cross_BaseInstance") : -1;
    vkgl_leave();
    if (!prog) goto out;
    pthread_mutex_lock(&prog_lock);
    Prog *again;  // (another thread made the same one meanwhile: keep that one)
    for (again = progs[h & 1023]; again && (again->hash != h || again->len != len); again = again->next) {}
    if (again) {
        again->refs++;
        pr = again;
    } else {
        pr = calloc(1, sizeof *pr);
        pr->hash = h, pr->len = len, pr->prog = prog, pr->base_instance_loc = bil, pr->clip = clip, pr->refs = 1;
        pr->inputs = inputs;
        pr->next = progs[h & 1023];
        progs[h & 1023] = pr;
    }
    pthread_mutex_unlock(&prog_lock);
    if (again) { vkgl_enter(); gl_DeleteProgram(prog); vkgl_leave(); }
out:
    for (uint32_t i = 0; i < ns; i++) free(src[i]);
    return pr;
}

static void put_program(GLuint prog) {
    pthread_mutex_lock(&prog_lock);
    Prog **pp = NULL;
    for (int b = 0; b < 1024 && !pp; b++)
        for (Prog **q = &progs[b]; *q; q = &(*q)->next)
            if ((*q)->prog == prog) { pp = q; break; }
    Prog *dead = NULL;
    if (pp && --(*pp)->refs == 0) { dead = *pp; *pp = dead->next; }
    pthread_mutex_unlock(&prog_lock);
    if (dead) {
        vkgl_enter();
        gl_DeleteProgram(dead->prog);
        vkgl_leave();
        free(dead);
    }
}

// ================================================================== pipelines
static const GLenum compare_ops[8] = {GL_NEVER, GL_LESS, GL_EQUAL, GL_LEQUAL, GL_GREATER, GL_NOTEQUAL, GL_GEQUAL, GL_ALWAYS};
static const GLenum stencil_ops[8] = {GL_KEEP, GL_ZERO, GL_REPLACE, GL_INCR, GL_DECR, GL_INVERT, GL_INCR_WRAP, GL_DECR_WRAP};
static GLenum blend_factor(VkBlendFactor f) {
    static const GLenum m[] = {GL_ZERO, GL_ONE, GL_SRC_COLOR, GL_ONE_MINUS_SRC_COLOR, GL_DST_COLOR, GL_ONE_MINUS_DST_COLOR,
                               GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_DST_ALPHA, GL_ONE_MINUS_DST_ALPHA, GL_CONSTANT_COLOR,
                               GL_ONE_MINUS_CONSTANT_COLOR, GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA, GL_SRC_ALPHA_SATURATE,
                               GL_SRC1_COLOR, GL_ONE_MINUS_SRC1_COLOR, GL_SRC1_ALPHA, GL_ONE_MINUS_SRC1_ALPHA};
    return (unsigned)f < sizeof m / sizeof *m ? m[f] : GL_ONE;
}
static GLenum blend_op(VkBlendOp o) {
    switch (o) {
    case VK_BLEND_OP_SUBTRACT: return GL_FUNC_SUBTRACT;
    case VK_BLEND_OP_REVERSE_SUBTRACT: return GL_FUNC_REVERSE_SUBTRACT;
    case VK_BLEND_OP_MIN: return GL_MIN;
    case VK_BLEND_OP_MAX: return GL_MAX;
    default: return GL_FUNC_ADD;
    }
}
static GLenum topology(VkPrimitiveTopology t) {
    static const GLenum m[] = {GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN,
                               GL_LINES_ADJACENCY, GL_LINE_STRIP_ADJACENCY, GL_TRIANGLES_ADJACENCY, GL_TRIANGLE_STRIP_ADJACENCY, GL_PATCHES};
    return (unsigned)t < sizeof m / sizeof *m ? m[t] : GL_TRIANGLES;
}

static VkglPipeline *graphics(const VkGraphicsPipelineCreateInfo *ci) {
    VkglPipeline *p = calloc(1, sizeof *p);
    p->layout = (VkglPipeLayout *)ci->layout;
    p->base_instance_loc = -1;
    Prog *pr = get_program(ci->pStages, ci->stageCount, p->layout);
    int clip = pr ? pr->clip : 0;
    if (pr) p->prog = pr->prog, p->base_instance_loc = pr->base_instance_loc;
    if (ci->pDynamicState)
        for (uint32_t i = 0; i < ci->pDynamicState->dynamicStateCount; i++) p->dyn |= VKGL_DYN_BIT(ci->pDynamicState->pDynamicStates[i]);
    const VkPipelineInputAssemblyStateCreateInfo *ia = ci->pInputAssemblyState;
    p->mode = ia ? topology(ia->topology) : GL_TRIANGLES;
    p->restart = ia && ia->primitiveRestartEnable;
    const VkPipelineVertexInputStateCreateInfo *vi = ci->pVertexInputState;
    if (vi) {
        // (GL has 16 vertex buffer bindings and 16 attribute locations: a pipeline's bindings become GL's 0.. in their
        // order, and its attributes follow the vertex shader's compacted locations - Prog.inputs)
        for (uint32_t i = 0; i < vi->vertexBindingDescriptionCount && p->nbind < 16; i++) {
            const VkVertexInputBindingDescription *b = &vi->pVertexBindingDescriptions[i];
            p->bind[p->nbind++] = (typeof(p->bind[0])){b->binding, b->stride, b->inputRate == VK_VERTEX_INPUT_RATE_INSTANCE ? 1 : 0};
        }
        uint32_t inputs = pr ? pr->inputs : 0;
        for (uint32_t i = 0; i < vi->vertexAttributeDescriptionCount && p->nattr < 32; i++) {
            const VkVertexInputAttributeDescription *a = &vi->pVertexAttributeDescriptions[i];
            uint32_t loc = a->location, gb = UINT32_MAX;
            if (loc >= 32 || !(inputs >> loc & 1)) continue;  // (an input the shader doesn't read)
            if (inputs >> 16) loc = (uint32_t)__builtin_popcount(inputs & ((1u << loc) - 1));
            for (uint32_t k = 0; k < p->nbind; k++) if (p->bind[k].binding == a->binding) gb = k;
            if (loc >= 16 || gb == UINT32_MAX) continue;
            p->attr[p->nattr++] = (typeof(p->attr[0])){loc, gb, a->offset, vkgl_fmt(a->format)};
        }
        for (const VkBaseInStructure *s = vi->pNext; s; s = s->pNext)
            if (s->sType == VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_DIVISOR_STATE_CREATE_INFO_EXT) {
                const VkPipelineVertexInputDivisorStateCreateInfoEXT *dv = (const void *)s;
                for (uint32_t k = 0; k < dv->vertexBindingDivisorCount; k++)
                    for (uint32_t i = 0; i < p->nbind; i++)
                        if (p->bind[i].binding == dv->pVertexBindingDivisors[k].binding) p->bind[i].divisor = dv->pVertexBindingDivisors[k].divisor;
            }
    }
    const VkPipelineRasterizationStateCreateInfo *rs = ci->pRasterizationState;
    if (rs) {
        p->depth_clamp = rs->depthClampEnable;
        p->discard = rs->rasterizerDiscardEnable;
        p->line_mode = rs->polygonMode == VK_POLYGON_MODE_LINE;
        p->cull_on = rs->cullMode != VK_CULL_MODE_NONE;
        p->cull = rs->cullMode == VK_CULL_MODE_FRONT_BIT ? GL_FRONT : rs->cullMode == VK_CULL_MODE_BACK_BIT ? GL_BACK : GL_FRONT_AND_BACK;
        p->front = rs->frontFace == VK_FRONT_FACE_COUNTER_CLOCKWISE ? GL_CCW : GL_CW;
        p->depth_bias_on = rs->depthBiasEnable;
        p->bias_const = rs->depthBiasConstantFactor, p->bias_clamp = rs->depthBiasClamp, p->bias_slope = rs->depthBiasSlopeFactor;
        p->line_width = rs->lineWidth;
    }
    const VkPipelineMultisampleStateCreateInfo *ms = ci->pMultisampleState;
    p->samples = ms ? ms->rasterizationSamples : 1;
    p->a2c = ms && ms->alphaToCoverageEnable;
    const VkPipelineDepthStencilStateCreateInfo *ds = ci->pDepthStencilState;
    if (ds) {
        p->depth_test = ds->depthTestEnable, p->depth_write = ds->depthWriteEnable;
        p->depth_op = compare_ops[ds->depthCompareOp & 7];
        p->stencil_test = ds->stencilTestEnable;
        const VkStencilOpState *f[2] = {&ds->front, &ds->back};
        for (int k = 0; k < 2; k++)
            p->st[k] = (typeof(p->st[0])){stencil_ops[f[k]->failOp & 7], stencil_ops[f[k]->passOp & 7], stencil_ops[f[k]->depthFailOp & 7],
                                          compare_ops[f[k]->compareOp & 7], f[k]->compareMask, f[k]->writeMask, f[k]->reference};
    } else {
        p->depth_op = GL_ALWAYS;
    }
    const VkPipelineColorBlendStateCreateInfo *cb = ci->pColorBlendState;
    if (cb) {
        p->ncolor = cb->attachmentCount < 8 ? cb->attachmentCount : 8;
        for (uint32_t i = 0; i < p->ncolor; i++) {
            const VkPipelineColorBlendAttachmentState *a = &cb->pAttachments[i];
            p->blend[i] = (typeof(p->blend[0])){a->blendEnable, blend_factor(a->srcColorBlendFactor), blend_factor(a->dstColorBlendFactor),
                                                blend_factor(a->srcAlphaBlendFactor), blend_factor(a->dstAlphaBlendFactor),
                                                blend_op(a->colorBlendOp), blend_op(a->alphaBlendOp), (uint8_t)a->colorWriteMask};
        }
        memcpy(p->blend_const, cb->blendConstants, 16);
    }
    p->clip = clip > 8 ? 8 : (uint32_t)clip;
    return p;
}

static VkResult VKAPI_CALL gl_CreateGraphicsPipelines(VkDevice d, VkPipelineCache c, uint32_t n, const VkGraphicsPipelineCreateInfo *ci,
                                                      const VkAllocationCallbacks *a, VkPipeline *out) {
    (void)d, (void)c, (void)a;
    VkResult r = VK_SUCCESS;
    for (uint32_t i = 0; i < n; i++) {
        VkglPipeline *p = graphics(&ci[i]);
        if (!p->prog) { free(p); out[i] = VK_NULL_HANDLE; r = VK_ERROR_INVALID_SHADER_NV; continue; }
        out[i] = (VkPipeline)p;
    }
    return r;
}

static VkResult VKAPI_CALL gl_CreateComputePipelines(VkDevice d, VkPipelineCache c, uint32_t n, const VkComputePipelineCreateInfo *ci,
                                                     const VkAllocationCallbacks *a, VkPipeline *out) {
    (void)d, (void)c, (void)a;
    VkResult r = VK_SUCCESS;
    for (uint32_t i = 0; i < n; i++) {
        VkglPipeline *p = calloc(1, sizeof *p);
        p->compute = true;
        p->layout = (VkglPipeLayout *)ci[i].layout;
        p->base_instance_loc = -1;
        Prog *pr = get_program(&ci[i].stage, 1, p->layout);
        if (pr) p->prog = pr->prog;
        if (!p->prog) { free(p); out[i] = VK_NULL_HANDLE; r = VK_ERROR_INVALID_SHADER_NV; continue; }
        out[i] = (VkPipeline)p;
    }
    return r;
}

static void VKAPI_CALL gl_DestroyPipeline(VkDevice d, VkPipeline pipe, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    VkglPipeline *p = (VkglPipeline *)pipe;
    if (!p) return;
    if (p->prog) put_program(p->prog);
    // (its vertex arrays belong to the contexts that drew with it: left there - pipelines are rarely destroyed)
    free(p);
}

static VkResult VKAPI_CALL gl_CreateRenderPass(VkDevice d, const VkRenderPassCreateInfo *ci, const VkAllocationCallbacks *a, VkRenderPass *out) {
    (void)d, (void)ci, (void)a, (void)out;
    return VK_ERROR_FEATURE_NOT_PRESENT;  // (dynamic rendering is reported: render passes aren't made)
}
static void VKAPI_CALL gl_DestroyRenderPass(VkDevice d, VkRenderPass rp, const VkAllocationCallbacks *a) { (void)d, (void)rp, (void)a; }
static VkResult VKAPI_CALL gl_CreateFramebuffer(VkDevice d, const VkFramebufferCreateInfo *ci, const VkAllocationCallbacks *a, VkFramebuffer *out) {
    (void)d, (void)ci, (void)a, (void)out;
    return VK_ERROR_FEATURE_NOT_PRESENT;
}
static void VKAPI_CALL gl_DestroyFramebuffer(VkDevice d, VkFramebuffer fb, const VkAllocationCallbacks *a) { (void)d, (void)fb, (void)a; }

// ================================================================== function table
PFN_vkVoidFunction vkgl_pipe_proc(const char *name) {
    static const struct { const char *n; PFN_vkVoidFunction f; } tab[] = {
#define E(x) {"vk" #x, (PFN_vkVoidFunction)gl_##x},
        E(CreateShaderModule) E(DestroyShaderModule) E(CreatePipelineCache) E(GetPipelineCacheData) E(CreateDescriptorSetLayout)
        E(DestroyDescriptorSetLayout) E(CreateDescriptorPool) E(DestroyDescriptorPool) E(ResetDescriptorPool)
        E(AllocateDescriptorSets) E(FreeDescriptorSets) E(UpdateDescriptorSets) E(CreatePipelineLayout) E(DestroyPipelineLayout)
        E(CreateGraphicsPipelines) E(CreateComputePipelines) E(DestroyPipeline) E(CreateRenderPass) E(DestroyRenderPass)
        E(CreateFramebuffer) E(DestroyFramebuffer)
#undef E
    };
    for (size_t i = 0; i < sizeof tab / sizeof *tab; i++)
        if (!strcmp(tab[i].n, name)) return tab[i].f;
    return NULL;
}
