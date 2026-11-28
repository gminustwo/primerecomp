// Vulkan on OpenGL (vkgl.h): command buffers. vkCmd* append a command (fixed part + variable data) to the buffer;
// vkgl_replay plays them on the submitting thread's context at submission, keeping the GL state it set in a shadow
// so a draw only changes what differs.
#include <stdio.h>

#include "vkgl_internal.h"

// ================================================================== recording
enum {
    C_BIND_PIPE = 1, C_VIEWPORT, C_SCISSOR, C_DEPTH_BIAS, C_BLEND_CONST, C_ST_CMASK, C_ST_WMASK, C_ST_REF, C_BIND_SETS,
    C_BIND_IB, C_BIND_VB, C_DRAW, C_DRAW_IDX, C_DISPATCH, C_COPY_BUF, C_COPY_IMG, C_BLIT, C_BUF_TO_IMG, C_IMG_TO_BUF,
    C_FILL, C_CLEAR_COLOR, C_CLEAR_DS, C_CLEAR_ATT, C_RESOLVE, C_BARRIER, C_BEGIN_Q, C_END_Q, C_RESET_Q, C_TIMESTAMP,
    C_PUSH, C_BEGIN_RENDERING, C_END_RENDERING, C_CULL, C_FRONT, C_TOPO, C_DT, C_DW, C_DOP, C_STEN, C_SOP, C_DBE,
    C_PRE, C_RD,
};
typedef struct {
    uint32_t op, size;  // size: of the whole command, data included
    union {
        struct { void *p; uint32_t bp; } pipe;
        VkViewport vp;
        VkRect2D sc;
        float f[4];
        struct { uint32_t face, v; } st;
        struct { uint32_t bp, first, n; void *layout; } sets;  // + n set pointers
        struct { void *buf; uint64_t off; uint32_t type; } ib;
        struct { uint32_t first, n; } vb;                        // + n (buffer, offset)
        struct { uint32_t a, b, c, d, e; int32_t off; } draw;
        struct { void *src, *dst; uint32_t n, filter, aspect; } copy;  // + n regions
        struct { void *buf; uint64_t off, size; uint32_t data; } fill;
        struct { void *img; uint32_t n; VkClearValue v; } clear;  // + n ranges
        struct { uint32_t na, nr; } catt;                         // + na attachments, nr rects
        struct { void *pool; uint32_t q, n; } q;
        struct { uint32_t off, n; } push;                         // + n bytes
        struct { VkRect2D area; uint32_t layers, ncolor; } ren;   // + ncolor + 2 attachments
        uint32_t u[4];
    };
} Cmd;
typedef struct { VkglView *view; VkAttachmentLoadOp load; VkClearValue clear; } Att;

static void *put(VkCommandBuffer cbh, uint32_t op, size_t extra, Cmd **out) {
    VkglCmdBuf *cb = (VkglCmdBuf *)cbh;
    size_t size = (sizeof(Cmd) + extra + 15) & ~(size_t)15;
    if (cb->len + size > cb->cap) {
        cb->cap = (cb->len + size) * 2 + 4096;
        cb->data = realloc(cb->data, cb->cap);
    }
    Cmd *c = (Cmd *)(cb->data + cb->len);
    memset(c, 0, sizeof *c);
    c->op = op;
    c->size = (uint32_t)size;
    cb->len += size;
    *out = c;
    return c + 1;
}
#define PUT(op, extra) Cmd *c; void *x = put(cbh, op, extra, &c); (void)x

