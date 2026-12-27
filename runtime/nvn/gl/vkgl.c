// Vulkan on OpenGL (vkgl.h): contexts, the device, memory, images, samplers, synchronization, the swapchain and the
// function table. Command buffers: vkgl_cmd.c. Shaders, descriptors, pipelines: vkgl_pipe.c.
#include <pthread.h>
#include <stdio.h>

#include "vkgl_internal.h"

#define GL_FN_DEF(ret, name, args) PFN_gl_##name gl_##name;
GL_FUNCS(GL_FN_DEF)
#undef GL_FN_DEF

const char *glfn_load(void) {
#define GL_FN_LOAD(ret, name, args) \
    if (!(gl_##name = (PFN_gl_##name)SDL_GL_GetProcAddress("gl" #name))) return "gl" #name;
    GL_FUNCS(GL_FN_LOAD)
#undef GL_FN_LOAD
    return NULL;
}

// ================================================================== contexts
SDL_Window *vkgl_window;
static VkglCtx ctxs[VKGL_MAX_CTX];
static int nctx;
static pthread_mutex_t ctx_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ctx_cond = PTHREAD_COND_INITIALIZER;
static __thread VkglCtx *t_ctx;   // this thread's own context (sticky)
static __thread VkglCtx *t_lent;  // a pool context lent to this thread (vkgl_enter / vkgl_leave)
static __thread int t_depth;
static char desc[256];
const char *vkgl_description(void) { return desc; }

// WGL: making contexts current on one window from several threads at once failed now and then ("the handle is
// invalid"): every make-current and swap is done under one lock
static pthread_mutex_t dc_lock = PTHREAD_MUTEX_INITIALIZER;
static bool gl_make_current(SDL_Window *w, SDL_GLContext c) {
    pthread_mutex_lock(&dc_lock);
    bool ok = SDL_GL_MakeCurrent(w, c);
    pthread_mutex_unlock(&dc_lock);
    return ok;
}
static void gl_swap(void) {
    pthread_mutex_lock(&dc_lock);
    SDL_GL_SwapWindow(vkgl_window);
    pthread_mutex_unlock(&dc_lock);
}

// Contexts: [0] the window's first (the thread that made the surface: the start screen's), [1] the poller's, the
// rest given out: sticky to threads that submit or present, lent per call to the others (pipeline builds)
#define CTX_STICKY_FROM 2
#define CTX_POOL_FROM 6

VkglCtx *vkgl_sticky(void) {
    if (t_ctx) return t_ctx;
    pthread_mutex_lock(&ctx_lock);
    for (int i = CTX_STICKY_FROM; i < CTX_POOL_FROM && i < nctx; i++)
        if (!ctxs[i].busy) {
            ctxs[i].busy = 1;
            ctxs[i].sticky = true;
            t_ctx = &ctxs[i];
            break;
        }
    pthread_mutex_unlock(&ctx_lock);
    if (t_ctx && !gl_make_current(t_ctx->win, t_ctx->gl)) LOG("[gl] context for a thread: %s\n", SDL_GetError());
    if (!t_ctx) LOG("[gl] out of contexts for the threads that submit\n");
    return t_ctx;
}

void vkgl_enter(void) {
    if (t_ctx || t_depth++) return;
    pthread_mutex_lock(&ctx_lock);
    for (;;) {
        for (int i = CTX_POOL_FROM; i < nctx && !t_lent; i++)
            if (!ctxs[i].busy) ctxs[i].busy = 1, t_lent = &ctxs[i];
        if (t_lent) break;
        pthread_cond_wait(&ctx_cond, &ctx_lock);
    }
    pthread_mutex_unlock(&ctx_lock);
    if (!gl_make_current(t_lent->win, t_lent->gl)) {
        static int n;
        if (n++ < 5) LOG("[gl] a lent context (%d) not made current: %s\n", t_lent->id, SDL_GetError());
    }
}

void vkgl_leave(void) {
    if (t_ctx || --t_depth) return;
    gl_Finish();  // (complete before the context that uses them binds them)
    gl_make_current(t_lent->win, NULL);
    pthread_mutex_lock(&ctx_lock);
    t_lent->busy = 0;
    t_lent = NULL;
    pthread_cond_signal(&ctx_cond);
    pthread_mutex_unlock(&ctx_lock);
}

static void APIENTRY gl_debug(GLenum src, GLenum type, GLuint id, GLenum sev, GLsizei len, const GLchar *msg, const void *u) {
    (void)src, (void)id, (void)len, (void)u;
    static _Atomic int n;
    if (sev != GL_DEBUG_SEVERITY_NOTIFICATION && type != GL_DEBUG_TYPE_PERFORMANCE && atomic_fetch_add(&n, 1) < 200)
        LOG("[gl] %s\n", msg);
}

static bool gl_ext(const char *name) {
    GLint n = 0;
    gl_GetIntegerv(GL_NUM_EXTENSIONS, &n);
    for (GLint i = 0; i < n; i++)
        if (!strcmp((const char *)gl_GetStringi(GL_EXTENSIONS, (GLuint)i), name)) return true;
    return false;
}

static struct {
    GLint max_tex, max_tex3d, max_layers, max_samples, ubo_align, ssbo_align, max_ubo, max_attribs, max_aniso;
    GLint64 max_ssbo;
    bool int64, subgroup, aniso, clamp_offset, shadow_lod, layer_vs;
    uint64_t vram;
    uint32_t vendor;
} caps;

static bool check_context(char *why, size_t n) {
    const char *missing = glfn_load();
    if (missing) { snprintf(why, n, "OpenGL 4.5 is needed (no %s)", missing); return false; }
    GLint maj = 0, min = 0;
    gl_GetIntegerv(GL_MAJOR_VERSION, &maj);
    gl_GetIntegerv(GL_MINOR_VERSION, &min);
    if (maj * 10 + min < 45) { snprintf(why, n, "OpenGL 4.5 is needed (the driver has %d.%d)", maj, min); return false; }
    const char *renderer = (const char *)gl_GetString(GL_RENDERER), *vendor = (const char *)gl_GetString(GL_VENDOR);
    snprintf(desc, sizeof desc, "%s (OpenGL %s)", renderer ? renderer : "?", (const char *)gl_GetString(GL_VERSION));
    caps.vendor = vendor && strstr(vendor, "NVIDIA") ? 0x10DE : vendor && (strstr(vendor, "ATI") || strstr(vendor, "AMD")) ? 0x1002
                : vendor && strstr(vendor, "Intel") ? 0x8086 : 0;
    gl_GetIntegerv(GL_MAX_TEXTURE_SIZE, &caps.max_tex);
    gl_GetIntegerv(GL_MAX_3D_TEXTURE_SIZE, &caps.max_tex3d);
    gl_GetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &caps.max_layers);
    gl_GetIntegerv(GL_MAX_SAMPLES, &caps.max_samples);
    gl_GetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &caps.ubo_align);
    gl_GetIntegerv(GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT, &caps.ssbo_align);
    gl_GetIntegerv(GL_MAX_UNIFORM_BLOCK_SIZE, &caps.max_ubo);
    gl_GetInteger64v(GL_MAX_SHADER_STORAGE_BLOCK_SIZE, &caps.max_ssbo);
    gl_GetIntegerv(GL_MAX_VERTEX_ATTRIBS, &caps.max_attribs);
    caps.int64 = gl_ext("GL_ARB_gpu_shader_int64");
    caps.subgroup = gl_ext("GL_KHR_shader_subgroup");
    caps.aniso = maj * 10 + min >= 46 || gl_ext("GL_ARB_texture_filter_anisotropic") || gl_ext("GL_EXT_texture_filter_anisotropic");
    if (caps.aniso) gl_GetIntegerv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &caps.max_aniso);
    caps.shadow_lod = gl_ext("GL_EXT_texture_shadow_lod");
    caps.layer_vs = (gl_ext("GL_ARB_shader_viewport_layer_array") || gl_ext("GL_NV_viewport_array2")) &&
                    !getenv("LARECOMP_GL_NO_LAYER_VS");  // (test: as an older card, such as a GTX 700)
    {   // video memory: NVIDIA's and AMD's extensions say; else 2 GB
        GLint kb[4] = {0};
        if (gl_ext("GL_NVX_gpu_memory_info")) gl_GetIntegerv(0x9047 /* GPU_MEMORY_INFO_DEDICATED_VIDMEM_NVX */, kb);
        else if (gl_ext("GL_ATI_meminfo")) gl_GetIntegerv(0x87FC /* TEXTURE_FREE_MEMORY_ATI */, kb);
        caps.vram = kb[0] > 0 ? (uint64_t)kb[0] << 10 : 2ull << 30;
    }
    if (!caps.int64) { snprintf(why, n, "the OpenGL driver lacks GL_ARB_gpu_shader_int64 (64-bit integers in shaders)"); return false; }
    return true;
}

bool vkgl_create_surface(SDL_Window *window, VkSurfaceKHR *out) {
    vkgl_window = window;
    bool debug = getenv("LARECOMP_GL_DEBUG") != NULL;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, debug ? SDL_GL_CONTEXT_DEBUG_FLAG : 0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 0);
    SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 0);
    SDL_GLContext first = SDL_GL_CreateContext(window);
    if (!first) { LOG("[gl] no OpenGL 4.5 context: %s\n", SDL_GetError()); return false; }
    char why[256];
    if (!check_context(why, sizeof why)) { LOG("[gl] %s\n", why); return false; }
    ctxs[nctx].gl = first, ctxs[nctx].win = window, ctxs[nctx].id = nctx, ctxs[nctx].busy = 1, ctxs[nctx].sticky = true;
    t_ctx = &ctxs[nctx++];
    SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 1);
    for (int tries = 0; nctx < VKGL_MAX_CTX && tries < VKGL_MAX_CTX * 2; tries++) {
        SDL_Window *win = window;
        if (!win) { LOG("[gl] no window for context %d: %s\n", nctx, SDL_GetError()); break; }
        SDL_GLContext c = SDL_GL_CreateContext(window);  // (made current: the first made current again below)
        if (!c) { LOG("[gl] context %d not made: %s\n", nctx, SDL_GetError()); break; }
        if (!gl_make_current(win, c) || !gl_make_current(window, first)) {
            LOG("[gl] context %d made but not usable (%s): left out\n", nctx, SDL_GetError());
            gl_make_current(window, first);
            continue;
        }
        ctxs[nctx].gl = c, ctxs[nctx].win = win, ctxs[nctx].id = nctx;
        nctx++;
    }
    gl_make_current(window, first);
    if (nctx <= CTX_POOL_FROM) { LOG("[gl] only %d contexts: %s\n", nctx, SDL_GetError()); return false; }
    for (int i = 0; i < nctx && debug; i++) {
        gl_make_current(ctxs[i].win, ctxs[i].gl);
        gl_Enable(GL_DEBUG_OUTPUT);
        gl_Enable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        gl_DebugMessageCallback(gl_debug, NULL);
    }
    gl_make_current(window, first);
    LOG("[gl] %s, %d contexts, %llu MB of video memory%s%s\n", desc, nctx, (unsigned long long)(caps.vram >> 20),
        caps.subgroup ? "" : ", no subgroup operations", caps.layer_vs ? "" : ", no gl_Layer in vertex shaders");
    *out = (VkSurfaceKHR)(uintptr_t)1;
    return true;
}

bool vkgl_probe(char *why, size_t n) {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 0);
    SDL_Window *w = SDL_CreateWindow("probe", 64, 64, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (!w) { snprintf(why, n, "no OpenGL window: %s", SDL_GetError()); return false; }
    SDL_GLContext c = SDL_GL_CreateContext(w);
    bool ok = c && check_context(why, n);
    if (!c) snprintf(why, n, "no OpenGL 4.5 context: %s", SDL_GetError());
    if (c) SDL_GL_DestroyContext(c);
    SDL_DestroyWindow(w);
    return ok;
}

// ================================================================== formats
#define F(vk, i, f, t, bpb, kind, vs, vn, vi, vt, r) {VK_FORMAT_##vk, i, f, t, bpb, 1, 1, kind, vs, vn, vi, vt, r},
#define C(vk, i, bpb) {VK_FORMAT_##vk, i, 0, 0, bpb, 4, 4, 0, 0, 0, 0, 0, false},
static const VkglFmt fmts[] = {
    F(R8_UNORM, GL_R8, GL_RED, GL_UNSIGNED_BYTE, 1, 0, 1, 1, 0, GL_UNSIGNED_BYTE, true)
    F(R8_SNORM, GL_R8_SNORM, GL_RED, GL_BYTE, 1, 0, 1, 1, 0, GL_BYTE, true)
    F(R8_UINT, GL_R8UI, GL_RED_INTEGER, GL_UNSIGNED_BYTE, 1, 2, 1, 0, 1, GL_UNSIGNED_BYTE, true)
    F(R8_SINT, GL_R8I, GL_RED_INTEGER, GL_BYTE, 1, 1, 1, 0, 1, GL_BYTE, true)
    F(R8G8_UNORM, GL_RG8, GL_RG, GL_UNSIGNED_BYTE, 2, 0, 2, 1, 0, GL_UNSIGNED_BYTE, true)
    F(R8G8_SNORM, GL_RG8_SNORM, GL_RG, GL_BYTE, 2, 0, 2, 1, 0, GL_BYTE, true)
    F(R8G8_UINT, GL_RG8UI, GL_RG_INTEGER, GL_UNSIGNED_BYTE, 2, 2, 2, 0, 1, GL_UNSIGNED_BYTE, true)
    F(R8G8_SINT, GL_RG8I, GL_RG_INTEGER, GL_BYTE, 2, 1, 2, 0, 1, GL_BYTE, true)
    F(R8G8B8_UNORM, GL_RGB8, GL_RGB, GL_UNSIGNED_BYTE, 3, 0, 3, 1, 0, GL_UNSIGNED_BYTE, false)
    F(R8G8B8_SNORM, GL_RGB8_SNORM, GL_RGB, GL_BYTE, 3, 0, 3, 1, 0, GL_BYTE, false)
    F(R8G8B8_UINT, GL_RGB8UI, GL_RGB_INTEGER, GL_UNSIGNED_BYTE, 3, 2, 3, 0, 1, GL_UNSIGNED_BYTE, false)
    F(R8G8B8_SINT, GL_RGB8I, GL_RGB_INTEGER, GL_BYTE, 3, 1, 3, 0, 1, GL_BYTE, false)
    F(R8G8B8A8_UNORM, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, 4, 0, 4, 1, 0, GL_UNSIGNED_BYTE, true)
    F(R8G8B8A8_SNORM, GL_RGBA8_SNORM, GL_RGBA, GL_BYTE, 4, 0, 4, 1, 0, GL_BYTE, true)
    F(R8G8B8A8_UINT, GL_RGBA8UI, GL_RGBA_INTEGER, GL_UNSIGNED_BYTE, 4, 2, 4, 0, 1, GL_UNSIGNED_BYTE, true)
    F(R8G8B8A8_SINT, GL_RGBA8I, GL_RGBA_INTEGER, GL_BYTE, 4, 1, 4, 0, 1, GL_BYTE, true)
    F(R8G8B8A8_SRGB, GL_SRGB8_ALPHA8, GL_RGBA, GL_UNSIGNED_BYTE, 4, 0, 0, 0, 0, 0, true)
    F(B8G8R8A8_UNORM, GL_RGBA8, GL_BGRA, GL_UNSIGNED_BYTE, 4, 0, 0, 0, 0, 0, true)
    F(B8G8R8A8_SRGB, GL_SRGB8_ALPHA8, GL_BGRA, GL_UNSIGNED_BYTE, 4, 0, 0, 0, 0, 0, true)
    F(R16_UNORM, GL_R16, GL_RED, GL_UNSIGNED_SHORT, 2, 0, 1, 1, 0, GL_UNSIGNED_SHORT, true)
    F(R16_SNORM, GL_R16_SNORM, GL_RED, GL_SHORT, 2, 0, 1, 1, 0, GL_SHORT, true)
    F(R16_UINT, GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_SHORT, 2, 2, 1, 0, 1, GL_UNSIGNED_SHORT, true)
    F(R16_SINT, GL_R16I, GL_RED_INTEGER, GL_SHORT, 2, 1, 1, 0, 1, GL_SHORT, true)
    F(R16_SFLOAT, GL_R16F, GL_RED, GL_HALF_FLOAT, 2, 0, 1, 0, 0, GL_HALF_FLOAT, true)
    F(R16G16_UNORM, GL_RG16, GL_RG, GL_UNSIGNED_SHORT, 4, 0, 2, 1, 0, GL_UNSIGNED_SHORT, true)
    F(R16G16_SNORM, GL_RG16_SNORM, GL_RG, GL_SHORT, 4, 0, 2, 1, 0, GL_SHORT, true)
    F(R16G16_UINT, GL_RG16UI, GL_RG_INTEGER, GL_UNSIGNED_SHORT, 4, 2, 2, 0, 1, GL_UNSIGNED_SHORT, true)
    F(R16G16_SINT, GL_RG16I, GL_RG_INTEGER, GL_SHORT, 4, 1, 2, 0, 1, GL_SHORT, true)
    F(R16G16_SFLOAT, GL_RG16F, GL_RG, GL_HALF_FLOAT, 4, 0, 2, 0, 0, GL_HALF_FLOAT, true)
    F(R16G16B16_UNORM, GL_RGB16, GL_RGB, GL_UNSIGNED_SHORT, 6, 0, 3, 1, 0, GL_UNSIGNED_SHORT, false)
    F(R16G16B16_SNORM, GL_RGB16_SNORM, GL_RGB, GL_SHORT, 6, 0, 3, 1, 0, GL_SHORT, false)
    F(R16G16B16_UINT, GL_RGB16UI, GL_RGB_INTEGER, GL_UNSIGNED_SHORT, 6, 2, 3, 0, 1, GL_UNSIGNED_SHORT, false)
    F(R16G16B16_SINT, GL_RGB16I, GL_RGB_INTEGER, GL_SHORT, 6, 1, 3, 0, 1, GL_SHORT, false)
    F(R16G16B16_SFLOAT, GL_RGB16F, GL_RGB, GL_HALF_FLOAT, 6, 0, 3, 0, 0, GL_HALF_FLOAT, false)
    F(R16G16B16A16_UNORM, GL_RGBA16, GL_RGBA, GL_UNSIGNED_SHORT, 8, 0, 4, 1, 0, GL_UNSIGNED_SHORT, true)
    F(R16G16B16A16_SNORM, GL_RGBA16_SNORM, GL_RGBA, GL_SHORT, 8, 0, 4, 1, 0, GL_SHORT, true)
    F(R16G16B16A16_UINT, GL_RGBA16UI, GL_RGBA_INTEGER, GL_UNSIGNED_SHORT, 8, 2, 4, 0, 1, GL_UNSIGNED_SHORT, true)
    F(R16G16B16A16_SINT, GL_RGBA16I, GL_RGBA_INTEGER, GL_SHORT, 8, 1, 4, 0, 1, GL_SHORT, true)
    F(R16G16B16A16_SFLOAT, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT, 8, 0, 4, 0, 0, GL_HALF_FLOAT, true)
    F(R32_UINT, GL_R32UI, GL_RED_INTEGER, GL_UNSIGNED_INT, 4, 2, 1, 0, 1, GL_UNSIGNED_INT, true)
    F(R32_SINT, GL_R32I, GL_RED_INTEGER, GL_INT, 4, 1, 1, 0, 1, GL_INT, true)
    F(R32_SFLOAT, GL_R32F, GL_RED, GL_FLOAT, 4, 0, 1, 0, 0, GL_FLOAT, true)
    F(R32G32_UINT, GL_RG32UI, GL_RG_INTEGER, GL_UNSIGNED_INT, 8, 2, 2, 0, 1, GL_UNSIGNED_INT, true)
    F(R32G32_SINT, GL_RG32I, GL_RG_INTEGER, GL_INT, 8, 1, 2, 0, 1, GL_INT, true)
    F(R32G32_SFLOAT, GL_RG32F, GL_RG, GL_FLOAT, 8, 0, 2, 0, 0, GL_FLOAT, true)
    F(R32G32B32_UINT, GL_RGB32UI, GL_RGB_INTEGER, GL_UNSIGNED_INT, 12, 2, 3, 0, 1, GL_UNSIGNED_INT, false)
    F(R32G32B32_SINT, GL_RGB32I, GL_RGB_INTEGER, GL_INT, 12, 1, 3, 0, 1, GL_INT, false)
    F(R32G32B32_SFLOAT, GL_RGB32F, GL_RGB, GL_FLOAT, 12, 0, 3, 0, 0, GL_FLOAT, false)
    F(R32G32B32A32_UINT, GL_RGBA32UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT, 16, 2, 4, 0, 1, GL_UNSIGNED_INT, true)
    F(R32G32B32A32_SINT, GL_RGBA32I, GL_RGBA_INTEGER, GL_INT, 16, 1, 4, 0, 1, GL_INT, true)
    F(R32G32B32A32_SFLOAT, GL_RGBA32F, GL_RGBA, GL_FLOAT, 16, 0, 4, 0, 0, GL_FLOAT, true)
    F(R5G6B5_UNORM_PACK16, GL_RGB565, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, 2, 0, 0, 0, 0, 0, true)
    F(A1R5G5B5_UNORM_PACK16, GL_RGB5_A1, GL_BGRA, GL_UNSIGNED_SHORT_1_5_5_5_REV, 2, 0, 0, 0, 0, 0, true)
    F(R5G5B5A1_UNORM_PACK16, GL_RGB5_A1, GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, 2, 0, 0, 0, 0, 0, true)
    F(R4G4B4A4_UNORM_PACK16, GL_RGBA4, GL_RGBA, GL_UNSIGNED_SHORT_4_4_4_4, 2, 0, 0, 0, 0, 0, true)
    F(A2B10G10R10_UNORM_PACK32, GL_RGB10_A2, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, 4, 0, 4, 1, 0, GL_UNSIGNED_INT_2_10_10_10_REV, true)
    F(A2B10G10R10_UINT_PACK32, GL_RGB10_A2UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT_2_10_10_10_REV, 4, 2, 0, 0, 0, 0, true)
    F(A2B10G10R10_SNORM_PACK32, 0, 0, 0, 4, 0, 4, 1, 0, GL_INT_2_10_10_10_REV, false)
    F(A2R10G10B10_UNORM_PACK32, GL_RGB10_A2, GL_BGRA, GL_UNSIGNED_INT_2_10_10_10_REV, 4, 0, 0, 0, 0, 0, true)
    F(B10G11R11_UFLOAT_PACK32, GL_R11F_G11F_B10F, GL_RGB, GL_UNSIGNED_INT_10F_11F_11F_REV, 4, 0, 3, 0, 0, GL_UNSIGNED_INT_10F_11F_11F_REV, true)
    F(E5B9G9R9_UFLOAT_PACK32, GL_RGB9_E5, GL_RGB, GL_UNSIGNED_INT_5_9_9_9_REV, 4, 0, 0, 0, 0, 0, false)
    F(D16_UNORM, GL_DEPTH_COMPONENT16, GL_DEPTH_COMPONENT, GL_UNSIGNED_SHORT, 2, 3, 0, 0, 0, 0, true)
    F(D32_SFLOAT, GL_DEPTH_COMPONENT32F, GL_DEPTH_COMPONENT, GL_FLOAT, 4, 3, 0, 0, 0, 0, true)
    F(D24_UNORM_S8_UINT, GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, 4, 5, 0, 0, 0, 0, true)
    F(D32_SFLOAT_S8_UINT, GL_DEPTH32F_STENCIL8, GL_DEPTH_STENCIL, GL_FLOAT_32_UNSIGNED_INT_24_8_REV, 8, 5, 0, 0, 0, 0, true)
    F(S8_UINT, GL_STENCIL_INDEX8, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, 1, 4, 0, 0, 0, 0, true)
    C(BC1_RGB_UNORM_BLOCK, GL_COMPRESSED_RGB_S3TC_DXT1_EXT, 8)
    C(BC1_RGB_SRGB_BLOCK, GL_COMPRESSED_SRGB_S3TC_DXT1_EXT, 8)
    C(BC1_RGBA_UNORM_BLOCK, GL_COMPRESSED_RGBA_S3TC_DXT1_EXT, 8)
    C(BC1_RGBA_SRGB_BLOCK, GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT1_EXT, 8)
    C(BC2_UNORM_BLOCK, GL_COMPRESSED_RGBA_S3TC_DXT3_EXT, 16)
    C(BC2_SRGB_BLOCK, GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT3_EXT, 16)
    C(BC3_UNORM_BLOCK, GL_COMPRESSED_RGBA_S3TC_DXT5_EXT, 16)
    C(BC3_SRGB_BLOCK, GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT5_EXT, 16)
    C(BC4_UNORM_BLOCK, GL_COMPRESSED_RED_RGTC1, 8)
    C(BC4_SNORM_BLOCK, GL_COMPRESSED_SIGNED_RED_RGTC1, 8)
    C(BC5_UNORM_BLOCK, GL_COMPRESSED_RG_RGTC2, 16)
    C(BC5_SNORM_BLOCK, GL_COMPRESSED_SIGNED_RG_RGTC2, 16)
    C(BC6H_UFLOAT_BLOCK, GL_COMPRESSED_RGB_BPTC_UNSIGNED_FLOAT, 16)
    C(BC6H_SFLOAT_BLOCK, GL_COMPRESSED_RGB_BPTC_SIGNED_FLOAT, 16)
    C(BC7_UNORM_BLOCK, GL_COMPRESSED_RGBA_BPTC_UNORM, 16)
    C(BC7_SRGB_BLOCK, GL_COMPRESSED_SRGB_ALPHA_BPTC_UNORM, 16)
};
#undef F
#undef C