// ---- pools and buffers
typedef struct { VkglCmdBuf **cb; uint32_t n; } VkglPool;
static VkResult VKAPI_CALL gl_CreateCommandPool(VkDevice d, const VkCommandPoolCreateInfo *ci, const VkAllocationCallbacks *a, VkCommandPool *out) {
    (void)d, (void)ci, (void)a;
    *out = (VkCommandPool)calloc(1, sizeof(VkglPool));
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_DestroyCommandPool(VkDevice d, VkCommandPool pool, const VkAllocationCallbacks *a) {
    (void)d, (void)a;
    VkglPool *p = (VkglPool *)pool;
    if (!p) return;
    for (uint32_t i = 0; i < p->n; i++) if (p->cb[i]) { free(p->cb[i]->data); free(p->cb[i]); }
    free(p->cb);
    free(p);
}
static VkResult VKAPI_CALL gl_ResetCommandPool(VkDevice d, VkCommandPool pool, VkCommandPoolResetFlags f) {
    (void)d, (void)f;
    VkglPool *p = (VkglPool *)pool;
    for (uint32_t i = 0; i < p->n; i++) if (p->cb[i]) p->cb[i]->len = 0;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_AllocateCommandBuffers(VkDevice d, const VkCommandBufferAllocateInfo *ai, VkCommandBuffer *out) {
    (void)d;
    VkglPool *p = (VkglPool *)ai->commandPool;
    for (uint32_t i = 0; i < ai->commandBufferCount; i++) {
        VkglCmdBuf *cb = calloc(1, sizeof *cb);
        p->cb = realloc(p->cb, (p->n + 1) * sizeof *p->cb);
        p->cb[p->n++] = cb;
        out[i] = (VkCommandBuffer)cb;
    }
    return VK_SUCCESS;
}
static void VKAPI_CALL gl_FreeCommandBuffers(VkDevice d, VkCommandPool pool, uint32_t n, const VkCommandBuffer *cbs) {
    (void)d;
    VkglPool *p = (VkglPool *)pool;
    for (uint32_t i = 0; i < n; i++)
        for (uint32_t k = 0; k < p->n; k++)
            if (p->cb[k] == (VkglCmdBuf *)cbs[i]) { free(p->cb[k]->data); free(p->cb[k]); p->cb[k] = NULL; }
}
static VkResult VKAPI_CALL gl_BeginCommandBuffer(VkCommandBuffer cbh, const VkCommandBufferBeginInfo *bi) {
    (void)bi;
    ((VkglCmdBuf *)cbh)->len = 0;
    return VK_SUCCESS;
}
static VkResult VKAPI_CALL gl_EndCommandBuffer(VkCommandBuffer cbh) { (void)cbh; return VK_SUCCESS; }
static VkResult VKAPI_CALL gl_ResetCommandBuffer(VkCommandBuffer cbh, VkCommandBufferResetFlags f) { (void)f; ((VkglCmdBuf *)cbh)->len = 0; return VK_SUCCESS; }

// ---- commands
static void VKAPI_CALL gl_CmdBindPipeline(VkCommandBuffer cbh, VkPipelineBindPoint bp, VkPipeline p) {
    PUT(C_BIND_PIPE, 0);
    c->pipe.p = (void *)p, c->pipe.bp = bp == VK_PIPELINE_BIND_POINT_COMPUTE;
}
static void VKAPI_CALL gl_CmdSetViewport(VkCommandBuffer cbh, uint32_t first, uint32_t n, const VkViewport *v) {
    (void)first, (void)n;
    PUT(C_VIEWPORT, 0);
    c->vp = v[0];
}
static void VKAPI_CALL gl_CmdSetScissor(VkCommandBuffer cbh, uint32_t first, uint32_t n, const VkRect2D *r) {
    (void)first, (void)n;
    PUT(C_SCISSOR, 0);
    c->sc = r[0];
}
static void VKAPI_CALL gl_CmdSetDepthBias(VkCommandBuffer cbh, float k, float clamp, float slope) {
    PUT(C_DEPTH_BIAS, 0);
    c->f[0] = k, c->f[1] = clamp, c->f[2] = slope;
}
static void VKAPI_CALL gl_CmdSetBlendConstants(VkCommandBuffer cbh, const float bc[4]) { PUT(C_BLEND_CONST, 0); memcpy(c->f, bc, 16); }
static void VKAPI_CALL gl_CmdSetStencilCompareMask(VkCommandBuffer cbh, VkStencilFaceFlags f, uint32_t m) { PUT(C_ST_CMASK, 0); c->st.face = f, c->st.v = m; }
static void VKAPI_CALL gl_CmdSetStencilWriteMask(VkCommandBuffer cbh, VkStencilFaceFlags f, uint32_t m) { PUT(C_ST_WMASK, 0); c->st.face = f, c->st.v = m; }
static void VKAPI_CALL gl_CmdSetStencilReference(VkCommandBuffer cbh, VkStencilFaceFlags f, uint32_t m) { PUT(C_ST_REF, 0); c->st.face = f, c->st.v = m; }
static void VKAPI_CALL gl_CmdBindDescriptorSets(VkCommandBuffer cbh, VkPipelineBindPoint bp, VkPipelineLayout layout, uint32_t first,
                                                uint32_t n, const VkDescriptorSet *sets, uint32_t ndyn, const uint32_t *dyn) {
    (void)ndyn, (void)dyn;
    PUT(C_BIND_SETS, n * sizeof(void *));
    c->sets.bp = bp == VK_PIPELINE_BIND_POINT_COMPUTE, c->sets.first = first, c->sets.n = n, c->sets.layout = (void *)layout;
    memcpy(x, sets, n * sizeof(void *));
}
static void VKAPI_CALL gl_CmdBindIndexBuffer(VkCommandBuffer cbh, VkBuffer buf, VkDeviceSize off, VkIndexType t) {
    PUT(C_BIND_IB, 0);
    c->ib.buf = (void *)buf, c->ib.off = off, c->ib.type = t;
}
static void VKAPI_CALL gl_CmdBindVertexBuffers(VkCommandBuffer cbh, uint32_t first, uint32_t n, const VkBuffer *bufs, const VkDeviceSize *offs) {
    PUT(C_BIND_VB, n * 16);
    c->vb.first = first, c->vb.n = n;
    uint64_t *v = x;
    for (uint32_t i = 0; i < n; i++) v[i * 2] = (uint64_t)(uintptr_t)bufs[i], v[i * 2 + 1] = offs[i];
}
static void VKAPI_CALL gl_CmdDraw(VkCommandBuffer cbh, uint32_t vc, uint32_t ic, uint32_t fv, uint32_t fi) {
    PUT(C_DRAW, 0);
    c->draw.a = vc, c->draw.b = ic, c->draw.c = fv, c->draw.d = fi;
}
static void VKAPI_CALL gl_CmdDrawIndexed(VkCommandBuffer cbh, uint32_t ic, uint32_t inst, uint32_t fi, int32_t vo, uint32_t finst) {
    PUT(C_DRAW_IDX, 0);
    c->draw.a = ic, c->draw.b = inst, c->draw.c = fi, c->draw.off = vo, c->draw.d = finst;
}
static void VKAPI_CALL gl_CmdDispatch(VkCommandBuffer cbh, uint32_t gx, uint32_t gy, uint32_t gz) {
    PUT(C_DISPATCH, 0);
    c->draw.a = gx, c->draw.b = gy, c->draw.c = gz;
}
static void VKAPI_CALL gl_CmdCopyBuffer(VkCommandBuffer cbh, VkBuffer src, VkBuffer dst, uint32_t n, const VkBufferCopy *r) {
    PUT(C_COPY_BUF, n * sizeof *r);
    c->copy.src = (void *)src, c->copy.dst = (void *)dst, c->copy.n = n;
    memcpy(x, r, n * sizeof *r);
}
static void VKAPI_CALL gl_CmdCopyImage(VkCommandBuffer cbh, VkImage src, VkImageLayout sl, VkImage dst, VkImageLayout dl, uint32_t n, const VkImageCopy *r) {
    (void)sl, (void)dl;
    PUT(C_COPY_IMG, n * sizeof *r);
    c->copy.src = (void *)src, c->copy.dst = (void *)dst, c->copy.n = n;
    memcpy(x, r, n * sizeof *r);
}
static void VKAPI_CALL gl_CmdBlitImage(VkCommandBuffer cbh, VkImage src, VkImageLayout sl, VkImage dst, VkImageLayout dl, uint32_t n,
                                       const VkImageBlit *r, VkFilter filter) {
    (void)sl, (void)dl;
    PUT(C_BLIT, n * sizeof *r);
    c->copy.src = (void *)src, c->copy.dst = (void *)dst, c->copy.n = n, c->copy.filter = filter;
    memcpy(x, r, n * sizeof *r);
}
static void VKAPI_CALL gl_CmdResolveImage(VkCommandBuffer cbh, VkImage src, VkImageLayout sl, VkImage dst, VkImageLayout dl, uint32_t n,
                                          const VkImageResolve *r) {
    (void)sl, (void)dl;
    PUT(C_RESOLVE, n * sizeof *r);
    c->copy.src = (void *)src, c->copy.dst = (void *)dst, c->copy.n = n;
    memcpy(x, r, n * sizeof *r);
}
static void VKAPI_CALL gl_CmdCopyBufferToImage(VkCommandBuffer cbh, VkBuffer src, VkImage dst, VkImageLayout l, uint32_t n, const VkBufferImageCopy *r) {
    (void)l;
    PUT(C_BUF_TO_IMG, n * sizeof *r);
    c->copy.src = (void *)src, c->copy.dst = (void *)dst, c->copy.n = n;
    memcpy(x, r, n * sizeof *r);
}
static void VKAPI_CALL gl_CmdCopyImageToBuffer(VkCommandBuffer cbh, VkImage src, VkImageLayout l, VkBuffer dst, uint32_t n, const VkBufferImageCopy *r) {
    (void)l;
    PUT(C_IMG_TO_BUF, n * sizeof *r);
    c->copy.src = (void *)src, c->copy.dst = (void *)dst, c->copy.n = n;
    memcpy(x, r, n * sizeof *r);
}
static void VKAPI_CALL gl_CmdFillBuffer(VkCommandBuffer cbh, VkBuffer buf, VkDeviceSize off, VkDeviceSize size, uint32_t data) {
    PUT(C_FILL, 0);
    c->fill.buf = (void *)buf, c->fill.off = off, c->fill.size = size, c->fill.data = data;
}
static void VKAPI_CALL gl_CmdClearColorImage(VkCommandBuffer cbh, VkImage img, VkImageLayout l, const VkClearColorValue *v, uint32_t n,
                                             const VkImageSubresourceRange *r) {
    (void)l;
    PUT(C_CLEAR_COLOR, n * sizeof *r);
    c->clear.img = (void *)img, c->clear.n = n, c->clear.v.color = *v;
    memcpy(x, r, n * sizeof *r);
}
static void VKAPI_CALL gl_CmdClearDepthStencilImage(VkCommandBuffer cbh, VkImage img, VkImageLayout l, const VkClearDepthStencilValue *v,
                                                    uint32_t n, const VkImageSubresourceRange *r) {
    (void)l;
    PUT(C_CLEAR_DS, n * sizeof *r);
    c->clear.img = (void *)img, c->clear.n = n, c->clear.v.depthStencil = *v;
    memcpy(x, r, n * sizeof *r);
}
static void VKAPI_CALL gl_CmdClearAttachments(VkCommandBuffer cbh, uint32_t na, const VkClearAttachment *a, uint32_t nr, const VkClearRect *r) {
    PUT(C_CLEAR_ATT, na * sizeof *a + nr * sizeof *r);
    c->catt.na = na, c->catt.nr = nr;
    memcpy(x, a, na * sizeof *a);
    memcpy((uint8_t *)x + na * sizeof *a, r, nr * sizeof *r);
}
static void VKAPI_CALL gl_CmdPipelineBarrier(VkCommandBuffer cbh, VkPipelineStageFlags s, VkPipelineStageFlags d, VkDependencyFlags f,
                                             uint32_t nm, const VkMemoryBarrier *m, uint32_t nb, const VkBufferMemoryBarrier *b,
                                             uint32_t ni, const VkImageMemoryBarrier *i) {
    (void)s, (void)d, (void)f, (void)nm, (void)m, (void)nb, (void)b, (void)ni, (void)i;
    PUT(C_BARRIER, 0);
}
static void VKAPI_CALL gl_CmdPipelineBarrier2(VkCommandBuffer cbh, const VkDependencyInfo *di) { (void)di; PUT(C_BARRIER, 0); }
static void VKAPI_CALL gl_CmdBeginQuery(VkCommandBuffer cbh, VkQueryPool pool, uint32_t q, VkQueryControlFlags f) {
    (void)f;
    PUT(C_BEGIN_Q, 0);
    c->q.pool = (void *)pool, c->q.q = q;
}
static void VKAPI_CALL gl_CmdEndQuery(VkCommandBuffer cbh, VkQueryPool pool, uint32_t q) { PUT(C_END_Q, 0); c->q.pool = (void *)pool, c->q.q = q; }
static void VKAPI_CALL gl_CmdResetQueryPool(VkCommandBuffer cbh, VkQueryPool pool, uint32_t first, uint32_t n) {
    PUT(C_RESET_Q, 0);
    c->q.pool = (void *)pool, c->q.q = first, c->q.n = n;
}
static void VKAPI_CALL gl_CmdWriteTimestamp(VkCommandBuffer cbh, VkPipelineStageFlagBits s, VkQueryPool pool, uint32_t q) {
    (void)s;
    PUT(C_TIMESTAMP, 0);
    c->q.pool = (void *)pool, c->q.q = q;
}
static void VKAPI_CALL gl_CmdWriteTimestamp2(VkCommandBuffer cbh, VkPipelineStageFlags2 s, VkQueryPool pool, uint32_t q) {
    (void)s;
    PUT(C_TIMESTAMP, 0);
    c->q.pool = (void *)pool, c->q.q = q;
}
static void VKAPI_CALL gl_CmdPushConstants(VkCommandBuffer cbh, VkPipelineLayout l, VkShaderStageFlags st, uint32_t off, uint32_t n, const void *v) {
    (void)l, (void)st;
    PUT(C_PUSH, n);
    c->push.off = off, c->push.n = n;
    memcpy(x, v, n);
}
static void VKAPI_CALL gl_CmdBeginRendering(VkCommandBuffer cbh, const VkRenderingInfo *ri) {
    PUT(C_BEGIN_RENDERING, (ri->colorAttachmentCount + 2) * sizeof(Att));
    c->ren.area = ri->renderArea, c->ren.layers = ri->layerCount, c->ren.ncolor = ri->colorAttachmentCount;
    Att *a = x;
    for (uint32_t i = 0; i < ri->colorAttachmentCount; i++)
        a[i] = (Att){(VkglView *)ri->pColorAttachments[i].imageView, ri->pColorAttachments[i].loadOp, ri->pColorAttachments[i].clearValue};
    const VkRenderingAttachmentInfo *ds[2] = {ri->pDepthAttachment, ri->pStencilAttachment};
    for (int k = 0; k < 2; k++)
        a[ri->colorAttachmentCount + k] = ds[k] ? (Att){(VkglView *)ds[k]->imageView, ds[k]->loadOp, ds[k]->clearValue}
                                                : (Att){NULL, VK_ATTACHMENT_LOAD_OP_LOAD, {{{0}}}};
}
static void VKAPI_CALL gl_CmdEndRendering(VkCommandBuffer cbh) { PUT(C_END_RENDERING, 0); }
static void VKAPI_CALL gl_CmdBeginRenderPass(VkCommandBuffer cbh, const VkRenderPassBeginInfo *bi, VkSubpassContents s) {
    (void)cbh, (void)bi, (void)s;
    static int n;
    if (n++ < 3) LOG("[gl] render passes aren't supported (dynamic rendering is)\n");
}
static void VKAPI_CALL gl_CmdEndRenderPass(VkCommandBuffer cbh) { (void)cbh; }
#define SETU(name, OP, T) static void VKAPI_CALL gl_Cmd##name(VkCommandBuffer cbh, T v) { PUT(OP, 0); c->u[0] = (uint32_t)v; }
SETU(SetCullMode, C_CULL, VkCullModeFlags)
SETU(SetFrontFace, C_FRONT, VkFrontFace)
SETU(SetPrimitiveTopology, C_TOPO, VkPrimitiveTopology)
SETU(SetDepthTestEnable, C_DT, VkBool32)
SETU(SetDepthWriteEnable, C_DW, VkBool32)
SETU(SetDepthCompareOp, C_DOP, VkCompareOp)
SETU(SetStencilTestEnable, C_STEN, VkBool32)
SETU(SetDepthBiasEnable, C_DBE, VkBool32)
SETU(SetPrimitiveRestartEnable, C_PRE, VkBool32)
SETU(SetRasterizerDiscardEnable, C_RD, VkBool32)
#undef SETU
static void VKAPI_CALL gl_CmdSetStencilOp(VkCommandBuffer cbh, VkStencilFaceFlags f, VkStencilOp fail, VkStencilOp pass, VkStencilOp zfail, VkCompareOp op) {
    PUT(C_SOP, 0);
    c->draw.a = f, c->draw.b = fail, c->draw.c = pass, c->draw.d = zfail, c->draw.e = op;
}

// ================================================================== replay state (per context)
typedef struct {
    // what the commands set
    VkglPipeline *pipe[2];  // graphics, compute
    VkglSet *set[2][VKGL_MAX_SETS];
    uint8_t push[VKGL_PUSH_SIZE];
    bool push_dirty;
    struct { VkglBuffer *buf; uint64_t off; } vb[VKGL_MAX_VB];
    VkglBuffer *ib;
    uint64_t ib_off;
    uint32_t ib_type;
    VkViewport vp;
    VkRect2D sc;
    float bias[3], blend_const[4];
    uint32_t cmask[2], wmask[2], ref[2];
    uint32_t cull, front, topo, dt, dw, dop, sten, sop[2][4], dbe, pre, rd;
    bool in_rendering;
    GLuint fbo;
    // what the GL context has (shadow); valid false: unknown, everything set again
    struct {
        bool valid;
        GLuint prog, vao, fbo;
        bool upper_left;
        GLint vp[4], sc[4];
        float depth_range[2];
        uint32_t enables;  // E_* bits
        GLenum cull, front, depth_op;
        bool depth_mask, line_mode;
        float bias[2], blend_const[4];
        uint32_t stencil[2][7];  // func, ref, cmask, wmask, fail, zfail, pass
        uint32_t nblend;
        struct { bool on; GLenum src, dst, srca, dsta, op, opa; uint8_t mask; } blend[8];
        uint32_t clip_mask;
    } gl;
    // per-context objects
    struct { uint64_t key[10]; GLuint fbo; } fbs[256];
    int nfbs;
    uint64_t dead_pos;
    GLuint tmp_fb[2];  // (blits, resolves)
    GLuint zero_buf;   // (vertex input with no buffer bound)
    GLuint push_buf;
    uint8_t *push_map;
    uint64_t push_off, push_seg_seq[16];
    uint64_t seq;
} Rs;
enum { E_SCISSOR = 1, E_DEPTH = 2, E_STENCIL = 4, E_CULL = 8, E_BIAS = 16, E_RESTART = 32, E_DISCARD = 64, E_CLAMP = 128,
       E_A2C = 256 };
static Rs rs_all[VKGL_MAX_CTX];

void vkgl_state_forget(void) {
    VkglCtx *c = vkgl_sticky();
    if (c) rs_all[c->id].gl.valid = false;
}

// ---- per-context framebuffers: by the views they hold (their ids), dropped once one of the views is destroyed
static void drop_fbs_with(uint64_t id, void *arg) {
    Rs *r = arg;
    for (int i = 0; i < r->nfbs;) {
        bool has = false;
        for (int k = 0; k < 10; k++) has |= r->fbs[i].key[k] == id;
        if (!has) { i++; continue; }
        gl_DeleteFramebuffers(1, &r->fbs[i].fbo);
        if (r->gl.fbo == r->fbs[i].fbo) r->gl.fbo = (GLuint)-1;
        r->fbs[i] = r->fbs[--r->nfbs];
    }
}

void vkgl_ctx_collect(void) {
    VkglCtx *c = vkgl_sticky();
    if (!c) return;
    Rs *r = &rs_all[c->id];
    if (!vkgl_dead_since(&r->dead_pos, drop_fbs_with, r)) {  // (too many died: all of them made again as needed)
        for (int i = 0; i < r->nfbs; i++) gl_DeleteFramebuffers(1, &r->fbs[i].fbo);
        r->nfbs = 0;
        r->gl.fbo = (GLuint)-1;
    }
}

static GLuint framebuffer(Rs *r, Att *a, uint32_t ncolor, bool layered) {
    uint64_t key[10] = {0};
    for (uint32_t i = 0; i < ncolor && i < 8; i++) key[i] = a[i].view ? a[i].view->id : 0;
    VkglView *ds = a[ncolor].view ? a[ncolor].view : a[ncolor + 1].view;
    key[8] = ds ? ds->id : 0;
    key[9] = ncolor | (layered ? 0x100 : 0);
    for (int i = 0; i < r->nfbs; i++)
        if (!memcmp(r->fbs[i].key, key, sizeof key)) return r->fbs[i].fbo;
    if (r->nfbs == 256) { gl_DeleteFramebuffers(1, &r->fbs[0].fbo); r->fbs[0] = r->fbs[--r->nfbs]; r->gl.fbo = (GLuint)-1; }
    GLuint fb;
    gl_CreateFramebuffers(1, &fb);
    GLenum bufs[8];
    for (uint32_t i = 0; i < ncolor && i < 8; i++) {
        bufs[i] = a[i].view && a[i].view->tex ? GL_COLOR_ATTACHMENT0 + i : GL_NONE;
        if (bufs[i] != GL_NONE) gl_NamedFramebufferTexture(fb, GL_COLOR_ATTACHMENT0 + i, a[i].view->tex, 0);
    }
    gl_NamedFramebufferDrawBuffers(fb, (GLsizei)(ncolor < 8 ? ncolor : 8), bufs);
    if (ds && ds->tex) {
        GLenum at = ds->fmt->kind == 5 ? GL_DEPTH_STENCIL_ATTACHMENT : ds->fmt->kind == 4 ? GL_STENCIL_ATTACHMENT : GL_DEPTH_ATTACHMENT;
        gl_NamedFramebufferTexture(fb, at, ds->tex, 0);
    }
    GLenum st = gl_CheckNamedFramebufferStatus(fb, GL_DRAW_FRAMEBUFFER);
    if (st != GL_FRAMEBUFFER_COMPLETE) {
        static int n;
        if (n++ < 10) LOG("[gl] framebuffer incomplete: %#x (%u colors, depth %s)\n", st, ncolor, ds ? "yes" : "no");
    }
    memcpy(r->fbs[r->nfbs].key, key, sizeof key);
    r->fbs[r->nfbs++].fbo = fb;
    return fb;
}

static void set_enable(Rs *r, uint32_t bit, GLenum cap, bool on) {
    if (r->gl.valid && !!(r->gl.enables & bit) == on) return;
    if (on) gl_Enable(cap), r->gl.enables |= bit;
    else gl_Disable(cap), r->gl.enables &= ~bit;
}

static void bind_fbo(Rs *r, GLuint fb) {
    if (r->gl.valid && r->gl.fbo == fb) return;
    gl_BindFramebuffer(GL_DRAW_FRAMEBUFFER, fb);
    r->gl.fbo = fb;
}

// Clears with the scissor at rect and every channel written (masks restored at the next draw)
static void clear_prepare(Rs *r, const VkRect2D *rect, bool color, bool depth, bool stencil) {
    set_enable(r, E_SCISSOR, GL_SCISSOR_TEST, true);
    gl_Scissor(rect->offset.x, rect->offset.y, (GLsizei)rect->extent.width, (GLsizei)rect->extent.height);
    r->gl.sc[0] = -1;
    if (color) {
        for (uint32_t i = 0; i < 8; i++) { gl_ColorMaski(i, GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE); r->gl.blend[i].mask = 0xF; }
    }
    if (depth) { gl_DepthMask(GL_TRUE); r->gl.depth_mask = true; }
    if (stencil) { gl_StencilMaskSeparate(GL_FRONT_AND_BACK, 0xFF); r->gl.stencil[0][3] = r->gl.stencil[1][3] = 0xFF; }
}

static void clear_color_att(GLuint fb, uint32_t i, const VkglView *v, const VkClearColorValue *c) {
    if (!v || !v->fmt) return;
    if (v->fmt->kind == 1) gl_ClearNamedFramebufferiv(fb, GL_COLOR, (GLint)i, c->int32);
    else if (v->fmt->kind == 2) gl_ClearNamedFramebufferuiv(fb, GL_COLOR, (GLint)i, c->uint32);
    else gl_ClearNamedFramebufferfv(fb, GL_COLOR, (GLint)i, c->float32);
}

static void clear_ds_att(GLuint fb, bool depth, bool stencil, const VkClearDepthStencilValue *v) {
    if (depth && stencil) gl_ClearNamedFramebufferfi(fb, GL_DEPTH_STENCIL, 0, v->depth, (GLint)v->stencil);
    else if (depth) gl_ClearNamedFramebufferfv(fb, GL_DEPTH, 0, &v->depth);
    else if (stencil) { GLint s = (GLint)v->stencil; gl_ClearNamedFramebufferiv(fb, GL_STENCIL, 0, &s); }
}

// ---- state for a draw: the pipeline's, with what it takes dynamically from the commands
static const GLenum gl_compare[8] = {GL_NEVER, GL_LESS, GL_EQUAL, GL_LEQUAL, GL_GREATER, GL_NOTEQUAL, GL_GEQUAL, GL_ALWAYS};
static const GLenum gl_stencil_op[8] = {GL_KEEP, GL_ZERO, GL_REPLACE, GL_INCR, GL_DECR, GL_INVERT, GL_INCR_WRAP, GL_DECR_WRAP};
static GLenum gl_topology(uint32_t t) {
    static const GLenum m[] = {GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN,
                               GL_LINES_ADJACENCY, GL_LINE_STRIP_ADJACENCY, GL_TRIANGLES_ADJACENCY, GL_TRIANGLE_STRIP_ADJACENCY, GL_PATCHES};
    return t < 11 ? m[t] : GL_TRIANGLES;
}
#define DYN(p, s) (((p)->dyn & VKGL_DYN_BIT(s)) != 0)

static void apply_viewport(Rs *r) {
    VkViewport v = r->vp;
    bool flip = v.height < 0;
    GLint vp[4] = {(GLint)v.x, (GLint)(flip ? v.y + v.height : v.y), (GLint)v.width, (GLint)(flip ? -v.height : v.height)};
    if (!r->gl.valid || r->gl.upper_left != flip) {
        gl_ClipControl(flip ? GL_UPPER_LEFT : GL_LOWER_LEFT, GL_ZERO_TO_ONE);
        r->gl.upper_left = flip;
    }
    if (!r->gl.valid || memcmp(vp, r->gl.vp, sizeof vp)) { gl_Viewport(vp[0], vp[1], vp[2], vp[3]); memcpy(r->gl.vp, vp, sizeof vp); }
    if (!r->gl.valid || r->gl.depth_range[0] != v.minDepth || r->gl.depth_range[1] != v.maxDepth) {
        gl_DepthRangef(v.minDepth, v.maxDepth);
        r->gl.depth_range[0] = v.minDepth, r->gl.depth_range[1] = v.maxDepth;
    }
    GLint sc[4] = {r->sc.offset.x, r->sc.offset.y, (GLint)r->sc.extent.width, (GLint)r->sc.extent.height};
    set_enable(r, E_SCISSOR, GL_SCISSOR_TEST, true);
    if (!r->gl.valid || memcmp(sc, r->gl.sc, sizeof sc)) { gl_Scissor(sc[0], sc[1], sc[2], sc[3]); memcpy(r->gl.sc, sc, sizeof sc); }
}

static void apply_raster(Rs *r, VkglPipeline *p) {
    uint32_t cull = DYN(p, VK_DYNAMIC_STATE_CULL_MODE) ? r->cull : (p->cull_on ? (p->cull == GL_FRONT ? VK_CULL_MODE_FRONT_BIT
                    : p->cull == GL_BACK ? VK_CULL_MODE_BACK_BIT : VK_CULL_MODE_FRONT_AND_BACK) : VK_CULL_MODE_NONE);
    set_enable(r, E_CULL, GL_CULL_FACE, cull != VK_CULL_MODE_NONE);
    GLenum cf = cull == VK_CULL_MODE_FRONT_BIT ? GL_FRONT : cull == VK_CULL_MODE_BACK_BIT ? GL_BACK : GL_FRONT_AND_BACK;
    if (cull && (!r->gl.valid || r->gl.cull != cf)) { gl_CullFace(cf); r->gl.cull = cf; }
    // (the winding: Vulkan's framebuffer y and GL's window y count the same rows, but their area formulas have opposite
    // signs - counter-clockwise in Vulkan is clockwise in GL. Under GL_UPPER_LEFT - Vulkan's negative viewport height,
    // which flips its framebuffer y and so the winding - ARB_clip_control keeps GL's facing as it was: the same name.)
    uint32_t ff = DYN(p, VK_DYNAMIC_STATE_FRONT_FACE) ? r->front : (p->front == GL_CCW ? VK_FRONT_FACE_COUNTER_CLOCKWISE : VK_FRONT_FACE_CLOCKWISE);
    bool ccw = ff == VK_FRONT_FACE_COUNTER_CLOCKWISE;
    GLenum gf = ccw != r->gl.upper_left ? GL_CW : GL_CCW;
    if (!r->gl.valid || r->gl.front != gf) { gl_FrontFace(gf); r->gl.front = gf; }
    bool rd = DYN(p, VK_DYNAMIC_STATE_RASTERIZER_DISCARD_ENABLE) ? r->rd : p->discard;
    set_enable(r, E_DISCARD, GL_RASTERIZER_DISCARD, rd);
    set_enable(r, E_CLAMP, GL_DEPTH_CLAMP, p->depth_clamp);
    if (!r->gl.valid || r->gl.line_mode != p->line_mode) { gl_PolygonMode(GL_FRONT_AND_BACK, p->line_mode ? GL_LINE : GL_FILL); r->gl.line_mode = p->line_mode; }
    bool dbe = DYN(p, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE) ? r->dbe : p->depth_bias_on;
    if (!r->gl.valid || !!(r->gl.enables & E_BIAS) != dbe) {
        if (dbe) gl_Enable(GL_POLYGON_OFFSET_FILL), gl_Enable(GL_POLYGON_OFFSET_LINE), gl_Enable(GL_POLYGON_OFFSET_POINT), r->gl.enables |= E_BIAS;
        else gl_Disable(GL_POLYGON_OFFSET_FILL), gl_Disable(GL_POLYGON_OFFSET_LINE), gl_Disable(GL_POLYGON_OFFSET_POINT), r->gl.enables &= ~E_BIAS;
    }
    if (dbe) {
        float k = DYN(p, VK_DYNAMIC_STATE_DEPTH_BIAS) ? r->bias[0] : p->bias_const, s = DYN(p, VK_DYNAMIC_STATE_DEPTH_BIAS) ? r->bias[2] : p->bias_slope;
        if (!r->gl.valid || r->gl.bias[0] != s || r->gl.bias[1] != k) { gl_PolygonOffset(s, k); r->gl.bias[0] = s, r->gl.bias[1] = k; }
    }
    bool pre = DYN(p, VK_DYNAMIC_STATE_PRIMITIVE_RESTART_ENABLE) ? r->pre : p->restart;
    set_enable(r, E_RESTART, GL_PRIMITIVE_RESTART_FIXED_INDEX, pre);
    set_enable(r, E_A2C, GL_SAMPLE_ALPHA_TO_COVERAGE, p->a2c);
}

static void apply_depth_stencil(Rs *r, VkglPipeline *p) {
    bool dt = DYN(p, VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE) ? r->dt : p->depth_test;
    set_enable(r, E_DEPTH, GL_DEPTH_TEST, dt);
    bool dw = DYN(p, VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE) ? r->dw : p->depth_write;
    if (!r->gl.valid || r->gl.depth_mask != dw) { gl_DepthMask(dw); r->gl.depth_mask = dw; }
    GLenum dop = DYN(p, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP) ? gl_compare[r->dop & 7] : p->depth_op;
    if (!r->gl.valid || r->gl.depth_op != dop) { gl_DepthFunc(dop); r->gl.depth_op = dop; }
    bool st = DYN(p, VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE) ? r->sten : p->stencil_test;
    set_enable(r, E_STENCIL, GL_STENCIL_TEST, st);
    if (!st) return;
    for (int f = 0; f < 2; f++) {
        uint32_t v[7];
        bool dop2 = DYN(p, VK_DYNAMIC_STATE_STENCIL_OP);
        v[0] = dop2 ? gl_compare[r->sop[f][3] & 7] : p->st[f].func;
        v[1] = DYN(p, VK_DYNAMIC_STATE_STENCIL_REFERENCE) ? r->ref[f] : p->st[f].ref;
        v[2] = DYN(p, VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK) ? r->cmask[f] : p->st[f].cmask;
        v[3] = DYN(p, VK_DYNAMIC_STATE_STENCIL_WRITE_MASK) ? r->wmask[f] : p->st[f].wmask;
        v[4] = dop2 ? gl_stencil_op[r->sop[f][0] & 7] : p->st[f].fail;
        v[5] = dop2 ? gl_stencil_op[r->sop[f][2] & 7] : p->st[f].zfail;
        v[6] = dop2 ? gl_stencil_op[r->sop[f][1] & 7] : p->st[f].pass;
        if (r->gl.valid && !memcmp(v, r->gl.stencil[f], sizeof v)) continue;
        GLenum face = f ? GL_BACK : GL_FRONT;
        gl_StencilFuncSeparate(face, v[0], (GLint)v[1], v[2]);
        gl_StencilMaskSeparate(face, v[3]);
        gl_StencilOpSeparate(face, v[4], v[5], v[6]);
        memcpy(r->gl.stencil[f], v, sizeof v);
    }
}

static void apply_blend(Rs *r, VkglPipeline *p) {
    for (uint32_t i = 0; i < 8; i++) {
        const typeof(p->blend[0]) *b = &p->blend[i];
        bool on = i < p->ncolor && b->on;
        uint8_t mask = i < p->ncolor ? b->mask : 0;
        typeof(r->gl.blend[0]) *g = &r->gl.blend[i];
        if (!r->gl.valid || g->on != on) { if (on) gl_Enablei(GL_BLEND, i); else gl_Disablei(GL_BLEND, i); g->on = on; }
        if (on && (!r->gl.valid || g->src != b->src || g->dst != b->dst || g->srca != b->srca || g->dsta != b->dsta)) {
            gl_BlendFuncSeparatei(i, b->src, b->dst, b->srca, b->dsta);
            g->src = b->src, g->dst = b->dst, g->srca = b->srca, g->dsta = b->dsta;
        }
        if (on && (!r->gl.valid || g->op != b->op || g->opa != b->opa)) { gl_BlendEquationSeparatei(i, b->op, b->opa); g->op = b->op, g->opa = b->opa; }
        if (!r->gl.valid || g->mask != mask) {
            gl_ColorMaski(i, mask & 1, (mask >> 1) & 1, (mask >> 2) & 1, (mask >> 3) & 1);
            g->mask = mask;
        }
    }
    const float *bc = DYN(p, VK_DYNAMIC_STATE_BLEND_CONSTANTS) ? r->blend_const : p->blend_const;
    if (!r->gl.valid || memcmp(bc, r->gl.blend_const, 16)) { gl_BlendColor(bc[0], bc[1], bc[2], bc[3]); memcpy(r->gl.blend_const, bc, 16); }
}

// ---- descriptors and push constants
static void bind_sets(Rs *r, int bp, VkglPipeline *p) {
    VkglPipeLayout *l = p->layout;
    for (uint32_t s = 0; s < l->nsets; s++) {
        VkglSet *set = r->set[bp][s];
        if (!set || !l->sets[s]) continue;
        const VkglSetLayout *sl = l->sets[s];
        for (uint32_t b = 0; b < sl->n; b++) {
            const VkglBinding *bd = &sl->b[b];
            for (uint32_t e = 0; e < bd->count; e++) {
                uint32_t i = bd->base + e, slot = l->slot[s][i];
                if (i >= set->layout->total) break;
                const VkglDesc *d = &set->d[i];
                switch (bd->kind) {
                case VKGL_UBO: case VKGL_SSBO:
                    if (!d->buf || !d->buf->mem || !d->buf->mem->buf) break;
                    {
                        uint64_t range = d->range == VK_WHOLE_SIZE ? d->buf->size - d->off : d->range;
                        gl_BindBufferRange(bd->kind == VKGL_UBO ? GL_UNIFORM_BUFFER : GL_SHADER_STORAGE_BUFFER, slot, d->buf->mem->buf,
                                           (GLintptr)(d->buf->off + d->off), (GLsizeiptr)range);
                    }
                    break;
                case VKGL_TEX:
                    gl_BindTextureUnit(slot, d->view ? d->view->tex : 0);
                    gl_BindSampler(slot, d->smp ? d->smp->s : 0);
                    break;
                case VKGL_IMG:
                    if (d->view && d->view->tex)
                        gl_BindImageTexture(slot, d->view->tex, 0, d->view->layers > 1 || d->view->target == GL_TEXTURE_3D, 0,
                                            GL_READ_WRITE, d->view->fmt->internal);
                    break;
                }
            }
        }
    }
}

static void bind_push(Rs *r) {
    if (!r->push_dirty && r->gl.valid) return;
    r->push_dirty = false;
#define PUSH_RING (4u << 20)
#define PUSH_SEGS 16
    if (!r->push_buf) {
        gl_CreateBuffers(1, &r->push_buf);
        gl_NamedBufferStorage(r->push_buf, PUSH_RING, NULL, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
        r->push_map = gl_MapNamedBufferRange(r->push_buf, 0, PUSH_RING, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
    }
    if (r->push_off + 256 > PUSH_RING) r->push_off = 0;
    uint32_t seg = (uint32_t)(r->push_off / (PUSH_RING / PUSH_SEGS));
    if (r->push_off % (PUSH_RING / PUSH_SEGS) == 0) {  // (a segment begins: the GPU done with its last use)
        if (r->push_seg_seq[seg] && r->push_seg_seq[seg] > vkgl_completed()) vkgl_wait(r->push_seg_seq[seg]);
        r->push_seg_seq[seg] = r->seq;
    }
    memcpy(r->push_map + r->push_off, r->push, VKGL_PUSH_SIZE);
    gl_BindBufferRange(GL_UNIFORM_BUFFER, VKGL_PUSH_SLOT, r->push_buf, (GLintptr)r->push_off, VKGL_PUSH_SIZE);
    r->push_off += 256;
}

// ---- a draw's program, vertex input and state
static GLuint vao_of(VkglPipeline *p, int ctx) {
    if (p->vao[ctx]) return p->vao[ctx];
    GLuint vao;
    gl_CreateVertexArrays(1, &vao);
    for (uint32_t i = 0; i < p->nattr; i++) {
        const VkglFmt *f = p->attr[i].fmt;
        if (!f || !f->vsize) continue;
        gl_EnableVertexArrayAttrib(vao, p->attr[i].loc);
        if (f->vint) gl_VertexArrayAttribIFormat(vao, p->attr[i].loc, f->vsize, f->vtype, p->attr[i].off);
        else gl_VertexArrayAttribFormat(vao, p->attr[i].loc, f->vsize, f->vtype, f->vnorm, p->attr[i].off);
        gl_VertexArrayAttribBinding(vao, p->attr[i].loc, p->attr[i].binding);
    }
    for (uint32_t i = 0; i < p->nbind; i++) gl_VertexArrayBindingDivisor(vao, i, p->bind[i].divisor);
    p->vao[ctx] = vao;
    return vao;
}

static bool prepare_draw(Rs *r, int ctx, bool indexed) {
    VkglPipeline *p = r->pipe[0];
    if (!p || !p->prog) return false;
    if (!r->gl.valid || r->gl.prog != p->prog) { gl_UseProgram(p->prog); r->gl.prog = p->prog; }
    GLuint vao = vao_of(p, ctx);
    if (!r->gl.valid || r->gl.vao != vao) { gl_BindVertexArray(vao); r->gl.vao = vao; }
    for (uint32_t i = 0; i < p->nbind; i++) {  // (GL binding i: the pipeline's i-th; nothing bound there: zeros)
        uint32_t b = p->bind[i].binding;
        if (b < VKGL_MAX_VB && r->vb[b].buf && r->vb[b].buf->mem && r->vb[b].buf->mem->buf)
            gl_VertexArrayVertexBuffer(vao, i, r->vb[b].buf->mem->buf, (GLintptr)(r->vb[b].buf->off + r->vb[b].off), (GLsizei)p->bind[i].stride);
        else {
            if (!r->zero_buf) {
                static const uint8_t zero[256];
                gl_CreateBuffers(1, &r->zero_buf);
                gl_NamedBufferStorage(r->zero_buf, sizeof zero, zero, 0);
            }
            gl_VertexArrayVertexBuffer(vao, i, r->zero_buf, 0, 0);
        }
    }
    if (indexed && r->ib && r->ib->mem) gl_VertexArrayElementBuffer(vao, r->ib->mem->buf);
    uint32_t clip = (1u << p->clip) - 1;  // (GL clips only by the distances enabled; Vulkan by those written)
    for (uint32_t i = 0; i < 8; i++)
        if (!r->gl.valid || ((r->gl.clip_mask ^ clip) >> i & 1)) {
            if (clip >> i & 1) gl_Enable(GL_CLIP_DISTANCE0 + i); else gl_Disable(GL_CLIP_DISTANCE0 + i);
        }
    r->gl.clip_mask = clip;
    apply_viewport(r);
    apply_raster(r, p);
    apply_depth_stencil(r, p);
    apply_blend(r, p);
    bind_sets(r, 0, p);
    bind_push(r);
    r->gl.valid = true;
    return true;
}

// ---- transfers
static void unpack_rows(const VkBufferImageCopy *c, const VkglFmt *f) {
    gl_PixelStorei(GL_UNPACK_ROW_LENGTH, (GLint)c->bufferRowLength);
    gl_PixelStorei(GL_UNPACK_IMAGE_HEIGHT, (GLint)c->bufferImageHeight);
    if (f->bw > 1) {
        gl_PixelStorei(GL_UNPACK_COMPRESSED_BLOCK_WIDTH, f->bw);
        gl_PixelStorei(GL_UNPACK_COMPRESSED_BLOCK_HEIGHT, f->bh);
        gl_PixelStorei(GL_UNPACK_COMPRESSED_BLOCK_DEPTH, 1);
        gl_PixelStorei(GL_UNPACK_COMPRESSED_BLOCK_SIZE, f->bpb);
    }
}

static void buf_to_img(VkglBuffer *b, VkglImage *im, const VkBufferImageCopy *c) {
    const VkglFmt *f = im->fmt;
    if (!b->mem || !b->mem->buf || !f) return;
    gl_BindBuffer(GL_PIXEL_UNPACK_BUFFER, b->mem->buf);
    unpack_rows(c, f);
    const void *off = (const void *)(uintptr_t)(b->off + c->bufferOffset);
    uint32_t w = c->imageExtent.width, h = c->imageExtent.height, d = c->imageExtent.depth, lv = c->imageSubresource.mipLevel;
    int32_t x = c->imageOffset.x, y = c->imageOffset.y, z = c->imageOffset.z;
    uint32_t layers = c->imageSubresource.layerCount == VK_REMAINING_ARRAY_LAYERS ? im->layers - c->imageSubresource.baseArrayLayer
                                                                                    : c->imageSubresource.layerCount;
    if (im->target != GL_TEXTURE_3D) z = (int32_t)c->imageSubresource.baseArrayLayer, d = layers;
    GLenum fmt = f->format, type = f->type;
    if (f->kind == 5 && c->imageSubresource.aspectMask == VK_IMAGE_ASPECT_STENCIL_BIT) fmt = GL_STENCIL_INDEX, type = GL_UNSIGNED_BYTE;
    if (f->bw > 1) {
        uint32_t bx = (w + f->bw - 1) / f->bw, by = (h + f->bh - 1) / f->bh;
        uint32_t rows = c->bufferImageHeight ? (c->bufferImageHeight + f->bh - 1) / f->bh : by;
        uint32_t row = c->bufferRowLength ? (c->bufferRowLength + f->bw - 1) / f->bw : bx;
        GLsizei size = (GLsizei)(((uint64_t)rows * (d - 1) + by - 1) * row * f->bpb + (uint64_t)bx * f->bpb);
        if (im->target == GL_TEXTURE_2D) gl_CompressedTextureSubImage2D(im->tex, (GLint)lv, x, y, (GLsizei)w, (GLsizei)h, f->internal, size, off);
        else gl_CompressedTextureSubImage3D(im->tex, (GLint)lv, x, y, z, (GLsizei)w, (GLsizei)h, (GLsizei)d, f->internal, size, off);
    } else if (im->target == GL_TEXTURE_1D) {
        gl_TextureSubImage1D(im->tex, (GLint)lv, x, (GLsizei)w, fmt, type, off);
    } else if (im->target == GL_TEXTURE_1D_ARRAY) {
        gl_TextureSubImage2D(im->tex, (GLint)lv, x, z, (GLsizei)w, (GLsizei)d, fmt, type, off);
    } else if (im->target == GL_TEXTURE_2D) {
        gl_TextureSubImage2D(im->tex, (GLint)lv, x, y, (GLsizei)w, (GLsizei)h, fmt, type, off);
    } else {
        gl_TextureSubImage3D(im->tex, (GLint)lv, x, y, z, (GLsizei)w, (GLsizei)h, (GLsizei)d, fmt, type, off);
    }
    gl_BindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
}

static void img_to_buf(VkglImage *im, VkglBuffer *b, const VkBufferImageCopy *c) {
    const VkglFmt *f = im->fmt;
    if (!b->mem || !b->mem->buf || !f) return;
    gl_BindBuffer(GL_PIXEL_PACK_BUFFER, b->mem->buf);
    gl_PixelStorei(GL_PACK_ROW_LENGTH, (GLint)c->bufferRowLength);
    gl_PixelStorei(GL_PACK_IMAGE_HEIGHT, (GLint)c->bufferImageHeight);
    uint32_t w = c->imageExtent.width, h = c->imageExtent.height, d = c->imageExtent.depth;
    int32_t z = c->imageOffset.z;
    if (im->target != GL_TEXTURE_3D) z = (int32_t)c->imageSubresource.baseArrayLayer, d = c->imageSubresource.layerCount;
    GLenum fmt = f->format, type = f->type;
    if (f->kind == 5) {  // (one aspect: depth as floats, stencil as bytes)
        if (c->imageSubresource.aspectMask == VK_IMAGE_ASPECT_STENCIL_BIT) fmt = GL_STENCIL_INDEX, type = GL_UNSIGNED_BYTE;
        else fmt = GL_DEPTH_COMPONENT, type = GL_FLOAT;
    }
    uint64_t room = b->mem->size - (b->off + c->bufferOffset);
    void *off = (void *)(uintptr_t)(b->off + c->bufferOffset);
    if (f->bw > 1) gl_GetCompressedTextureSubImage(im->tex, (GLint)c->imageSubresource.mipLevel, c->imageOffset.x, c->imageOffset.y, z,
                                                   (GLsizei)w, (GLsizei)h, (GLsizei)d, (GLsizei)room, off);
    else gl_GetTextureSubImage(im->tex, (GLint)c->imageSubresource.mipLevel, c->imageOffset.x, c->imageOffset.y, z, (GLsizei)w,
                               (GLsizei)h, (GLsizei)d, fmt, type, (GLsizei)room, off);
    gl_BindBuffer(GL_PIXEL_PACK_BUFFER, 0);
}

static GLenum copy_target(const VkglImage *im) { return im->target; }

static void attach_for_blit(GLuint fb, VkglImage *im, uint32_t level, uint32_t layer, bool read) {
    GLenum at = im->fmt->kind == 5 ? GL_DEPTH_STENCIL_ATTACHMENT : im->fmt->kind == 3 ? GL_DEPTH_ATTACHMENT
              : im->fmt->kind == 4 ? GL_STENCIL_ATTACHMENT : GL_COLOR_ATTACHMENT0;
    if (im->target == GL_TEXTURE_2D || im->target == GL_TEXTURE_2D_MULTISAMPLE || im->target == GL_TEXTURE_1D)
        gl_NamedFramebufferTexture(fb, at, im->tex, (GLint)level);
    else gl_NamedFramebufferTextureLayer(fb, at, im->tex, (GLint)level, (GLint)layer);
    if (at == GL_COLOR_ATTACHMENT0) {
        if (read) gl_NamedFramebufferReadBuffer(fb, GL_COLOR_ATTACHMENT0);
        else { GLenum b = GL_COLOR_ATTACHMENT0; gl_NamedFramebufferDrawBuffers(fb, 1, &b); }
    }
}

static void blit(Rs *r, VkglImage *src, VkglImage *dst, uint32_t sl, uint32_t slayer, uint32_t dl, uint32_t dlayer,
                 const VkOffset3D so[2], const VkOffset3D dof[2], GLenum filter) {
    if (!r->tmp_fb[0]) gl_CreateFramebuffers(2, r->tmp_fb);
    attach_for_blit(r->tmp_fb[0], src, sl, slayer, true);
    attach_for_blit(r->tmp_fb[1], dst, dl, dlayer, false);
    GLbitfield mask = src->fmt->kind >= 3 ? (src->fmt->kind != 4 ? GL_DEPTH_BUFFER_BIT : 0) | (src->fmt->kind >= 4 ? GL_STENCIL_BUFFER_BIT : 0)
                                          : GL_COLOR_BUFFER_BIT;
    if (mask != GL_COLOR_BUFFER_BIT) filter = GL_NEAREST;
    set_enable(r, E_SCISSOR, GL_SCISSOR_TEST, false);
    gl_BlitNamedFramebuffer(r->tmp_fb[0], r->tmp_fb[1], so[0].x, so[0].y, so[1].x, so[1].y, dof[0].x, dof[0].y, dof[1].x, dof[1].y, mask, filter);
}

static void clear_image(VkglImage *im, const VkImageSubresourceRange *rg, const VkClearValue *v, bool ds) {
    uint32_t nl = rg->levelCount == VK_REMAINING_MIP_LEVELS ? im->levels - rg->baseMipLevel : rg->levelCount;
    uint32_t na = rg->layerCount == VK_REMAINING_ARRAY_LAYERS ? im->layers - rg->baseArrayLayer : rg->layerCount;
    for (uint32_t l = rg->baseMipLevel; l < rg->baseMipLevel + nl; l++) {
        uint32_t w = im->w >> l ? im->w >> l : 1, h = im->h >> l ? im->h >> l : 1, d = im->d >> l ? im->d >> l : 1;
        GLint z = im->target == GL_TEXTURE_3D ? 0 : (GLint)rg->baseArrayLayer;
        GLsizei depth = im->target == GL_TEXTURE_3D ? (GLsizei)d : (GLsizei)na;
        if (im->target == GL_TEXTURE_1D_ARRAY) h = na, depth = 1, z = 0;
        if (ds) {
            if (im->fmt->kind == 5) {
                struct { float d; uint32_t s; } p = {v->depthStencil.depth, v->depthStencil.stencil};
                gl_ClearTexSubImage(im->tex, (GLint)l, 0, 0, z, (GLsizei)w, (GLsizei)h, depth, GL_DEPTH_STENCIL, GL_FLOAT_32_UNSIGNED_INT_24_8_REV, &p);
            } else if (im->fmt->kind == 3) {
                gl_ClearTexSubImage(im->tex, (GLint)l, 0, 0, z, (GLsizei)w, (GLsizei)h, depth, GL_DEPTH_COMPONENT, GL_FLOAT, &v->depthStencil.depth);
            } else {
                uint8_t s = (uint8_t)v->depthStencil.stencil;
                gl_ClearTexSubImage(im->tex, (GLint)l, 0, 0, z, (GLsizei)w, (GLsizei)h, depth, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, &s);
            }
        } else if (im->fmt->kind == 1) {
            gl_ClearTexSubImage(im->tex, (GLint)l, 0, 0, z, (GLsizei)w, (GLsizei)h, depth, GL_RGBA_INTEGER, GL_INT, v->color.int32);
        } else if (im->fmt->kind == 2) {
            gl_ClearTexSubImage(im->tex, (GLint)l, 0, 0, z, (GLsizei)w, (GLsizei)h, depth, GL_RGBA_INTEGER, GL_UNSIGNED_INT, v->color.uint32);
        } else {
            gl_ClearTexSubImage(im->tex, (GLint)l, 0, 0, z, (GLsizei)w, (GLsizei)h, depth, GL_RGBA, GL_FLOAT, v->color.float32);
        }
    }
}

static GLuint query_gl(VkglQueryPool *p, uint32_t q, int ctx) {
    if (!p->gl[ctx]) p->gl[ctx] = calloc(p->count, sizeof(GLuint));
    if (!p->gl[ctx][q]) gl_CreateQueries(p->type == VK_QUERY_TYPE_TIMESTAMP ? GL_TIMESTAMP : GL_SAMPLES_PASSED, 1, &p->gl[ctx][q]);
    return p->gl[ctx][q];
}

// ================================================================== replay
void vkgl_replay(VkglCmdBuf *cb, uint64_t seq) {
    VkglCtx *ctx = vkgl_sticky();
    if (!ctx) return;
    int ci = ctx->id;
    Rs *r = &rs_all[ci];
    r->seq = seq;
    if (!r->gl.valid && !r->gl.prog) {  // (first use of this context: Vulkan's conventions)
        gl_Enable(GL_FRAMEBUFFER_SRGB);
        gl_Enable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
        gl_Enable(GL_PROGRAM_POINT_SIZE);
        gl_ProvokingVertex(GL_FIRST_VERTEX_CONVENTION);
        gl_PixelStorei(GL_UNPACK_ALIGNMENT, 1);
        gl_PixelStorei(GL_PACK_ALIGNMENT, 1);
    }
    for (size_t pos = 0; pos < cb->len;) {
        Cmd *c = (Cmd *)(cb->data + pos);
        void *x = c + 1;
        pos += c->size;
        switch (c->op) {
        case C_BIND_PIPE: r->pipe[c->pipe.bp] = c->pipe.p; break;  // (its static state applied at the draw)
        case C_VIEWPORT: r->vp = c->vp; break;
        case C_SCISSOR: r->sc = c->sc; break;
        case C_DEPTH_BIAS: memcpy(r->bias, c->f, 12); break;
        case C_BLEND_CONST: memcpy(r->blend_const, c->f, 16); break;
        case C_ST_CMASK: case C_ST_WMASK: case C_ST_REF: {
            uint32_t *t = c->op == C_ST_CMASK ? r->cmask : c->op == C_ST_WMASK ? r->wmask : r->ref;
            if (c->st.face & VK_STENCIL_FACE_FRONT_BIT) t[0] = c->st.v;
            if (c->st.face & VK_STENCIL_FACE_BACK_BIT) t[1] = c->st.v;
            break;
        }
        case C_BIND_SETS: {
            void **sets = x;
            for (uint32_t i = 0; i < c->sets.n && c->sets.first + i < VKGL_MAX_SETS; i++) r->set[c->sets.bp][c->sets.first + i] = sets[i];
            break;
        }
        case C_BIND_IB: r->ib = c->ib.buf, r->ib_off = c->ib.off, r->ib_type = c->ib.type; break;
        case C_BIND_VB: {
            uint64_t *v = x;
            for (uint32_t i = 0; i < c->vb.n && c->vb.first + i < VKGL_MAX_VB; i++)
                r->vb[c->vb.first + i].buf = (VkglBuffer *)(uintptr_t)v[i * 2], r->vb[c->vb.first + i].off = v[i * 2 + 1];
            break;
        }
        case C_DRAW: case C_DRAW_IDX: {
            if (!prepare_draw(r, ci, c->op == C_DRAW_IDX)) break;
            VkglPipeline *p = r->pipe[0];
            GLenum mode = DYN(p, VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY) ? gl_topology(r->topo) : p->mode;
            if (p->base_instance_loc >= 0) gl_ProgramUniform1i(p->prog, p->base_instance_loc, (GLint)c->draw.d);
            if (c->op == C_DRAW) {
                gl_DrawArraysInstancedBaseInstance(mode, (GLint)c->draw.c, (GLsizei)c->draw.a, (GLsizei)c->draw.b, c->draw.d);
            } else if (r->ib) {
                uint32_t isz = r->ib_type == VK_INDEX_TYPE_UINT16 ? 2 : r->ib_type == VK_INDEX_TYPE_UINT8_EXT ? 1 : 4;
                GLenum it = isz == 2 ? GL_UNSIGNED_SHORT : isz == 1 ? GL_UNSIGNED_BYTE : GL_UNSIGNED_INT;
                gl_DrawElementsInstancedBaseVertexBaseInstance(mode, (GLsizei)c->draw.a, it,
                                                              (const void *)(uintptr_t)(r->ib->off + r->ib_off + (uint64_t)c->draw.c * isz),
                                                              (GLsizei)c->draw.b, c->draw.off, c->draw.d);
            }
            break;
        }
        case C_DISPATCH: {
            VkglPipeline *p = r->pipe[1];
            if (!p || !p->prog) break;
            if (!r->gl.valid || r->gl.prog != p->prog) { gl_UseProgram(p->prog); r->gl.prog = p->prog; }
            bind_sets(r, 1, p);
            r->push_dirty = true;
            bind_push(r);
            gl_DispatchCompute(c->draw.a, c->draw.b, c->draw.c);
            break;
        }
        case C_COPY_BUF: {
            VkglBuffer *s = c->copy.src, *d = c->copy.dst;
            const VkBufferCopy *rg = x;
            if (!s->mem || !d->mem) break;
            for (uint32_t i = 0; i < c->copy.n; i++)
                gl_CopyNamedBufferSubData(s->mem->buf, d->mem->buf, (GLintptr)(s->off + rg[i].srcOffset), (GLintptr)(d->off + rg[i].dstOffset),
                                          (GLsizeiptr)rg[i].size);
            break;
        }
        case C_COPY_IMG: {
            VkglImage *s = c->copy.src, *d = c->copy.dst;
            const VkImageCopy *rg = x;
            for (uint32_t i = 0; i < c->copy.n; i++) {
                const VkImageCopy *k = &rg[i];
                bool s3 = s->target == GL_TEXTURE_3D, d3 = d->target == GL_TEXTURE_3D;
                GLint sz = s3 ? k->srcOffset.z : (GLint)k->srcSubresource.baseArrayLayer;
                GLint dz = d3 ? k->dstOffset.z : (GLint)k->dstSubresource.baseArrayLayer;
                GLsizei depth = s3 ? (GLsizei)k->extent.depth : (GLsizei)k->srcSubresource.layerCount;
                gl_CopyImageSubData(s->tex, copy_target(s), (GLint)k->srcSubresource.mipLevel, k->srcOffset.x, k->srcOffset.y, sz,
                                    d->tex, copy_target(d), (GLint)k->dstSubresource.mipLevel, k->dstOffset.x, k->dstOffset.y, dz,
                                    (GLsizei)k->extent.width, (GLsizei)k->extent.height, depth);
            }
            break;
        }
        case C_BLIT: case C_RESOLVE: {
            VkglImage *s = c->copy.src, *d = c->copy.dst;
            if (c->op == C_BLIT) {
                const VkImageBlit *rg = x;
                for (uint32_t i = 0; i < c->copy.n; i++)
                    for (uint32_t l = 0; l < rg[i].srcSubresource.layerCount; l++)
                        blit(r, s, d, rg[i].srcSubresource.mipLevel, rg[i].srcSubresource.baseArrayLayer + l, rg[i].dstSubresource.mipLevel,
                             rg[i].dstSubresource.baseArrayLayer + l, rg[i].srcOffsets, rg[i].dstOffsets,
                             c->copy.filter == VK_FILTER_LINEAR ? GL_LINEAR : GL_NEAREST);
            } else {
                const VkImageResolve *rg = x;
                for (uint32_t i = 0; i < c->copy.n; i++) {
                    VkOffset3D so[2] = {rg[i].srcOffset, {rg[i].srcOffset.x + (int32_t)rg[i].extent.width, rg[i].srcOffset.y + (int32_t)rg[i].extent.height, 1}};
                    VkOffset3D dof[2] = {rg[i].dstOffset, {rg[i].dstOffset.x + (int32_t)rg[i].extent.width, rg[i].dstOffset.y + (int32_t)rg[i].extent.height, 1}};
                    blit(r, s, d, 0, rg[i].srcSubresource.baseArrayLayer, rg[i].dstSubresource.mipLevel, rg[i].dstSubresource.baseArrayLayer,
                         so, dof, GL_NEAREST);
                }
            }
            break;
        }
        case C_BUF_TO_IMG: {
            const VkBufferImageCopy *rg = x;
            for (uint32_t i = 0; i < c->copy.n; i++) buf_to_img(c->copy.src, c->copy.dst, &rg[i]);
            break;
        }
        case C_IMG_TO_BUF: {
            const VkBufferImageCopy *rg = x;
            for (uint32_t i = 0; i < c->copy.n; i++) img_to_buf(c->copy.src, c->copy.dst, &rg[i]);
            gl_MemoryBarrier(GL_CLIENT_MAPPED_BUFFER_BARRIER_BIT | GL_PIXEL_BUFFER_BARRIER_BIT);
            break;
        }
        case C_FILL: {
            VkglBuffer *b = c->fill.buf;
            if (!b->mem) break;
            uint64_t size = c->fill.size == VK_WHOLE_SIZE ? (b->size - c->fill.off) & ~3ull : c->fill.size;
            gl_ClearNamedBufferSubData(b->mem->buf, GL_R32UI, (GLintptr)(b->off + c->fill.off), (GLsizeiptr)size, GL_RED_INTEGER,
                                       GL_UNSIGNED_INT, &c->fill.data);
            break;
        }
        case C_CLEAR_COLOR: case C_CLEAR_DS: {
            const VkImageSubresourceRange *rg = x;
            for (uint32_t i = 0; i < c->clear.n; i++) clear_image(c->clear.img, &rg[i], &c->clear.v, c->op == C_CLEAR_DS);
            break;
        }
        case C_CLEAR_ATT: {
            if (!r->in_rendering) break;
            const VkClearAttachment *a = x;
            const VkClearRect *rc = (const VkClearRect *)(a + c->catt.na);
            for (uint32_t k = 0; k < c->catt.nr; k++) {
                bool color = false, depth = false, stencil = false;
                for (uint32_t i = 0; i < c->catt.na; i++) {
                    color |= (a[i].aspectMask & VK_IMAGE_ASPECT_COLOR_BIT) != 0;
                    depth |= (a[i].aspectMask & VK_IMAGE_ASPECT_DEPTH_BIT) != 0;
                    stencil |= (a[i].aspectMask & VK_IMAGE_ASPECT_STENCIL_BIT) != 0;
                }
                clear_prepare(r, &rc[k].rect, color, depth, stencil);
                for (uint32_t i = 0; i < c->catt.na; i++) {
                    if (a[i].aspectMask & VK_IMAGE_ASPECT_COLOR_BIT) {
                        extern VkglView *vkgl_rendering_color(void *rs, uint32_t i);
                        clear_color_att(r->fbo, a[i].colorAttachment, vkgl_rendering_color(r, a[i].colorAttachment), &a[i].clearValue.color);
                    } else {
                        clear_ds_att(r->fbo, (a[i].aspectMask & VK_IMAGE_ASPECT_DEPTH_BIT) != 0, (a[i].aspectMask & VK_IMAGE_ASPECT_STENCIL_BIT) != 0,
                                     &a[i].clearValue.depthStencil);
                    }
                }
            }
            break;
        }
        case C_BARRIER: gl_MemoryBarrier(GL_ALL_BARRIER_BITS); break;
        case C_RESET_Q: {
            VkglQueryPool *p = c->q.pool;
            for (uint32_t i = 0; i < c->q.n && c->q.q + i < p->count; i++) p->seq[c->q.q + i] = 0;
            break;
        }
        case C_BEGIN_Q: gl_BeginQuery(GL_SAMPLES_PASSED, query_gl(c->q.pool, c->q.q, ci)); break;
        case C_END_Q: case C_TIMESTAMP: {
            VkglQueryPool *p = c->q.pool;
            GLuint q = query_gl(p, c->q.q, ci);
            if (c->op == C_END_Q) gl_EndQuery(GL_SAMPLES_PASSED);
            else gl_QueryCounter(q, GL_TIMESTAMP);
            gl_GetQueryBufferObjectui64v(q, p->buf, GL_QUERY_RESULT, (GLintptr)c->q.q * 8);
            p->seq[c->q.q] = seq;
            break;
        }
        case C_PUSH:
            if (c->push.off + c->push.n <= VKGL_PUSH_SIZE) memcpy(r->push + c->push.off, x, c->push.n);
            r->push_dirty = true;
            break;
        case C_BEGIN_RENDERING: {
            Att *a = x;
            uint32_t nc = c->ren.ncolor < 8 ? c->ren.ncolor : 8;
            extern void vkgl_rendering_set(void *rs, Att *a, uint32_t n);
            vkgl_rendering_set(r, a, nc);
            GLuint fb = framebuffer(r, a, nc, c->ren.layers > 1);
            bind_fbo(r, fb);
            r->fbo = fb;
            r->in_rendering = true;
            bool cleared = false;
            for (uint32_t i = 0; i < nc; i++)
                if (a[i].view && a[i].load == VK_ATTACHMENT_LOAD_OP_CLEAR) {
                    if (!cleared) clear_prepare(r, &c->ren.area, true, true, true), cleared = true;
                    clear_color_att(fb, i, a[i].view, &a[i].clear.color);
                }
            Att *d = &a[c->ren.ncolor], *s = &a[c->ren.ncolor + 1];
            bool cd = d->view && d->load == VK_ATTACHMENT_LOAD_OP_CLEAR, cs = s->view && s->load == VK_ATTACHMENT_LOAD_OP_CLEAR;
            if (cd || cs) {
                if (!cleared) clear_prepare(r, &c->ren.area, true, true, true);
                VkClearDepthStencilValue v = {cd ? d->clear.depthStencil.depth : 0, cs ? s->clear.depthStencil.stencil : 0};
                clear_ds_att(fb, cd, cs, &v);
            }
            break;
        }
        case C_END_RENDERING: r->in_rendering = false; break;
        case C_CULL: r->cull = c->u[0]; break;
        case C_FRONT: r->front = c->u[0]; break;
        case C_TOPO: r->topo = c->u[0]; break;
        case C_DT: r->dt = c->u[0]; break;
        case C_DW: r->dw = c->u[0]; break;
        case C_DOP: r->dop = c->u[0]; break;
        case C_STEN: r->sten = c->u[0]; break;
        case C_DBE: r->dbe = c->u[0]; break;
        case C_PRE: r->pre = c->u[0]; break;
        case C_RD: r->rd = c->u[0]; break;
        case C_SOP:
            for (int f = 0; f < 2; f++)
                if (c->draw.a & (f ? VK_STENCIL_FACE_BACK_BIT : VK_STENCIL_FACE_FRONT_BIT)) {
                    r->sop[f][0] = c->draw.b, r->sop[f][1] = c->draw.c, r->sop[f][2] = c->draw.d, r->sop[f][3] = c->draw.e;
                }
            break;
        }
    }
}

// The color views of the rendering in progress (vkCmdClearAttachments needs their kinds)
static __thread Att t_ren[8];
static __thread uint32_t t_nren;
void vkgl_rendering_set(void *rs, Att *a, uint32_t n) { (void)rs; memcpy(t_ren, a, n * sizeof *a); t_nren = n; }
VkglView *vkgl_rendering_color(void *rs, uint32_t i) { (void)rs; return i < t_nren ? t_ren[i].view : NULL; }

// ================================================================== function table
PFN_vkVoidFunction vkgl_cmd_proc(const char *name) {
    static const struct { const char *n; PFN_vkVoidFunction f; } tab[] = {
#define E(x) {"vk" #x, (PFN_vkVoidFunction)gl_##x},
#define E2(x, y) {"vk" #x, (PFN_vkVoidFunction)gl_##y},
        E(CreateCommandPool) E(DestroyCommandPool) E(ResetCommandPool) E(AllocateCommandBuffers) E(FreeCommandBuffers)
        E(BeginCommandBuffer) E(EndCommandBuffer) E(ResetCommandBuffer) E(CmdBindPipeline) E(CmdSetViewport) E(CmdSetScissor)
        E(CmdSetDepthBias) E(CmdSetBlendConstants) E(CmdSetStencilCompareMask) E(CmdSetStencilWriteMask)
        E(CmdSetStencilReference) E(CmdBindDescriptorSets) E(CmdBindIndexBuffer) E(CmdBindVertexBuffers) E(CmdDraw)
        E(CmdDrawIndexed) E(CmdDispatch) E(CmdCopyBuffer) E(CmdCopyImage) E(CmdBlitImage) E(CmdResolveImage)
        E(CmdCopyBufferToImage) E(CmdCopyImageToBuffer) E(CmdFillBuffer) E(CmdClearColorImage) E(CmdClearDepthStencilImage)
        E(CmdClearAttachments) E(CmdPipelineBarrier) E(CmdPipelineBarrier2) E2(CmdPipelineBarrier2KHR, CmdPipelineBarrier2)
        E(CmdBeginQuery) E(CmdEndQuery) E(CmdResetQueryPool) E(CmdWriteTimestamp) E(CmdWriteTimestamp2)
        E2(CmdWriteTimestamp2KHR, CmdWriteTimestamp2) E(CmdPushConstants) E(CmdBeginRendering)
        E2(CmdBeginRenderingKHR, CmdBeginRendering) E(CmdEndRendering) E2(CmdEndRenderingKHR, CmdEndRendering)
        E(CmdBeginRenderPass) E(CmdEndRenderPass) E(CmdSetCullMode) E(CmdSetFrontFace) E(CmdSetPrimitiveTopology)
        E(CmdSetDepthTestEnable) E(CmdSetDepthWriteEnable) E(CmdSetDepthCompareOp) E(CmdSetStencilTestEnable)
        E(CmdSetStencilOp) E(CmdSetDepthBiasEnable) E(CmdSetPrimitiveRestartEnable) E(CmdSetRasterizerDiscardEnable)
#undef E
#undef E2
    };
    for (size_t i = 0; i < sizeof tab / sizeof *tab; i++)
        if (!strcmp(tab[i].n, name)) return tab[i].f;
    return NULL;
}