const VkglFmt *vkgl_fmt(VkFormat f) {
    for (size_t i = 0; i < sizeof fmts / sizeof *fmts; i++)
        if (fmts[i].vk == f) return &fmts[i];
    return NULL;
}

// ================================================================== instance, physical device, device
// Dispatchable handles are plain pointers here (no loader in between): one of each.
static int the_instance, the_phys, the_device, the_queue;

static VkResult VKAPI_CALL gl_CreateInstance(const VkInstanceCreateInfo *ci, const VkAllocationCallbacks *a, VkInstance *out) {
    (void)ci, (void)a;
    *out = (VkInstance)&the_instance;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyInstance(VkInstance i, const VkAllocationCallbacks *a) { (void)i, (void)a; }
static VkResult VKAPI_CALL gl_EnumerateInstanceVersion(uint32_t *v) { *v = VK_API_VERSION_1_3; return VK_SUCCESS; }
static VkResult VKAPI_CALL gl_EnumerateInstanceExtensionProperties(const char *layer, uint32_t *n, VkExtensionProperties *p) {
    (void)layer, (void)p;
    *n = 0;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_EnumeratePhysicalDevices(VkInstance i, uint32_t *n, VkPhysicalDevice *out) {
    (void)i;
    if (out && *n) out[0] = (VkPhysicalDevice)&the_phys;
    *n = 1;
    return VK_SUCCESS;
}

static void fill_props(VkPhysicalDeviceProperties *p) {
    memset(p, 0, sizeof *p);
    p->apiVersion = VK_API_VERSION_1_3;
    p->vendorID = caps.vendor;
    p->deviceType = caps.vendor == 0x8086 ? VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU : VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;
    snprintf(p->deviceName, sizeof p->deviceName, "%s", desc);
    VkPhysicalDeviceLimits *l = &p->limits;
    l->maxImageDimension1D = l->maxImageDimension2D = l->maxImageDimensionCube = (uint32_t)caps.max_tex;
    l->maxImageDimension3D = (uint32_t)caps.max_tex3d;
    l->maxImageArrayLayers = (uint32_t)caps.max_layers;
    l->maxUniformBufferRange = (uint32_t)caps.max_ubo;
    l->maxStorageBufferRange = caps.max_ssbo > 0x7FFFFFFF ? 0x7FFFFFFF : (uint32_t)caps.max_ssbo;
    l->maxPushConstantsSize = VKGL_PUSH_SIZE;
    l->maxMemoryAllocationCount = 65536;
    l->maxSamplerAllocationCount = 65536;
    l->bufferImageGranularity = 1;
    l->maxBoundDescriptorSets = VKGL_MAX_SETS;
    l->maxPerStageDescriptorSamplers = l->maxPerStageDescriptorSampledImages = 64;
    l->maxPerStageDescriptorUniformBuffers = 14;
    l->maxPerStageDescriptorStorageBuffers = 16;
    l->maxPerStageDescriptorStorageImages = 8;
    l->maxVertexInputAttributes = (uint32_t)caps.max_attribs;
    l->maxVertexInputBindings = 16;
    l->maxColorAttachments = 8;
    l->maxFramebufferWidth = l->maxFramebufferHeight = (uint32_t)caps.max_tex;
    l->maxFramebufferLayers = (uint32_t)caps.max_layers;
    l->maxViewports = 1;
    l->maxViewportDimensions[0] = l->maxViewportDimensions[1] = (uint32_t)caps.max_tex;
    l->maxComputeWorkGroupCount[0] = l->maxComputeWorkGroupCount[1] = l->maxComputeWorkGroupCount[2] = 65535;
    l->maxComputeWorkGroupSize[0] = l->maxComputeWorkGroupSize[1] = 1024, l->maxComputeWorkGroupSize[2] = 64;
    l->maxComputeWorkGroupInvocations = 1024;
    l->maxComputeSharedMemorySize = 32768;
    l->maxSamplerAnisotropy = caps.aniso ? (float)caps.max_aniso : 1.0f;
    l->maxSamplerLodBias = 15;
    l->minUniformBufferOffsetAlignment = (VkDeviceSize)caps.ubo_align;
    l->minStorageBufferOffsetAlignment = (VkDeviceSize)caps.ssbo_align;
    l->minMemoryMapAlignment = 64;
    l->nonCoherentAtomSize = 64;
    l->optimalBufferCopyOffsetAlignment = 4;
    l->optimalBufferCopyRowPitchAlignment = 1;
    l->timestampComputeAndGraphics = VK_TRUE;
    l->timestampPeriod = 1.0f;
    VkSampleCountFlags s = (VkSampleCountFlags)((caps.max_samples << 1) - 1);
    l->framebufferColorSampleCounts = l->framebufferDepthSampleCounts = l->framebufferStencilSampleCounts = s;
    l->sampledImageColorSampleCounts = l->sampledImageDepthSampleCounts = s;
    l->maxClipDistances = 8;
    l->pointSizeRange[0] = 1, l->pointSizeRange[1] = 64;
    l->lineWidthRange[0] = l->lineWidthRange[1] = 1;
    l->maxDrawIndexedIndexValue = UINT32_MAX;
}

static void VKAPI_CALL gl_GetPhysicalDeviceProperties(VkPhysicalDevice pd, VkPhysicalDeviceProperties *p) { (void)pd; fill_props(p); }
static void VKAPI_CALL gl_GetPhysicalDeviceProperties2(VkPhysicalDevice pd, VkPhysicalDeviceProperties2 *p) {
    (void)pd;
    fill_props(&p->properties);
    for (VkBaseOutStructure *s = p->pNext; s; s = s->pNext) {
        if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_3_PROPERTIES) {
            VkPhysicalDeviceMaintenance3Properties *m = (void *)s;
            // (the largest buffer a shader may bind: the renderer's heap window stays under it - exec.c gmem_windowed)
            m->maxMemoryAllocationSize = (uint64_t)p->properties.limits.maxStorageBufferRange & ~((64ull << 20) - 1);
            m->maxPerSetDescriptors = 1024;
        } else if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_PROPERTIES) {
            ((VkPhysicalDeviceMaintenance4Properties *)s)->maxBufferSize = (uint64_t)p->properties.limits.maxStorageBufferRange & ~((64ull << 20) - 1);
        } else if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES) {
            VkPhysicalDeviceDriverProperties *d = (void *)s;
            d->driverID = 0;
            snprintf(d->driverName, sizeof d->driverName, "OpenGL");
            snprintf(d->driverInfo, sizeof d->driverInfo, "%s", (const char *)gl_GetString(GL_VERSION));
        }
    }
}

static void fill_features(VkPhysicalDeviceFeatures *f) {
    memset(f, 0, sizeof *f);
    f->independentBlend = f->dualSrcBlend = f->fillModeNonSolid = f->textureCompressionBC = VK_TRUE;
    f->samplerAnisotropy = caps.aniso;
    f->shaderInt64 = caps.int64;
    f->depthBiasClamp = f->depthClamp = f->largePoints = f->imageCubeArray = f->sampleRateShading = VK_TRUE;
    f->fragmentStoresAndAtomics = f->vertexPipelineStoresAndAtomics = VK_TRUE;
    f->occlusionQueryPrecise = f->geometryShader = f->shaderClipDistance = VK_TRUE;
    f->shaderStorageImageWriteWithoutFormat = VK_FALSE;
    f->robustBufferAccess = VK_FALSE;
}

static void VKAPI_CALL gl_GetPhysicalDeviceFeatures(VkPhysicalDevice pd, VkPhysicalDeviceFeatures *f) { (void)pd; fill_features(f); }
static void VKAPI_CALL gl_GetPhysicalDeviceFeatures2(VkPhysicalDevice pd, VkPhysicalDeviceFeatures2 *f) {
    (void)pd;
    fill_features(&f->features);
    for (VkBaseOutStructure *s = f->pNext; s; s = s->pNext) {
        if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES) {
            ((VkPhysicalDeviceVulkan11Features *)s)->storageBuffer16BitAccess = VK_FALSE;
        } else if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES) {
            VkPhysicalDeviceVulkan12Features *v = (void *)s;
            v->timelineSemaphore = VK_TRUE;
            v->samplerMirrorClampToEdge = VK_TRUE;
            v->shaderOutputLayer = v->shaderOutputViewportIndex = caps.layer_vs;
            // (sampler arrays indexed per pixel: NVIDIA's GL takes them as they are; others may need it uniform)
            v->shaderSampledImageArrayNonUniformIndexing = caps.vendor == 0x10DE;
        } else if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES) {
            VkPhysicalDeviceVulkan13Features *v = (void *)s;
            v->dynamicRendering = v->synchronization2 = v->maintenance4 = VK_TRUE;
            v->shaderDemoteToHelperInvocation = v->shaderTerminateInvocation = VK_TRUE;
        } else if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT) {
            VkPhysicalDeviceCustomBorderColorFeaturesEXT *c = (void *)s;
            c->customBorderColors = c->customBorderColorWithoutFormat = VK_TRUE;
        } else if (s->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_FEATURES_EXT) {
            ((VkPhysicalDeviceVertexAttributeDivisorFeaturesEXT *)s)->vertexAttributeInstanceRateDivisor = VK_TRUE;
        }
    }
}

static void VKAPI_CALL gl_GetPhysicalDeviceFormatProperties(VkPhysicalDevice pd, VkFormat format, VkFormatProperties *p) {
    (void)pd;
    memset(p, 0, sizeof *p);
    const VkglFmt *f = vkgl_fmt(format);
    if (!f) return;
    if (f->vsize) p->bufferFeatures |= VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT;
    if (!f->internal) return;
    VkFormatFeatureFlags t = VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | VK_FORMAT_FEATURE_TRANSFER_SRC_BIT |
                             VK_FORMAT_FEATURE_TRANSFER_DST_BIT | VK_FORMAT_FEATURE_BLIT_SRC_BIT;
    if (f->kind == 0) t |= VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
    if (f->renderable) {
        t |= f->kind >= 3 ? VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT
                          : VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT | VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT;
        if (f->kind < 3 && f->bw == 1 && f->format != GL_BGRA) t |= VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT;
    }
    p->optimalTilingFeatures = t;
}

static uint64_t heap_sizes[2];
static void VKAPI_CALL gl_GetPhysicalDeviceMemoryProperties(VkPhysicalDevice pd, VkPhysicalDeviceMemoryProperties *p) {
    (void)pd;
    memset(p, 0, sizeof *p);
    heap_sizes[0] = caps.vram, heap_sizes[1] = 8ull << 30;
    p->memoryHeapCount = 2;
    p->memoryHeaps[0] = (VkMemoryHeap){heap_sizes[0], VK_MEMORY_HEAP_DEVICE_LOCAL_BIT};
    p->memoryHeaps[1] = (VkMemoryHeap){heap_sizes[1], 0};
    p->memoryTypeCount = 4;
    p->memoryTypes[0] = (VkMemoryType){VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0};
    p->memoryTypes[1] = (VkMemoryType){VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                       VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0};
    p->memoryTypes[2] = (VkMemoryType){VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT |
                                       VK_MEMORY_PROPERTY_HOST_CACHED_BIT, 1};
    p->memoryTypes[3] = (VkMemoryType){VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0};  // (images: holds nothing)
}
static void VKAPI_CALL gl_GetPhysicalDeviceMemoryProperties2(VkPhysicalDevice pd, VkPhysicalDeviceMemoryProperties2 *p) {
    gl_GetPhysicalDeviceMemoryProperties(pd, &p->memoryProperties);
}

static void VKAPI_CALL gl_GetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice pd, uint32_t *n, VkQueueFamilyProperties *p) {
    (void)pd;
    if (p && *n) p[0] = (VkQueueFamilyProperties){VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 1, 64, {1, 1, 1}};
    *n = 1;
}

static VkResult VKAPI_CALL gl_EnumerateDeviceExtensionProperties(VkPhysicalDevice pd, const char *layer, uint32_t *n,
                                                                 VkExtensionProperties *p) {
    (void)pd, (void)layer;
    static const char *const ext[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_EXT_CUSTOM_BORDER_COLOR_EXTENSION_NAME,
                                      VK_EXT_VERTEX_ATTRIBUTE_DIVISOR_EXTENSION_NAME};
    uint32_t total = sizeof ext / sizeof *ext;
    if (!p) { *n = total; return VK_SUCCESS; }
    uint32_t k = *n < total ? *n : total;
    for (uint32_t i = 0; i < k; i++) { memset(&p[i], 0, sizeof p[i]); snprintf(p[i].extensionName, sizeof p[i].extensionName, "%s", ext[i]); p[i].specVersion = 1; }
    *n = k;
    return k < total ? VK_INCOMPLETE : VK_SUCCESS;
}

static VkResult VKAPI_CALL gl_CreateDevice(VkPhysicalDevice pd, const VkDeviceCreateInfo *ci, const VkAllocationCallbacks *a, VkDevice *out) {
    (void)pd, (void)ci, (void)a;
    *out = (VkDevice)&the_device;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyDevice(VkDevice d, const VkAllocationCallbacks *a) { (void)d, (void)a; }
static void VKAPI_CALL gl_GetDeviceQueue(VkDevice d, uint32_t fam, uint32_t idx, VkQueue *q) { (void)d, (void)fam, (void)idx; *q = (VkQueue)&the_queue; }

// ================================================================== memory and buffers
static VkResult VKAPI_CALL gl_AllocateMemory(VkDevice d, const VkMemoryAllocateInfo *ai, const VkAllocationCallbacks *a, VkDeviceMemory *out) {
    (void)d, (void)a;
    VkglMemory *m = calloc(1, sizeof *m);
    m->size = ai->allocationSize;
    m->type = ai->memoryTypeIndex;
    if (m->type < 3) {
        static const GLbitfield flags[3] = {
            GL_DYNAMIC_STORAGE_BIT,
            GL_DYNAMIC_STORAGE_BIT | GL_MAP_READ_BIT | GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT,
            GL_DYNAMIC_STORAGE_BIT | GL_MAP_READ_BIT | GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_CLIENT_STORAGE_BIT};
        vkgl_enter();
        gl_GetError();
        gl_CreateBuffers(1, &m->buf);
        gl_NamedBufferStorage(m->buf, (GLsizeiptr)m->size, NULL, flags[m->type]);
        if (m->type && gl_GetError() == GL_NO_ERROR)
            m->map = gl_MapNamedBufferRange(m->buf, 0, (GLsizeiptr)m->size, GL_MAP_READ_BIT | GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
        bool ok = gl_GetError() == GL_NO_ERROR && (!m->type || m->map);
        if (!ok) gl_DeleteBuffers(1, &m->buf);
        vkgl_leave();
        if (!ok) {
            uint32_t type = m->type;
            LOG("[gl] no %llu MB of memory (type %u)\n", (unsigned long long)(m->size >> 20), type);
            free(m);
            return type ? VK_ERROR_OUT_OF_HOST_MEMORY : VK_ERROR_OUT_OF_DEVICE_MEMORY;
        }
    }
    *out = (VkDeviceMemory)m;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_FreeMemory(VkDevice d, VkDeviceMemory mem, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    VkglMemory *m = (VkglMemory *)mem;
    if (!m) return;
    if (m->buf) {
        vkgl_enter();
        if (m->map) gl_UnmapNamedBuffer(m->buf);
        gl_DeleteBuffers(1, &m->buf);
        vkgl_leave();
    }
    free(m);
}
static VkResult VKAPI_CALL gl_MapMemory(VkDevice d, VkDeviceMemory mem, VkDeviceSize off, VkDeviceSize size, VkMemoryMapFlags f, void **out) {
    (void)d, (void)size, (void)f;
    VkglMemory *m = (VkglMemory *)mem;
    if (!m->map) return VK_ERROR_MEMORY_MAP_FAILED;
    *out = m->map + off;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_UnmapMemory(VkDevice d, VkDeviceMemory mem) { (void)d, (void)mem; }
static VkResult VKAPI_CALL gl_FlushMappedMemoryRanges(VkDevice d, uint32_t n, const VkMappedMemoryRange *r) { (void)d, (void)n, (void)r; return VK_SUCCESS; }

static VkResult VKAPI_CALL gl_CreateBuffer(VkDevice d, const VkBufferCreateInfo *ci, const VkAllocationCallbacks *a, VkBuffer *out) {
    (void)d, (void)a;
    VkglBuffer *b = calloc(1, sizeof *b);
    b->size = ci->size;
    *out = (VkBuffer)b;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyBuffer(VkDevice d, VkBuffer buf, const VkAllocationCallbacks *a) { (void)d, (void)a; free((void *)buf); }
static void VKAPI_CALL gl_GetBufferMemoryRequirements(VkDevice d, VkBuffer buf, VkMemoryRequirements *r) {
    (void)d;
    VkglBuffer *b = (VkglBuffer *)buf;
    r->size = (b->size + 255) & ~255ull;
    r->alignment = 256;
    r->memoryTypeBits = 0x7;
}
static void VKAPI_CALL gl_GetBufferMemoryRequirements2(VkDevice d, const VkBufferMemoryRequirementsInfo2 *i, VkMemoryRequirements2 *r) {
    gl_GetBufferMemoryRequirements(d, i->buffer, &r->memoryRequirements);
}
static VkResult VKAPI_CALL gl_BindBufferMemory(VkDevice d, VkBuffer buf, VkDeviceMemory mem, VkDeviceSize off) {
    (void)d;
    VkglBuffer *b = (VkglBuffer *)buf;
    b->mem = (VkglMemory *)mem;
    b->off = off;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_BindBufferMemory2(VkDevice d, uint32_t n, const VkBindBufferMemoryInfo *i) {
    for (uint32_t k = 0; k < n; k++) gl_BindBufferMemory(d, i[k].buffer, i[k].memory, i[k].memoryOffset);
    return VK_SUCCESS;
}

// ================================================================== images, views, samplers
static _Atomic uint64_t next_id = 1;

static uint64_t image_bytes(const VkglImage *im) {
    uint64_t total = 0;
    for (uint32_t l = 0; l < im->levels; l++) {
        uint32_t w = im->w >> l ? im->w >> l : 1, h = im->h >> l ? im->h >> l : 1, dd = im->d >> l ? im->d >> l : 1;
        uint32_t bw = im->fmt ? im->fmt->bw : 1, bh = im->fmt ? im->fmt->bh : 1;
        total += (uint64_t)((w + bw - 1) / bw) * ((h + bh - 1) / bh) * dd * (im->fmt ? im->fmt->bpb : 4);
    }
    return total * im->layers * (im->samples ? im->samples : 1);
}

static VkResult VKAPI_CALL gl_CreateImage(VkDevice d, const VkImageCreateInfo *ci, const VkAllocationCallbacks *a, VkImage *out) {
    (void)d, (void)a;
    const VkglFmt *f = vkgl_fmt(ci->format);
    if (!f || !f->internal) return VK_ERROR_FORMAT_NOT_SUPPORTED;
    VkglImage *im = calloc(1, sizeof *im);
    im->type = ci->imageType, im->format = ci->format, im->fmt = f, im->flags = ci->flags;
    im->w = ci->extent.width, im->h = ci->extent.height, im->d = ci->extent.depth;
    im->levels = ci->mipLevels, im->layers = ci->arrayLayers, im->samples = ci->samples;
    im->id = atomic_fetch_add(&next_id, 1);
    if (ci->imageType == VK_IMAGE_TYPE_1D) im->target = im->layers > 1 ? GL_TEXTURE_1D_ARRAY : GL_TEXTURE_1D;
    else if (ci->imageType == VK_IMAGE_TYPE_3D) im->target = GL_TEXTURE_3D;
    else if (im->samples > 1) im->target = im->layers > 1 ? GL_TEXTURE_2D_MULTISAMPLE_ARRAY : GL_TEXTURE_2D_MULTISAMPLE;
    else im->target = im->layers > 1 || (ci->flags & VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT) ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D;
    vkgl_enter();
    gl_GetError();
    gl_CreateTextures(im->target, 1, &im->tex);
    switch (im->target) {
    case GL_TEXTURE_1D: gl_TextureStorage1D(im->tex, (GLsizei)im->levels, f->internal, (GLsizei)im->w); break;
    case GL_TEXTURE_1D_ARRAY: gl_TextureStorage2D(im->tex, (GLsizei)im->levels, f->internal, (GLsizei)im->w, (GLsizei)im->layers); break;
    case GL_TEXTURE_2D: gl_TextureStorage2D(im->tex, (GLsizei)im->levels, f->internal, (GLsizei)im->w, (GLsizei)im->h); break;
    case GL_TEXTURE_2D_ARRAY:
        gl_TextureStorage3D(im->tex, (GLsizei)im->levels, f->internal, (GLsizei)im->w, (GLsizei)im->h, (GLsizei)im->layers);
        break;
    case GL_TEXTURE_3D: gl_TextureStorage3D(im->tex, (GLsizei)im->levels, f->internal, (GLsizei)im->w, (GLsizei)im->h, (GLsizei)im->d); break;
    case GL_TEXTURE_2D_MULTISAMPLE:
        gl_TextureStorage2DMultisample(im->tex, (GLsizei)im->samples, f->internal, (GLsizei)im->w, (GLsizei)im->h, GL_TRUE);
        break;
    default:
        gl_TextureStorage3DMultisample(im->tex, (GLsizei)im->samples, f->internal, (GLsizei)im->w, (GLsizei)im->h, (GLsizei)im->layers, GL_TRUE);
    }
    GLenum err = gl_GetError();
    vkgl_leave();
    if (err) {
        static int n;
        if (n++ < 10) LOG("[gl] image %ux%ux%u (%u layers, %u levels, format %d): error %#x\n", im->w, im->h, im->d, im->layers,
                          im->levels, ci->format, err);
    }
    *out = (VkImage)im;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyImage(VkDevice d, VkImage img, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    VkglImage *im = (VkglImage *)img;
    if (!im) return;
    vkgl_enter();
    gl_DeleteTextures(1, &im->tex);
    vkgl_leave();
    free(im);
}
static void VKAPI_CALL gl_GetImageMemoryRequirements(VkDevice d, VkImage img, VkMemoryRequirements *r) {
    (void)d;
    r->size = (image_bytes((VkglImage *)img) + 255) & ~255ull;
    r->alignment = 256;
    r->memoryTypeBits = 0x8;
}
static void VKAPI_CALL gl_GetImageMemoryRequirements2(VkDevice d, const VkImageMemoryRequirementsInfo2 *i, VkMemoryRequirements2 *r) {
    gl_GetImageMemoryRequirements(d, i->image, &r->memoryRequirements);
}
// (Vulkan 1.3's, VMA asks: the same without an object)
static void VKAPI_CALL gl_GetDeviceBufferMemoryRequirements(VkDevice d, const VkDeviceBufferMemoryRequirements *i, VkMemoryRequirements2 *r) {
    (void)d;
    r->memoryRequirements = (VkMemoryRequirements){(i->pCreateInfo->size + 255) & ~255ull, 256, 0x7};
}
static void VKAPI_CALL gl_GetDeviceImageMemoryRequirements(VkDevice d, const VkDeviceImageMemoryRequirements *i, VkMemoryRequirements2 *r) {
    (void)d;
    const VkImageCreateInfo *ci = i->pCreateInfo;
    VkglImage im = {.fmt = vkgl_fmt(ci->format), .w = ci->extent.width, .h = ci->extent.height, .d = ci->extent.depth,
                    .levels = ci->mipLevels, .layers = ci->arrayLayers, .samples = ci->samples};
    r->memoryRequirements = (VkMemoryRequirements){(image_bytes(&im) + 255) & ~255ull, 256, 0x8};
}
static VkResult VKAPI_CALL gl_BindImageMemory(VkDevice d, VkImage i, VkDeviceMemory m, VkDeviceSize off) { (void)d, (void)i, (void)m, (void)off; return VK_SUCCESS; }
static VkResult VKAPI_CALL gl_BindImageMemory2(VkDevice d, uint32_t n, const VkBindImageMemoryInfo *i) { (void)d, (void)n, (void)i; return VK_SUCCESS; }

static GLenum swz(VkComponentSwizzle s, GLenum ident) {
    switch (s) {
    case VK_COMPONENT_SWIZZLE_ZERO: return GL_ZERO;
    case VK_COMPONENT_SWIZZLE_ONE: return GL_ONE;
    case VK_COMPONENT_SWIZZLE_R: return GL_RED;
    case VK_COMPONENT_SWIZZLE_G: return GL_GREEN;
    case VK_COMPONENT_SWIZZLE_B: return GL_BLUE;
    case VK_COMPONENT_SWIZZLE_A: return GL_ALPHA;
    default: return ident;
    }
}

static VkResult VKAPI_CALL gl_CreateImageView(VkDevice d, const VkImageViewCreateInfo *ci, const VkAllocationCallbacks *a, VkImageView *out) {
    (void)d, (void)a;
    VkglImage *im = (VkglImage *)ci->image;
    VkglView *v = calloc(1, sizeof *v);
    v->img = im;
    v->format = ci->format;
    v->fmt = vkgl_fmt(ci->format);
    if (!v->fmt || !v->fmt->internal) v->fmt = im->fmt, v->format = im->format;
    v->base_level = ci->subresourceRange.baseMipLevel;
    v->levels = ci->subresourceRange.levelCount == VK_REMAINING_MIP_LEVELS ? im->levels - v->base_level : ci->subresourceRange.levelCount;
    v->base_layer = ci->subresourceRange.baseArrayLayer;
    v->layers = ci->subresourceRange.layerCount == VK_REMAINING_ARRAY_LAYERS ? im->layers - v->base_layer : ci->subresourceRange.layerCount;
    v->aspect = ci->subresourceRange.aspectMask;
    v->id = atomic_fetch_add(&next_id, 1);
    bool ms = im->samples > 1;
    switch (ci->viewType) {
    case VK_IMAGE_VIEW_TYPE_1D: v->target = GL_TEXTURE_1D; break;
    case VK_IMAGE_VIEW_TYPE_1D_ARRAY: v->target = GL_TEXTURE_1D_ARRAY; break;
    case VK_IMAGE_VIEW_TYPE_2D: v->target = ms ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D; break;
    case VK_IMAGE_VIEW_TYPE_2D_ARRAY: v->target = ms ? GL_TEXTURE_2D_MULTISAMPLE_ARRAY : GL_TEXTURE_2D_ARRAY; break;
    case VK_IMAGE_VIEW_TYPE_3D: v->target = GL_TEXTURE_3D; break;
    case VK_IMAGE_VIEW_TYPE_CUBE: v->target = GL_TEXTURE_CUBE_MAP; break;
    default: v->target = GL_TEXTURE_CUBE_MAP_ARRAY;
    }
    if (im->target == GL_TEXTURE_3D) v->target = GL_TEXTURE_3D, v->base_layer = 0, v->layers = 1;
    vkgl_enter();
    gl_GetError();
    gl_GenTextures(1, &v->tex);
    gl_TextureView(v->tex, v->target, im->tex, v->fmt->internal, v->base_level, v->levels, v->base_layer, v->layers);
    GLenum err = gl_GetError();
    if (err) {  // (formats a GL texture view can't reinterpret: the image as it is)
        static int n;
        if (n++ < 10) LOG("[gl] view of format %d over an image of format %d (target %#x over %#x): error %#x\n", ci->format,
                          im->format, v->target, im->target, err);
        gl_DeleteTextures(1, &v->tex);
        gl_GenTextures(1, &v->tex);
        gl_TextureView(v->tex, v->target, im->tex, im->fmt->internal, v->base_level, v->levels, v->base_layer, v->layers);
        if (gl_GetError()) { gl_DeleteTextures(1, &v->tex); v->tex = 0; }
    }
    if (v->tex) {
        GLint sw[4] = {(GLint)swz(ci->components.r, GL_RED), (GLint)swz(ci->components.g, GL_GREEN),
                       (GLint)swz(ci->components.b, GL_BLUE), (GLint)swz(ci->components.a, GL_ALPHA)};
        if (sw[0] != GL_RED || sw[1] != GL_GREEN || sw[2] != GL_BLUE || sw[3] != GL_ALPHA)
            gl_TextureParameteriv(v->tex, GL_TEXTURE_SWIZZLE_RGBA, sw);
        if (v->fmt->kind == 5)
            gl_TextureParameteri(v->tex, GL_DEPTH_STENCIL_TEXTURE_MODE,
                                 v->aspect == VK_IMAGE_ASPECT_STENCIL_BIT ? GL_STENCIL_INDEX : GL_DEPTH_COMPONENT);
    }
    vkgl_leave();
    *out = (VkImageView)v;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyImageView(VkDevice d, VkImageView view, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    VkglView *v = (VkglView *)view;
    if (!v) return;
    vkgl_view_dead(v->id);
    if (v->tex) {
        vkgl_enter();
        gl_DeleteTextures(1, &v->tex);
        vkgl_leave();
    }
    free(v);
}

static GLenum wrap(VkSamplerAddressMode m) {
    switch (m) {
    case VK_SAMPLER_ADDRESS_MODE_REPEAT: return GL_REPEAT;
    case VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT: return GL_MIRRORED_REPEAT;
    case VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER: return GL_CLAMP_TO_BORDER;
    case VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE: return GL_MIRROR_CLAMP_TO_EDGE;
    default: return GL_CLAMP_TO_EDGE;
    }
}
static const GLenum compare_ops[8] = {GL_NEVER, GL_LESS, GL_EQUAL, GL_LEQUAL, GL_GREATER, GL_NOTEQUAL, GL_GEQUAL, GL_ALWAYS};

static VkResult VKAPI_CALL gl_CreateSampler(VkDevice d, const VkSamplerCreateInfo *ci, const VkAllocationCallbacks *a, VkSampler *out) {
    (void)d, (void)a;
    VkglSampler *s = calloc(1, sizeof *s);
    vkgl_enter();
    gl_CreateSamplers(1, &s->s);
    bool lin = ci->minFilter == VK_FILTER_LINEAR, mlin = ci->mipmapMode == VK_SAMPLER_MIPMAP_MODE_LINEAR;
    gl_SamplerParameteri(s->s, GL_TEXTURE_MAG_FILTER, ci->magFilter == VK_FILTER_LINEAR ? GL_LINEAR : GL_NEAREST);
    gl_SamplerParameteri(s->s, GL_TEXTURE_MIN_FILTER, lin ? (mlin ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR_MIPMAP_NEAREST)
                                                          : (mlin ? GL_NEAREST_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST));
    gl_SamplerParameteri(s->s, GL_TEXTURE_WRAP_S, (GLint)wrap(ci->addressModeU));
    gl_SamplerParameteri(s->s, GL_TEXTURE_WRAP_T, (GLint)wrap(ci->addressModeV));
    gl_SamplerParameteri(s->s, GL_TEXTURE_WRAP_R, (GLint)wrap(ci->addressModeW));
    gl_SamplerParameterf(s->s, GL_TEXTURE_MIN_LOD, ci->minLod);
    gl_SamplerParameterf(s->s, GL_TEXTURE_MAX_LOD, ci->maxLod);
    gl_SamplerParameterf(s->s, GL_TEXTURE_LOD_BIAS, ci->mipLodBias);
    if (ci->anisotropyEnable && caps.aniso) gl_SamplerParameterf(s->s, GL_TEXTURE_MAX_ANISOTROPY_EXT, ci->maxAnisotropy);
    if (ci->compareEnable) {
        gl_SamplerParameteri(s->s, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
        gl_SamplerParameteri(s->s, GL_TEXTURE_COMPARE_FUNC, (GLint)compare_ops[ci->compareOp & 7]);
    }
    float bc[4] = {0, 0, 0, 0};
    switch (ci->borderColor) {
    case VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK: case VK_BORDER_COLOR_INT_OPAQUE_BLACK: bc[3] = 1; break;
    case VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE: case VK_BORDER_COLOR_INT_OPAQUE_WHITE: bc[0] = bc[1] = bc[2] = bc[3] = 1; break;
    case VK_BORDER_COLOR_FLOAT_CUSTOM_EXT: case VK_BORDER_COLOR_INT_CUSTOM_EXT:
        for (const VkBaseInStructure *p = ci->pNext; p; p = p->pNext)
            if (p->sType == VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_CREATE_INFO_EXT)
                memcpy(bc, ((const VkSamplerCustomBorderColorCreateInfoEXT *)p)->customBorderColor.float32, sizeof bc);
        break;
    default: break;
    }
    gl_SamplerParameterfv(s->s, GL_TEXTURE_BORDER_COLOR, bc);
    vkgl_leave();
    *out = (VkSampler)s;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroySampler(VkDevice d, VkSampler smp, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    VkglSampler *s = (VkglSampler *)smp;
    if (!s) return;
    vkgl_enter();
    gl_DeleteSamplers(1, &s->s);
    vkgl_leave();
    free(s);
}

// ---- views that died: per-context framebuffers holding them are freed in their context (vkgl_cmd.c)
#define DEAD_MAX 65536
static uint64_t dead_ids[DEAD_MAX];
static _Atomic uint64_t dead_n;  // ids recorded so far (the ring holds the last DEAD_MAX)
static pthread_mutex_t dead_lock = PTHREAD_MUTEX_INITIALIZER;
void vkgl_view_dead(uint64_t id) {
    pthread_mutex_lock(&dead_lock);
    dead_ids[atomic_load(&dead_n) % DEAD_MAX] = id;
    atomic_fetch_add(&dead_n, 1);
    pthread_mutex_unlock(&dead_lock);
}
// The ids recorded since *pos (advanced): false if the ring overran them (the caller drops everything instead)
bool vkgl_dead_since(uint64_t *pos, void (*fn)(uint64_t id, void *arg), void *arg) {
    uint64_t end = atomic_load(&dead_n);
    if (end - *pos > DEAD_MAX) { *pos = end; return false; }
    for (; *pos < end; (*pos)++) fn(dead_ids[*pos % DEAD_MAX], arg);
    return true;
}

// ================================================================== synchronization
// Every submission gets a number and a GL fence; the poller thread waits for them in order and publishes how far the
// GPU has got. The renderer's timeline semaphore takes the value its submission signals; fences the number.
typedef struct { uint64_t seq, value; GLsync sync; } Pending;
#define PEND_MAX 4096
static Pending pend[PEND_MAX];
static uint64_t pend_head, pend_tail;  // [head, tail) waiting for the poller
static uint64_t submitted;             // last submission number given
static _Atomic uint64_t completed, completed_value;
static pthread_mutex_t sync_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t sync_new = PTHREAD_COND_INITIALIZER, sync_done = PTHREAD_COND_INITIALIZER;

uint64_t vkgl_completed(void) { return atomic_load(&completed); }
uint64_t vkgl_next_seq(void) { return submitted + 1; }

static void *poller(void *arg) {
    gl_make_current(ctxs[1].win, ctxs[1].gl);
    (void)arg;
    for (;;) {
        pthread_mutex_lock(&sync_lock);
        while (pend_head == pend_tail) pthread_cond_wait(&sync_new, &sync_lock);
        Pending p = pend[pend_head % PEND_MAX];
        pthread_mutex_unlock(&sync_lock);
        while (gl_ClientWaitSync(p.sync, 0, 1000000000ull) == GL_TIMEOUT_EXPIRED) {}
        gl_DeleteSync(p.sync);
        pthread_mutex_lock(&sync_lock);
        pend_head++;
        atomic_store(&completed, p.seq);
        if (p.value) atomic_store(&completed_value, p.value);
        pthread_cond_broadcast(&sync_done);
        pthread_mutex_unlock(&sync_lock);
    }
    return NULL;
}

static void poller_start(void) { pthread_t t; pthread_create(&t, NULL, poller, NULL); pthread_detach(t); }

// (at the end of a submission, on its context) its fence; value: what the renderer's timeline gets (0: none)
static uint64_t submit_fence(uint64_t value) {
    static pthread_once_t once = PTHREAD_ONCE_INIT;
    pthread_once(&once, poller_start);
    GLsync s = gl_FenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    gl_Flush();
    pthread_mutex_lock(&sync_lock);
    while (pend_tail - pend_head >= PEND_MAX) pthread_cond_wait(&sync_done, &sync_lock);
    uint64_t seq = ++submitted;
    pend[pend_tail % PEND_MAX] = (Pending){seq, value, s};
    pend_tail++;
    pthread_cond_signal(&sync_new);
    pthread_mutex_unlock(&sync_lock);
    return seq;
}

static bool wait_until(bool value, uint64_t want, uint64_t timeout_ns) {
    if ((value ? atomic_load(&completed_value) : atomic_load(&completed)) >= want) return true;
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    uint64_t end = (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec + (timeout_ns > 3600000000000ull ? 3600000000000ull : timeout_ns);
    ts.tv_sec = (time_t)(end / 1000000000ull), ts.tv_nsec = (long)(end % 1000000000ull);
    pthread_mutex_lock(&sync_lock);
    bool ok = true;
    while ((value ? atomic_load(&completed_value) : atomic_load(&completed)) < want)
        if (pthread_cond_timedwait(&sync_done, &sync_lock, &ts)) { ok = (value ? atomic_load(&completed_value) : atomic_load(&completed)) >= want; break; }
    pthread_mutex_unlock(&sync_lock);
    return ok;
}
void vkgl_wait(uint64_t seq) { wait_until(false, seq, UINT64_MAX); }

typedef struct { uint64_t seq; } VkglFence;
typedef struct { bool timeline; } VkglSemaphore;

static VkResult VKAPI_CALL gl_CreateFence(VkDevice d, const VkFenceCreateInfo *ci, const VkAllocationCallbacks *a, VkFence *out) {
    (void)d, (void)a;
    VkglFence *f = calloc(1, sizeof *f);
    f->seq = ci->flags & VK_FENCE_CREATE_SIGNALED_BIT ? 0 : UINT64_MAX;
    *out = (VkFence)f;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyFence(VkDevice d, VkFence f, const VkAllocationCallbacks *a) { (void)d, (void)a; free((void *)f); }
static VkResult VKAPI_CALL gl_ResetFences(VkDevice d, uint32_t n, const VkFence *f) {
    (void)d;
    for (uint32_t i = 0; i < n; i++) ((VkglFence *)f[i])->seq = UINT64_MAX;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_GetFenceStatus(VkDevice d, VkFence f) {
    (void)d;
    return ((VkglFence *)f)->seq <= vkgl_completed() ? VK_SUCCESS : VK_NOT_READY;
}
static VkResult VKAPI_CALL gl_WaitForFences(VkDevice d, uint32_t n, const VkFence *f, VkBool32 all, uint64_t timeout) {
    (void)d, (void)all;
    for (uint32_t i = 0; i < n; i++) {
        uint64_t s = ((VkglFence *)f[i])->seq;
        if (s == UINT64_MAX) s = submitted;  // (not submitted: everything so far, as the caller would expect it done)
        if (!wait_until(false, s, timeout)) return VK_TIMEOUT;
    }
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_CreateSemaphore(VkDevice d, const VkSemaphoreCreateInfo *ci, const VkAllocationCallbacks *a, VkSemaphore *out) {
    (void)d, (void)a;
    VkglSemaphore *s = calloc(1, sizeof *s);
    for (const VkBaseInStructure *p = ci->pNext; p; p = p->pNext)
        if (p->sType == VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO)
            s->timeline = ((const VkSemaphoreTypeCreateInfo *)p)->semaphoreType == VK_SEMAPHORE_TYPE_TIMELINE;
    *out = (VkSemaphore)s;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroySemaphore(VkDevice d, VkSemaphore s, const VkAllocationCallbacks *a) { (void)d, (void)a; free((void *)s); }
static VkResult VKAPI_CALL gl_GetSemaphoreCounterValue(VkDevice d, VkSemaphore s, uint64_t *v) {
    (void)d, (void)s;
    *v = atomic_load(&completed_value);
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_WaitSemaphores(VkDevice d, const VkSemaphoreWaitInfo *wi, uint64_t timeout) {
    (void)d;
    uint64_t want = 0;
    for (uint32_t i = 0; i < wi->semaphoreCount; i++) if (wi->pValues[i] > want) want = wi->pValues[i];
    return wait_until(true, want, timeout) ? VK_SUCCESS : VK_TIMEOUT;
}

// ---- submission: each command buffer played on this thread's context, then the fence
static void play(VkCommandBuffer cb) {
    vkgl_replay((VkglCmdBuf *)cb, submitted + 1);
}
static VkResult VKAPI_CALL gl_QueueSubmit(VkQueue q, uint32_t n, const VkSubmitInfo *si, VkFence fence) {
    (void)q;
    if (!vkgl_sticky()) return VK_ERROR_DEVICE_LOST;
    vkgl_ctx_collect();
    uint64_t seq = 0;
    for (uint32_t k = 0; k < n; k++) {
        for (uint32_t i = 0; i < si[k].commandBufferCount; i++) play(si[k].pCommandBuffers[i]);
        uint64_t value = 0;
        for (const VkBaseInStructure *p = si[k].pNext; p; p = p->pNext)
            if (p->sType == VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO) {
                const VkTimelineSemaphoreSubmitInfo *t = (const void *)p;
                for (uint32_t j = 0; j < t->signalSemaphoreValueCount && j < si[k].signalSemaphoreCount; j++)
                    if (((VkglSemaphore *)si[k].pSignalSemaphores[j])->timeline) value = t->pSignalSemaphoreValues[j];
            }
        seq = submit_fence(value);
    }
    if (!n) seq = submit_fence(0);
    if (fence) ((VkglFence *)fence)->seq = seq;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_QueueSubmit2(VkQueue q, uint32_t n, const VkSubmitInfo2 *si, VkFence fence) {
    (void)q;
    if (!vkgl_sticky()) return VK_ERROR_DEVICE_LOST;
    vkgl_ctx_collect();
    uint64_t seq = 0;
    for (uint32_t k = 0; k < n; k++) {
        for (uint32_t i = 0; i < si[k].commandBufferInfoCount; i++) play(si[k].pCommandBufferInfos[i].commandBuffer);
        uint64_t value = 0;
        for (uint32_t j = 0; j < si[k].signalSemaphoreInfoCount; j++) {
            VkglSemaphore *s = (VkglSemaphore *)si[k].pSignalSemaphoreInfos[j].semaphore;
            if (s && s->timeline) value = si[k].pSignalSemaphoreInfos[j].value;
        }
        seq = submit_fence(value);
    }
    if (!n) seq = submit_fence(0);
    if (fence) ((VkglFence *)fence)->seq = seq;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_QueueWaitIdle(VkQueue q) {
    (void)q;
    vkgl_wait(submitted);
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_DeviceWaitIdle(VkDevice d) {
    (void)d;
    vkgl_wait(submitted);
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_QueueBindSparse(VkQueue q, uint32_t n, const VkBindSparseInfo *b, VkFence f) {
    (void)q, (void)n, (void)b, (void)f;
    return VK_ERROR_FEATURE_NOT_PRESENT;
}

// ================================================================== queries
static VkResult VKAPI_CALL gl_CreateQueryPool(VkDevice d, const VkQueryPoolCreateInfo *ci, const VkAllocationCallbacks *a, VkQueryPool *out) {
    (void)d, (void)a;
    VkglQueryPool *p = calloc(1, sizeof *p);
    p->type = ci->queryType;
    p->count = ci->queryCount;
    p->seq = calloc(p->count, sizeof *p->seq);
    vkgl_enter();
    gl_CreateBuffers(1, &p->buf);
    gl_NamedBufferStorage(p->buf, (GLsizeiptr)p->count * 8, NULL, GL_MAP_READ_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_CLIENT_STORAGE_BIT);
    p->map = gl_MapNamedBufferRange(p->buf, 0, (GLsizeiptr)p->count * 8, GL_MAP_READ_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
    vkgl_leave();
    *out = (VkQueryPool)p;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_GetQueryPoolResults(VkDevice d, VkQueryPool pool, uint32_t first, uint32_t n, size_t size, void *data,
                                                  VkDeviceSize stride, VkQueryResultFlags flags) {
    (void)d, (void)size;
    VkglQueryPool *p = (VkglQueryPool *)pool;
    VkResult r = VK_SUCCESS;
    for (uint32_t i = 0; i < n; i++) {
        uint64_t s = p->seq[first + i];
        if (!s || s > vkgl_completed()) {
            if (!(flags & VK_QUERY_RESULT_WAIT_BIT) || !s) { r = VK_NOT_READY; continue; }
            vkgl_wait(s);
        }
        uint64_t v = p->map[first + i];
        if (flags & VK_QUERY_RESULT_64_BIT) memcpy((uint8_t *)data + i * stride, &v, 8);
        else { uint32_t w = (uint32_t)v; memcpy((uint8_t *)data + i * stride, &w, 4); }
    }
    return r;
}

// ================================================================== surface, swapchain, presentation
typedef struct {
    uint32_t n, w, h, next;
    VkFormat format;
    VkPresentModeKHR mode;
    VkglImage *img[4];
    GLuint read_fb[VKGL_MAX_CTX];
} VkglSwapchain;

static void VKAPI_CALL gl_DestroySurfaceKHR(VkInstance i, VkSurfaceKHR s, const VkAllocationCallbacks *a) { (void)i, (void)s, (void)a; }
static VkResult VKAPI_CALL gl_GetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice pd, uint32_t fam, VkSurfaceKHR s, VkBool32 *ok) {
    (void)pd, (void)fam, (void)s;
    *ok = VK_TRUE;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_GetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice pd, VkSurfaceKHR s, VkSurfaceCapabilitiesKHR *c) {
    (void)pd, (void)s;
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(vkgl_window, &w, &h);
    memset(c, 0, sizeof *c);
    c->minImageCount = 2, c->maxImageCount = 4;
    c->currentExtent = (VkExtent2D){(uint32_t)w, (uint32_t)h};
    c->minImageExtent = (VkExtent2D){1, 1};
    c->maxImageExtent = (VkExtent2D){(uint32_t)caps.max_tex, (uint32_t)caps.max_tex};
    c->maxImageArrayLayers = 1;
    c->supportedTransforms = c->currentTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    c->supportedCompositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    c->supportedUsageFlags = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_GetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice pd, VkSurfaceKHR s, uint32_t *n, VkSurfaceFormatKHR *f) {
    (void)pd, (void)s;
    if (f && *n) f[0] = (VkSurfaceFormatKHR){VK_FORMAT_B8G8R8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR};
    *n = 1;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_GetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice pd, VkSurfaceKHR s, uint32_t *n, VkPresentModeKHR *m) {
    (void)pd, (void)s;
    static const VkPresentModeKHR modes[] = {VK_PRESENT_MODE_FIFO_KHR, VK_PRESENT_MODE_IMMEDIATE_KHR};
    if (!m) { *n = 2; return VK_SUCCESS; }
    uint32_t k = *n < 2 ? *n : 2;
    memcpy(m, modes, k * sizeof *m);
    *n = k;
    return k < 2 ? VK_INCOMPLETE : VK_SUCCESS;
}

static VkResult VKAPI_CALL gl_CreateSwapchainKHR(VkDevice d, const VkSwapchainCreateInfoKHR *ci, const VkAllocationCallbacks *a, VkSwapchainKHR *out) {
    (void)a;
    VkglSwapchain *sc = calloc(1, sizeof *sc);
    sc->n = ci->minImageCount < 2 ? 2 : ci->minImageCount > 4 ? 4 : ci->minImageCount;
    sc->w = ci->imageExtent.width, sc->h = ci->imageExtent.height;
    sc->format = ci->imageFormat;
    sc->mode = ci->presentMode;
    VkImageCreateInfo ii = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = ci->imageFormat,
                            .extent = {sc->w, sc->h, 1}, .mipLevels = 1, .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT};
    for (uint32_t i = 0; i < sc->n; i++) gl_CreateImage(d, &ii, NULL, (VkImage *)&sc->img[i]);
    *out = (VkSwapchainKHR)sc;
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroySwapchainKHR(VkDevice d, VkSwapchainKHR swapchain, const VkAllocationCallbacks *a) {
    (void)a;
    VkglSwapchain *sc = (VkglSwapchain *)swapchain;
    if (!sc) return;
    for (uint32_t i = 0; i < sc->n; i++) gl_DestroyImage(d, (VkImage)sc->img[i], NULL);
    VkglCtx *c = vkgl_sticky();  // (its read framebuffer: in the context presenting - the others leak one name each)
    if (c && sc->read_fb[c->id]) gl_DeleteFramebuffers(1, &sc->read_fb[c->id]);
    free(sc);
}
static VkResult VKAPI_CALL gl_GetSwapchainImagesKHR(VkDevice d, VkSwapchainKHR swapchain, uint32_t *n, VkImage *img) {
    (void)d;
    VkglSwapchain *sc = (VkglSwapchain *)swapchain;
    if (!img) { *n = sc->n; return VK_SUCCESS; }
    uint32_t k = *n < sc->n ? *n : sc->n;
    for (uint32_t i = 0; i < k; i++) img[i] = (VkImage)sc->img[i];
    *n = k;
    return k < sc->n ? VK_INCOMPLETE : VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_AcquireNextImageKHR(VkDevice d, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore s, VkFence f, uint32_t *idx) {
    (void)d, (void)timeout, (void)s;
    VkglSwapchain *sc = (VkglSwapchain *)swapchain;
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(vkgl_window, &w, &h);
    if ((uint32_t)w != sc->w || (uint32_t)h != sc->h) return VK_ERROR_OUT_OF_DATE_KHR;
    *idx = sc->next;
    sc->next = (sc->next + 1) % sc->n;
    if (f) ((VkglFence *)f)->seq = 0;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_QueuePresentKHR(VkQueue q, const VkPresentInfoKHR *pi) {
    (void)q;
    VkglCtx *c = vkgl_sticky();
    if (!c) return VK_ERROR_DEVICE_LOST;
    for (uint32_t i = 0; i < pi->swapchainCount; i++) {
        VkglSwapchain *sc = (VkglSwapchain *)pi->pSwapchains[i];
        VkglImage *im = sc->img[pi->pImageIndices[i]];
        if (!sc->read_fb[c->id]) gl_CreateFramebuffers(1, &sc->read_fb[c->id]);
        GLuint fb = sc->read_fb[c->id];
        gl_NamedFramebufferTexture(fb, GL_COLOR_ATTACHMENT0, im->tex, 0);
        gl_NamedFramebufferReadBuffer(fb, GL_COLOR_ATTACHMENT0);
        gl_Disable(GL_SCISSOR_TEST);
        gl_Disable(GL_FRAMEBUFFER_SRGB);
        // (memory row 0 is the window image's top: the window's is its bottom)
        gl_BlitNamedFramebuffer(fb, 0, 0, 0, (GLint)sc->w, (GLint)sc->h, 0, (GLint)sc->h, (GLint)sc->w, 0, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        gl_Enable(GL_FRAMEBUFFER_SRGB);
        static int interval[VKGL_MAX_CTX] = {-2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2};  // (per context)
        int want = sc->mode == VK_PRESENT_MODE_IMMEDIATE_KHR || sc->mode == VK_PRESENT_MODE_MAILBOX_KHR ? 0 : 1;
        if (want != interval[c->id]) { SDL_GL_SetSwapInterval(want); interval[c->id] = want; }
        gl_swap();
        extern void vkgl_state_forget(void);  // (vkgl_cmd.c: what this did to the GL state)
        vkgl_state_forget();
    }
    return VK_SUCCESS;
}

// ================================================================== function table
// (vkgl_cmd.c / vkgl_pipe.c)
PFN_vkVoidFunction vkgl_cmd_proc(const char *name);
PFN_vkVoidFunction vkgl_pipe_proc(const char *name);

PFN_vkVoidFunction VKAPI_CALL vkgl_get_instance_proc_addr(VkInstance inst, const char *name);
static PFN_vkVoidFunction VKAPI_CALL gl_GetDeviceProcAddr(VkDevice d, const char *name) { (void)d; return vkgl_get_instance_proc_addr(NULL, name); }

PFN_vkVoidFunction VKAPI_CALL vkgl_get_instance_proc_addr(VkInstance inst, const char *name) {
    (void)inst;
    if (!name || strncmp(name, "vk", 2)) return NULL;
    static const struct { const char *n; PFN_vkVoidFunction f; } tab[] = {
#define E(x) {"vk" #x, (PFN_vkVoidFunction)gl_##x},
#define E2(x, y) {"vk" #x, (PFN_vkVoidFunction)gl_##y},
        E(CreateInstance) E(DestroyInstance) E(EnumerateInstanceVersion) E(EnumerateInstanceExtensionProperties)
        E(EnumeratePhysicalDevices) E(GetPhysicalDeviceProperties) E(GetPhysicalDeviceProperties2)
        E2(GetPhysicalDeviceProperties2KHR, GetPhysicalDeviceProperties2) E(GetPhysicalDeviceFeatures)
        E(GetPhysicalDeviceFeatures2) E(GetPhysicalDeviceFormatProperties) E(GetPhysicalDeviceMemoryProperties)
        E(GetPhysicalDeviceMemoryProperties2) E2(GetPhysicalDeviceMemoryProperties2KHR, GetPhysicalDeviceMemoryProperties2)
        E(GetPhysicalDeviceQueueFamilyProperties) E(EnumerateDeviceExtensionProperties) E(GetDeviceProcAddr)
        E(CreateDevice) E(DestroyDevice) E(GetDeviceQueue) E(DestroySurfaceKHR) E(GetPhysicalDeviceSurfaceSupportKHR)
        E(GetPhysicalDeviceSurfaceCapabilitiesKHR) E(GetPhysicalDeviceSurfaceFormatsKHR)
        E(GetPhysicalDeviceSurfacePresentModesKHR) E(AllocateMemory) E(FreeMemory) E(MapMemory) E(UnmapMemory)
        E(FlushMappedMemoryRanges) E2(InvalidateMappedMemoryRanges, FlushMappedMemoryRanges) E(CreateBuffer)
        E(DestroyBuffer) E(GetBufferMemoryRequirements) E(GetBufferMemoryRequirements2)
        E2(GetBufferMemoryRequirements2KHR, GetBufferMemoryRequirements2) E(BindBufferMemory) E(BindBufferMemory2)
        E2(BindBufferMemory2KHR, BindBufferMemory2) E(CreateImage) E(DestroyImage) E(GetImageMemoryRequirements)
        E(GetImageMemoryRequirements2) E2(GetImageMemoryRequirements2KHR, GetImageMemoryRequirements2)
        E(BindImageMemory) E(BindImageMemory2) E2(BindImageMemory2KHR, BindImageMemory2) E(GetDeviceBufferMemoryRequirements)
        E(GetDeviceImageMemoryRequirements) E(CreateImageView)
        E(DestroyImageView) E(CreateSampler) E(DestroySampler) E(CreateFence) E(DestroyFence) E(ResetFences)
        E(GetFenceStatus) E(WaitForFences) E(CreateSemaphore) E(DestroySemaphore) E(GetSemaphoreCounterValue)
        E(WaitSemaphores) E(QueueSubmit) E(QueueSubmit2) E(QueueWaitIdle) E(DeviceWaitIdle) E(QueueBindSparse)
        E(CreateQueryPool) E(GetQueryPoolResults) E(CreateSwapchainKHR) E(DestroySwapchainKHR)
        E(GetSwapchainImagesKHR) E(AcquireNextImageKHR) E(QueuePresentKHR)
#undef E
#undef E2
    };
    for (size_t i = 0; i < sizeof tab / sizeof *tab; i++)
        if (!strcmp(tab[i].n, name)) return tab[i].f;
    PFN_vkVoidFunction f = vkgl_cmd_proc(name);
    if (!f) f = vkgl_pipe_proc(name);
    if (!f) {  // (extension functions the renderer only asks for where they might be: not worth a line)
        size_t l = strlen(name);
        bool ext = l > 3 && (!strcmp(name + l - 3, "EXT") || !strcmp(name + l - 3, "KHR") || !strcmp(name + l - 2, "NV"));
        static int n;
        if (!ext && n++ < 40) LOG("[gl] %s: not provided\n", name);
    }
    return f;
}
