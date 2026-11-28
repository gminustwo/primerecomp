// Vulkan 1.1 / 1.2 drivers: the parts of Vulkan 1.2 and 1.3 the backend is written against, done another way where the
// device lacks them (issue #125: GPUs whose last drivers stop at Vulkan 1.2, such as the GTX 600 / 700 series and
// AMD's Radeon HD 7000 to R9 300; phones at Vulkan 1.1). Each part is used as it is wherever the device has it, in
// core or as its KHR / EXT extension, so a Vulkan 1.3 device runs exactly as before:
//  - dynamic rendering -> a render pass (cached by attachment formats, load / store ops and layouts) and a framebuffer
//    (cached by its views and size; dropped with any of its views). Pipelines are made against a compatible render
//    pass (vk_compat_create_graphics_pipelines).
//  - synchronization2 -> the original vkCmdPipelineBarrier / vkQueueSubmit / vkCmdWriteTimestamp.
//  - timeline semaphore -> a fence per submission: the submission number the timeline would hold is the newest one
//    whose fence, and every older one's, has signaled.
//  - extended dynamic state 1 and 2 -> no-ops here: exec.c bakes that state into the pipeline instead (DynKey).
// LARECOMP_VK_API=1.1|1.2 (device.c) uses the device at that version and LARECOMP_VK_COMPAT=all|rendering,sync2,eds,
// timeline turns parts off, so these paths can be tried on a Vulkan 1.3 GPU.
#define VK_COMPAT_IMPL
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#include "vk.h"

VkFns g_vkf;

// ================================================================== synchronization2 -> the original calls
static VkPipelineStageFlags stage1(VkPipelineStageFlags2 s, bool src) {
    // (the stages both have keep their bits; the new ones map to the stage that holds them)
    VkPipelineStageFlags r = (VkPipelineStageFlags)(s & 0xFFFFFFFFull);
    if (s & (VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_RESOLVE_BIT | VK_PIPELINE_STAGE_2_BLIT_BIT |
             VK_PIPELINE_STAGE_2_CLEAR_BIT))
        r |= VK_PIPELINE_STAGE_TRANSFER_BIT;
    if (s & (VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT))
        r |= VK_PIPELINE_STAGE_VERTEX_INPUT_BIT;
    if (s & VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT)
        r |= VK_PIPELINE_STAGE_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_GEOMETRY_SHADER_BIT;
    if (!r) r = src ? VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT : VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    return r;
}

static VkAccessFlags access1(VkAccessFlags2 a) {
    VkAccessFlags r = (VkAccessFlags)(a & 0xFFFFFFFFull);
    if (a & (VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_READ_BIT)) r |= VK_ACCESS_SHADER_READ_BIT;
    if (a & VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT) r |= VK_ACCESS_SHADER_WRITE_BIT;
    return r;
}

#define MAXB 16
static void VKAPI_CALL emu_barrier2(VkCommandBuffer cb, const VkDependencyInfo *di) {
    VkPipelineStageFlags src = 0, dst = 0;
    VkMemoryBarrier mb[MAXB];
    VkBufferMemoryBarrier bb[MAXB];
    VkImageMemoryBarrier ib[MAXB];
    uint32_t nm = di->memoryBarrierCount < MAXB ? di->memoryBarrierCount : MAXB;
    uint32_t nb = di->bufferMemoryBarrierCount < MAXB ? di->bufferMemoryBarrierCount : MAXB;
    uint32_t ni = di->imageMemoryBarrierCount < MAXB ? di->imageMemoryBarrierCount : MAXB;
    for (uint32_t i = 0; i < nm; i++) {
        const VkMemoryBarrier2 *m = &di->pMemoryBarriers[i];
        src |= stage1(m->srcStageMask, true), dst |= stage1(m->dstStageMask, false);
        mb[i] = (VkMemoryBarrier){.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER, .srcAccessMask = access1(m->srcAccessMask),
                                  .dstAccessMask = access1(m->dstAccessMask)};
    }
    for (uint32_t i = 0; i < nb; i++) {
        const VkBufferMemoryBarrier2 *b = &di->pBufferMemoryBarriers[i];
        src |= stage1(b->srcStageMask, true), dst |= stage1(b->dstStageMask, false);
        bb[i] = (VkBufferMemoryBarrier){.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER, .srcAccessMask = access1(b->srcAccessMask),
                                        .dstAccessMask = access1(b->dstAccessMask), .srcQueueFamilyIndex = b->srcQueueFamilyIndex,
                                        .dstQueueFamilyIndex = b->dstQueueFamilyIndex, .buffer = b->buffer, .offset = b->offset,
                                        .size = b->size};
    }
    for (uint32_t i = 0; i < ni; i++) {
        const VkImageMemoryBarrier2 *m = &di->pImageMemoryBarriers[i];
        src |= stage1(m->srcStageMask, true), dst |= stage1(m->dstStageMask, false);
        ib[i] = (VkImageMemoryBarrier){.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER, .srcAccessMask = access1(m->srcAccessMask),
                                       .dstAccessMask = access1(m->dstAccessMask), .oldLayout = m->oldLayout,
                                       .newLayout = m->newLayout, .srcQueueFamilyIndex = m->srcQueueFamilyIndex,
                                       .dstQueueFamilyIndex = m->dstQueueFamilyIndex, .image = m->image,
                                       .subresourceRange = m->subresourceRange};
    }
    if (!src) src = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
    if (!dst) dst = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    vkCmdPipelineBarrier(cb, src, dst, di->dependencyFlags, nm, mb, nb, bb, ni, ib);
}

static void VKAPI_CALL emu_timestamp2(VkCommandBuffer cb, VkPipelineStageFlags2 stage, VkQueryPool pool, uint32_t q) {
    vkCmdWriteTimestamp(cb, stage ? VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT : VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, pool, q);
}

// ================================================================== the timeline as a fence per submission
// Pending submissions, oldest first. A waiter holds a reference while it waits outside the lock; a retired fence goes
// back to the free list once nobody holds it.
typedef struct Ft { uint64_t seq; VkFence fence; int refs; bool retired; struct Ft *next; } Ft;
static pthread_mutex_t ft_lock = PTHREAD_MUTEX_INITIALIZER;
static Ft *ft_head, *ft_tail;
static VkFence ft_free[64];
static int ft_nfree;
static uint64_t ft_done;  // the timeline's value: every submission up to it has finished

static VkFence ft_fence(void) {  // (ft_lock held)
    if (ft_nfree) return ft_free[--ft_nfree];
    VkFenceCreateInfo fi = {.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    VkFence f;
    VK_CHECK(vkCreateFence(g_vk.dev, &fi, NULL, &f));
    return f;
}

static void ft_release(Ft *e) {  // (ft_lock held) retired and not waited on: its fence reused
    if (!e->retired || e->refs) return;
    if (ft_nfree < 64 && vkResetFences(g_vk.dev, 1, &e->fence) == VK_SUCCESS) ft_free[ft_nfree++] = e->fence;
    else vkDestroyFence(g_vk.dev, e->fence, NULL);
    free(e);
}

static void ft_retire_front(void) {  // (ft_lock held) the oldest entry has signaled
    Ft *e = ft_head;
    ft_head = e->next;
    if (!ft_head) ft_tail = NULL;
    if (e->seq > ft_done) ft_done = e->seq;
    e->retired = true;
    ft_release(e);
}

static void ft_poll(void) {  // (ft_lock held)
    while (ft_head && vkGetFenceStatus(g_vk.dev, ft_head->fence) == VK_SUCCESS) ft_retire_front();
}

static VkResult VKAPI_CALL emu_counter(VkDevice dev, VkSemaphore s, uint64_t *value) {
    (void)dev, (void)s;
    pthread_mutex_lock(&ft_lock);
    ft_poll();
    *value = ft_done;
    pthread_mutex_unlock(&ft_lock);
    return VK_SUCCESS;
}

// (the backend waits on its own timeline only, for one value)
static VkResult VKAPI_CALL emu_wait(VkDevice dev, const VkSemaphoreWaitInfo *wi, uint64_t timeout) {
    uint64_t want = 0;
    for (uint32_t i = 0; i < wi->semaphoreCount; i++)
        if (wi->pValues[i] > want) want = wi->pValues[i];
    pthread_mutex_lock(&ft_lock);
    for (;;) {
        ft_poll();
        if (ft_done >= want) break;
        Ft *e = ft_head;
        if (!e) {  // (not submitted yet: the callers wait only for submitted work)
            pthread_mutex_unlock(&ft_lock);
            return VK_TIMEOUT;
        }
        e->refs++;
        pthread_mutex_unlock(&ft_lock);
        VkResult r = vkWaitForFences(dev, 1, &e->fence, VK_TRUE, timeout);
        pthread_mutex_lock(&ft_lock);
        e->refs--;
        if (r != VK_SUCCESS) {
            ft_release(e);
            pthread_mutex_unlock(&ft_lock);
            return r;
        }
        if (e == ft_head) ft_retire_front();  // (else: another thread retired it - it's free once we let go)
        else ft_release(e);
    }
    pthread_mutex_unlock(&ft_lock);
    return VK_SUCCESS;
}

// vkQueueSubmit2 as vkQueueSubmit: semaphores with their values (a timeline), or the backend's timeline signal turned
// into a fence (no timeline semaphores)
static VkResult VKAPI_CALL emu_submit2(VkQueue q, uint32_t n, const VkSubmitInfo2 *si, VkFence fence) {
    for (uint32_t k = 0; k < n; k++) {
        const VkSubmitInfo2 *s = &si[k];
        VkSemaphore ws[8], ss[8];
        uint64_t wv[8], sv[8];
        VkPipelineStageFlags wst[8];
        VkCommandBuffer cbs[8];
        uint32_t nw = 0, ns = 0, nc = 0;
        uint64_t fence_seq = 0;
        for (uint32_t i = 0; i < s->waitSemaphoreInfoCount && nw < 8; i++, nw++) {
            ws[nw] = s->pWaitSemaphoreInfos[i].semaphore;
            wv[nw] = s->pWaitSemaphoreInfos[i].value;
            wst[nw] = stage1(s->pWaitSemaphoreInfos[i].stageMask, false);
        }
        for (uint32_t i = 0; i < s->signalSemaphoreInfoCount && ns < 8; i++) {
            const VkSemaphoreSubmitInfo *x = &s->pSignalSemaphoreInfos[i];
            if (!g_vk.timeline_sem && x->semaphore == g_vk.timeline) { fence_seq = x->value; continue; }
            ss[ns] = x->semaphore;
            sv[ns++] = x->value;
        }
        for (uint32_t i = 0; i < s->commandBufferInfoCount && nc < 8; i++) cbs[nc++] = s->pCommandBufferInfos[i].commandBuffer;
        VkTimelineSemaphoreSubmitInfo ti = {.sType = VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO,
                                            .waitSemaphoreValueCount = nw, .pWaitSemaphoreValues = wv,
                                            .signalSemaphoreValueCount = ns, .pSignalSemaphoreValues = sv};
        VkSubmitInfo s1 = {.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO, .pNext = g_vk.timeline_sem ? &ti : NULL,
                           .waitSemaphoreCount = nw, .pWaitSemaphores = ws, .pWaitDstStageMask = wst,
                           .commandBufferCount = nc, .pCommandBuffers = cbs, .signalSemaphoreCount = ns, .pSignalSemaphores = ss};
        VkFence f = k + 1 == n ? fence : VK_NULL_HANDLE;
        Ft *e = NULL;
        if (fence_seq) {
            pthread_mutex_lock(&ft_lock);
            e = calloc(1, sizeof *e);
            e->seq = fence_seq;
            e->fence = ft_fence();
            pthread_mutex_unlock(&ft_lock);
            if (f) {  // (both: the caller's fence on a submission of its own after this one - never the case here)
                VkResult r = vkQueueSubmit(q, 1, &s1, e->fence);
                if (r == VK_SUCCESS) r = vkQueueSubmit(q, 0, NULL, f);
                if (r != VK_SUCCESS) return r;
                f = VK_NULL_HANDLE;
            } else {
                VkResult r = vkQueueSubmit(q, 1, &s1, e->fence);
                if (r != VK_SUCCESS) { free(e); return r; }
            }
            pthread_mutex_lock(&ft_lock);
            if (ft_tail) ft_tail->next = e;
            else ft_head = e;
            ft_tail = e;
            pthread_mutex_unlock(&ft_lock);
        } else {
            VkResult r = vkQueueSubmit(q, 1, &s1, f);
            if (r != VK_SUCCESS) return r;
        }
    }
    return VK_SUCCESS;
}

// ================================================================== extended dynamic state: baked into pipelines
static void VKAPI_CALL no_cull(VkCommandBuffer cb, VkCullModeFlags m) { (void)cb, (void)m; }
static void VKAPI_CALL no_front(VkCommandBuffer cb, VkFrontFace f) { (void)cb, (void)f; }
static void VKAPI_CALL no_topo(VkCommandBuffer cb, VkPrimitiveTopology t) { (void)cb, (void)t; }
static void VKAPI_CALL no_bool(VkCommandBuffer cb, VkBool32 b) { (void)cb, (void)b; }
static void VKAPI_CALL no_cmp(VkCommandBuffer cb, VkCompareOp o) { (void)cb, (void)o; }
static void VKAPI_CALL no_sop(VkCommandBuffer cb, VkStencilFaceFlags f, VkStencilOp a, VkStencilOp b, VkStencilOp c,
                              VkCompareOp o) {
    (void)cb, (void)f, (void)a, (void)b, (void)c, (void)o;
}

// ================================================================== dynamic rendering -> render passes
typedef struct {
    uint32_t ncolor, samples;
    VkFormat color[8], ds;
    VkAttachmentLoadOp load[8], dload, sload;
    VkAttachmentStoreOp store[8], dstore, sstore;
    VkImageLayout layout[8], dslayout;
} RpKey;
#define RP_MAX 512
static struct { RpKey k; VkRenderPass rp; } rp_tab[RP_MAX];
static int rp_n;
static pthread_mutex_t rp_lock = PTHREAD_MUTEX_INITIALIZER;

static bool has_stencil(VkFormat f) {
    return f == VK_FORMAT_D24_UNORM_S8_UINT || f == VK_FORMAT_D32_SFLOAT_S8_UINT || f == VK_FORMAT_D16_UNORM_S8_UINT ||
           f == VK_FORMAT_S8_UINT;
}

static VkRenderPass render_pass(const RpKey *k) {
    pthread_mutex_lock(&rp_lock);
    for (int i = 0; i < rp_n; i++)
        if (!memcmp(&rp_tab[i].k, k, sizeof *k)) {
            VkRenderPass rp = rp_tab[i].rp;
            pthread_mutex_unlock(&rp_lock);
            return rp;
        }
    VkAttachmentDescription ad[9];
    VkAttachmentReference cr[8], dr = {VK_ATTACHMENT_UNUSED, VK_IMAGE_LAYOUT_UNDEFINED};
    uint32_t na = 0;
    VkSampleCountFlagBits samples = (VkSampleCountFlagBits)(k->samples ? k->samples : 1);
    for (uint32_t i = 0; i < k->ncolor && i < 8; i++) {
        if (k->color[i] == VK_FORMAT_UNDEFINED) { cr[i] = (VkAttachmentReference){VK_ATTACHMENT_UNUSED, VK_IMAGE_LAYOUT_UNDEFINED}; continue; }
        ad[na] = (VkAttachmentDescription){.format = k->color[i], .samples = samples, .loadOp = k->load[i], .storeOp = k->store[i],
                                           .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
                                           .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                                           .initialLayout = k->layout[i], .finalLayout = k->layout[i]};
        cr[i] = (VkAttachmentReference){na++, k->layout[i]};
    }
    if (k->ds != VK_FORMAT_UNDEFINED) {
        ad[na] = (VkAttachmentDescription){.format = k->ds, .samples = samples, .loadOp = k->dload, .storeOp = k->dstore,
                                           .stencilLoadOp = k->sload, .stencilStoreOp = k->sstore,
                                           .initialLayout = k->dslayout, .finalLayout = k->dslayout};
        dr = (VkAttachmentReference){na++, k->dslayout};
    }
    VkSubpassDescription sd = {.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS, .colorAttachmentCount = k->ncolor,
                               .pColorAttachments = cr, .pDepthStencilAttachment = k->ds != VK_FORMAT_UNDEFINED ? &dr : NULL};
    // (the backend's own barriers order everything around a pass, as with dynamic rendering: these only keep the
    // attachments' accesses inside the pass after what came before it, and before what follows)
    VkSubpassDependency dep[2] = {
        {.srcSubpass = VK_SUBPASS_EXTERNAL, .dstSubpass = 0, .srcStageMask = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
         .dstStageMask = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, .srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT,
         .dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT},
        {.srcSubpass = 0, .dstSubpass = VK_SUBPASS_EXTERNAL, .srcStageMask = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
         .dstStageMask = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, .srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT,
         .dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT}};
    VkRenderPassCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO, .attachmentCount = na, .pAttachments = ad,
                                 .subpassCount = 1, .pSubpasses = &sd, .dependencyCount = 2, .pDependencies = dep};
    VkRenderPass rp = VK_NULL_HANDLE;
    if (vkCreateRenderPass(g_vk.dev, &ci, NULL, &rp) != VK_SUCCESS) {
        static int n;
        if (n++ < 5) LOG("[vk] render pass creation failed (%u colors, depth format %d)\n", k->ncolor, k->ds);
    } else if (rp_n < RP_MAX) {
        rp_tab[rp_n].k = *k;
        rp_tab[rp_n++].rp = rp;
    }
    pthread_mutex_unlock(&rp_lock);
    return rp;
}

// For pipelines: formats and samples only (what render pass compatibility depends on)
VkRenderPass vk_compat_render_pass(uint32_t ncolor, const VkFormat *formats, VkFormat ds, uint32_t samples) {
    RpKey k;
    memset(&k, 0, sizeof k);
    k.ncolor = ncolor < 8 ? ncolor : 8;
    k.samples = samples ? samples : 1;
    for (uint32_t i = 0; i < k.ncolor; i++) {
        k.color[i] = formats ? formats[i] : VK_FORMAT_UNDEFINED;
        k.load[i] = VK_ATTACHMENT_LOAD_OP_LOAD, k.store[i] = VK_ATTACHMENT_STORE_OP_STORE, k.layout[i] = VK_IMAGE_LAYOUT_GENERAL;
    }
    k.ds = ds;
    if (ds != VK_FORMAT_UNDEFINED) {
        k.dload = k.sload = VK_ATTACHMENT_LOAD_OP_LOAD, k.dstore = k.sstore = VK_ATTACHMENT_STORE_OP_STORE;
        k.dslayout = VK_IMAGE_LAYOUT_GENERAL;
    }
    return render_pass(&k);
}

// ---- framebuffers: by render pass, views and size. A view's are destroyed with it (the GPU is done with the view
// by then, so with them too); the table is emptied when it fills, its framebuffers freed after the submissions that
// may use them.
typedef struct { VkRenderPass rp; uint32_t n, w, h, layers; VkImageView v[9]; } FbKey;
#define FB_TAB 4096
static struct { uint64_t hash; FbKey k; VkFramebuffer fb; uint8_t state; } fb_tab[FB_TAB];  // state: 0 empty, 1 live, 2 gone
static int fb_live, fb_used;
static pthread_mutex_t fb_lock = PTHREAD_MUTEX_INITIALIZER;
static struct { VkFramebuffer fb; uint64_t seq; } fb_dead[FB_TAB];
static int fb_ndead;

static uint64_t fb_hash(const FbKey *k) {
    const uint8_t *b = (const uint8_t *)k;
    uint64_t h = 0xcbf29ce484222325ull;
    for (size_t i = 0; i < sizeof *k; i++) h = (h ^ b[i]) * 0x100000001B3ull;
    return h ? h : 1;
}

static void fb_collect(void) {  // (fb_lock held)
    if (!fb_ndead) return;
    uint64_t done = vk_completed_seq();
    int k = 0;
    for (int i = 0; i < fb_ndead; i++) {
        if (fb_dead[i].seq > done) { fb_dead[k++] = fb_dead[i]; continue; }
        vkDestroyFramebuffer(g_vk.dev, fb_dead[i].fb, NULL);
    }
    fb_ndead = k;
}

static void fb_flush(void) {  // (fb_lock held) every framebuffer retired: the table is full
    uint64_t seq = vk_pending_seq();
    for (int i = 0; i < FB_TAB; i++) {
        if (fb_tab[i].state == 1 && fb_ndead < FB_TAB) fb_dead[fb_ndead].fb = fb_tab[i].fb, fb_dead[fb_ndead++].seq = seq;
        fb_tab[i].state = 0;
    }
    fb_live = fb_used = 0;
}

static VkFramebuffer framebuffer(const FbKey *k) {
    uint64_t h = fb_hash(k);
    pthread_mutex_lock(&fb_lock);
    fb_collect();
    uint32_t s = (uint32_t)(h ^ (h >> 32)) & (FB_TAB - 1), free_slot = UINT32_MAX;
    for (int p = 0; p < FB_TAB; p++, s = (s + 1) & (FB_TAB - 1)) {
        if (fb_tab[s].state == 0) break;
        if (fb_tab[s].state == 2) { if (free_slot == UINT32_MAX) free_slot = s; continue; }
        if (fb_tab[s].hash == h && !memcmp(&fb_tab[s].k, k, sizeof *k)) {
            VkFramebuffer fb = fb_tab[s].fb;
            pthread_mutex_unlock(&fb_lock);
            return fb;
        }
    }
    if (fb_used >= FB_TAB * 3 / 4) {
        fb_flush();
        s = (uint32_t)(h ^ (h >> 32)) & (FB_TAB - 1), free_slot = UINT32_MAX;
    }
    if (free_slot != UINT32_MAX) s = free_slot;
    else fb_used++;
    VkFramebufferCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO, .renderPass = k->rp, .attachmentCount = k->n,
                                  .pAttachments = k->v, .width = k->w, .height = k->h, .layers = k->layers};
    VkFramebuffer fb = VK_NULL_HANDLE;
    if (vkCreateFramebuffer(g_vk.dev, &ci, NULL, &fb) != VK_SUCCESS) {
        static int n;
        if (n++ < 5) LOG("[vk] framebuffer creation failed (%u views, %ux%u, %u layers)\n", k->n, k->w, k->h, k->layers);
        if (free_slot == UINT32_MAX) fb_used--;
    } else {
        fb_tab[s].hash = h, fb_tab[s].k = *k, fb_tab[s].fb = fb, fb_tab[s].state = 1;
        fb_live++;
    }
    pthread_mutex_unlock(&fb_lock);
    return fb;
}

void vk_compat_destroy_image_view(VkDevice dev, VkImageView v, const VkAllocationCallbacks *a) {
    if (!g_vk.dyn_rendering && v) {
        pthread_mutex_lock(&fb_lock);
        for (int i = 0; i < FB_TAB && fb_live; i++) {
            if (fb_tab[i].state != 1) continue;
            bool uses = false;
            for (uint32_t j = 0; j < fb_tab[i].k.n; j++) uses |= fb_tab[i].k.v[j] == v;
            if (!uses) continue;
            vkDestroyFramebuffer(dev, fb_tab[i].fb, NULL);
            fb_tab[i].state = 2;
            fb_live--;
        }
        pthread_mutex_unlock(&fb_lock);
    }
    vkDestroyImageView(dev, v, a);
}

static VkAttachmentStoreOp store_op(VkAttachmentStoreOp o) {
    return o == VK_ATTACHMENT_STORE_OP_DONT_CARE ? o : VK_ATTACHMENT_STORE_OP_STORE;  // (STORE_OP_NONE is Vulkan 1.3)
}

void vk_begin_rendering(VkCommandBuffer cb, const VkRenderingInfo *ri, const VkFormat *formats, VkFormat ds, uint32_t samples) {
    if (g_vk.dyn_rendering) { g_vkf.CmdBeginRendering(cb, ri); return; }
    RpKey k;
    memset(&k, 0, sizeof k);
    FbKey f;
    memset(&f, 0, sizeof f);
    VkClearValue cv[9];
    k.ncolor = ri->colorAttachmentCount < 8 ? ri->colorAttachmentCount : 8;
    k.samples = samples ? samples : 1;
    for (uint32_t i = 0; i < k.ncolor; i++) {
        const VkRenderingAttachmentInfo *a = &ri->pColorAttachments[i];
        if (!a->imageView || !formats || formats[i] == VK_FORMAT_UNDEFINED) continue;
        k.color[i] = formats[i];
        k.load[i] = a->loadOp, k.store[i] = store_op(a->storeOp), k.layout[i] = a->imageLayout;
        cv[f.n] = a->clearValue;
        f.v[f.n++] = a->imageView;
    }
    const VkRenderingAttachmentInfo *d = ri->pDepthAttachment && ri->pDepthAttachment->imageView ? ri->pDepthAttachment : NULL;
    const VkRenderingAttachmentInfo *s = ri->pStencilAttachment && ri->pStencilAttachment->imageView ? ri->pStencilAttachment : NULL;
    const VkRenderingAttachmentInfo *dsa = d ? d : s;
    if (dsa && ds != VK_FORMAT_UNDEFINED) {
        k.ds = ds;
        k.dslayout = dsa->imageLayout;
        // (an aspect rendering leaves out keeps its contents, as with dynamic rendering)
        k.dload = d ? d->loadOp : VK_ATTACHMENT_LOAD_OP_LOAD, k.dstore = d ? store_op(d->storeOp) : VK_ATTACHMENT_STORE_OP_STORE;
        bool st = has_stencil(ds);
        k.sload = s ? s->loadOp : st ? VK_ATTACHMENT_LOAD_OP_LOAD : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        k.sstore = s ? store_op(s->storeOp) : st ? VK_ATTACHMENT_STORE_OP_STORE : VK_ATTACHMENT_STORE_OP_DONT_CARE;
        cv[f.n].depthStencil.depth = d ? d->clearValue.depthStencil.depth : 0;
        cv[f.n].depthStencil.stencil = s ? s->clearValue.depthStencil.stencil : 0;
        f.v[f.n++] = dsa->imageView;
    }
    f.rp = render_pass(&k);
    f.w = (uint32_t)ri->renderArea.offset.x + ri->renderArea.extent.width;
    f.h = (uint32_t)ri->renderArea.offset.y + ri->renderArea.extent.height;
    f.layers = ri->layerCount ? ri->layerCount : 1;
    VkFramebuffer fb = f.rp ? framebuffer(&f) : VK_NULL_HANDLE;
    if (!fb) FATAL("[vk] no framebuffer for a pass (%u colors, %ux%u)\n", k.ncolor, f.w, f.h);
    VkRenderPassBeginInfo bi = {.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO, .renderPass = f.rp, .framebuffer = fb,
                                .renderArea = ri->renderArea, .clearValueCount = f.n, .pClearValues = cv};
    vkCmdBeginRenderPass(cb, &bi, VK_SUBPASS_CONTENTS_INLINE);
}

void vk_end_rendering(VkCommandBuffer cb) {
    if (g_vk.dyn_rendering) g_vkf.CmdEndRendering(cb);
    else vkCmdEndRenderPass(cb);
}

// ================================================================== pipelines
// Where there's no dynamic rendering: a render pass in place of VkPipelineRenderingCreateInfo. Where there's no
// extended dynamic state: only the original dynamic states (the rest is in the create info - exec.c sets it).
VkResult vk_compat_create_graphics_pipelines(VkDevice dev, VkPipelineCache cache, uint32_t n,
                                             const VkGraphicsPipelineCreateInfo *ci, const VkAllocationCallbacks *a,
                                             VkPipeline *out) {
    if (g_vk.dyn_rendering && g_vk.eds) return vkCreateGraphicsPipelines(dev, cache, n, ci, a, out);
    VkResult res = VK_SUCCESS;
    for (uint32_t i = 0; i < n; i++) {
        VkGraphicsPipelineCreateInfo c = ci[i];
        VkPipelineDynamicStateCreateInfo dy;
        VkDynamicState ds[32];
        if (!g_vk.dyn_rendering && c.pNext && ((const VkBaseInStructure *)c.pNext)->sType == VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO) {
            const VkPipelineRenderingCreateInfo *r = c.pNext;
            VkFormat dsf = r->depthAttachmentFormat ? r->depthAttachmentFormat : r->stencilAttachmentFormat;
            uint32_t samples = c.pMultisampleState ? (uint32_t)c.pMultisampleState->rasterizationSamples : 1;
            c.pNext = r->pNext;
            c.renderPass = vk_compat_render_pass(r->colorAttachmentCount, r->pColorAttachmentFormats, dsf, samples);
            c.subpass = 0;
        }
        if (!g_vk.eds && c.pDynamicState) {
            uint32_t nd = 0;
            for (uint32_t j = 0; j < c.pDynamicState->dynamicStateCount && nd < 32; j++)
                if (c.pDynamicState->pDynamicStates[j] <= VK_DYNAMIC_STATE_STENCIL_REFERENCE) ds[nd++] = c.pDynamicState->pDynamicStates[j];
            dy = *c.pDynamicState;
            dy.dynamicStateCount = nd;
            dy.pDynamicStates = ds;
            c.pDynamicState = &dy;
        }
        VkResult r = vkCreateGraphicsPipelines(dev, cache, 1, &c, a, &out[i]);
        if (r != VK_SUCCESS) out[i] = VK_NULL_HANDLE, res = r;
    }
    return res;
}

// ================================================================== loading
void vk_compat_load(void) {
    bool v13 = g_vk.api >= VK_API_VERSION_1_3, v12 = g_vk.api >= VK_API_VERSION_1_2;
#define DEV(name) vkGetDeviceProcAddr(g_vk.dev, name)
#define PICK(field, core, ext, emu) do { \
        g_vkf.field = (__typeof__(g_vkf.field))DEV(v13 ? core : ext); \
        if (!g_vkf.field) g_vkf.field = emu; \
    } while (0)
    if (g_vk.sync2) {
        PICK(CmdPipelineBarrier2, "vkCmdPipelineBarrier2", "vkCmdPipelineBarrier2KHR", emu_barrier2);
        PICK(CmdWriteTimestamp2, "vkCmdWriteTimestamp2", "vkCmdWriteTimestamp2KHR", emu_timestamp2);
        if (g_vk.timeline_sem) PICK(QueueSubmit2, "vkQueueSubmit2", "vkQueueSubmit2KHR", emu_submit2);
        else g_vkf.QueueSubmit2 = emu_submit2;
    } else {
        g_vkf.CmdPipelineBarrier2 = emu_barrier2;
        g_vkf.CmdWriteTimestamp2 = emu_timestamp2;
        g_vkf.QueueSubmit2 = emu_submit2;
    }
    if (g_vk.timeline_sem) {
        g_vkf.WaitSemaphores = (PFN_vkWaitSemaphores)DEV(v12 ? "vkWaitSemaphores" : "vkWaitSemaphoresKHR");
        g_vkf.GetSemaphoreCounterValue = (PFN_vkGetSemaphoreCounterValue)DEV(v12 ? "vkGetSemaphoreCounterValue" : "vkGetSemaphoreCounterValueKHR");
    }
    if (!g_vkf.WaitSemaphores || !g_vkf.GetSemaphoreCounterValue) {
        g_vk.timeline_sem = false;
        g_vkf.WaitSemaphores = emu_wait;
        g_vkf.GetSemaphoreCounterValue = emu_counter;
        g_vkf.QueueSubmit2 = emu_submit2;
    }
    if (g_vk.dyn_rendering) {
        g_vkf.CmdBeginRendering = (PFN_vkCmdBeginRendering)DEV(v13 ? "vkCmdBeginRendering" : "vkCmdBeginRenderingKHR");
        g_vkf.CmdEndRendering = (PFN_vkCmdEndRendering)DEV(v13 ? "vkCmdEndRendering" : "vkCmdEndRenderingKHR");
        if (!g_vkf.CmdBeginRendering || !g_vkf.CmdEndRendering) g_vk.dyn_rendering = false;
    }
#define EDS(field, name, stub) do { g_vkf.field = g_vk.eds ? (__typeof__(g_vkf.field))DEV(v13 ? "vk" name : "vk" name "EXT") : NULL; \
                                    if (!g_vkf.field) g_vkf.field = stub, ok = false; } while (0)
    bool ok = true;
    EDS(CmdSetCullMode, "CmdSetCullMode", no_cull);
    EDS(CmdSetFrontFace, "CmdSetFrontFace", no_front);
    EDS(CmdSetPrimitiveTopology, "CmdSetPrimitiveTopology", no_topo);
    EDS(CmdSetDepthTestEnable, "CmdSetDepthTestEnable", no_bool);
    EDS(CmdSetDepthWriteEnable, "CmdSetDepthWriteEnable", no_bool);
    EDS(CmdSetDepthCompareOp, "CmdSetDepthCompareOp", no_cmp);
    EDS(CmdSetStencilTestEnable, "CmdSetStencilTestEnable", no_bool);
    EDS(CmdSetStencilOp, "CmdSetStencilOp", no_sop);
    EDS(CmdSetDepthBiasEnable, "CmdSetDepthBiasEnable", no_bool);
    EDS(CmdSetPrimitiveRestartEnable, "CmdSetPrimitiveRestartEnable", no_bool);
    EDS(CmdSetRasterizerDiscardEnable, "CmdSetRasterizerDiscardEnable", no_bool);
    if (!ok && g_vk.eds) {  // (one missing: all baked, as the pipelines are made without any of them dynamic)
        g_vk.eds = false;
        g_vkf.CmdSetCullMode = no_cull, g_vkf.CmdSetFrontFace = no_front, g_vkf.CmdSetPrimitiveTopology = no_topo;
        g_vkf.CmdSetDepthTestEnable = g_vkf.CmdSetDepthWriteEnable = g_vkf.CmdSetStencilTestEnable = no_bool;
        g_vkf.CmdSetDepthCompareOp = no_cmp, g_vkf.CmdSetStencilOp = no_sop;
        g_vkf.CmdSetDepthBiasEnable = g_vkf.CmdSetPrimitiveRestartEnable = g_vkf.CmdSetRasterizerDiscardEnable = no_bool;
    }
#undef EDS
#undef PICK
#undef DEV
    LOG("[vk] Vulkan %u.%u device%s%s%s\n", VK_API_VERSION_MAJOR(g_vk.api), VK_API_VERSION_MINOR(g_vk.api),
        g_vk.gl ? " (on OpenGL: runtime/nvn/gl)" : "", *vk_compat_summary() ? ": " : "", vk_compat_summary());
}

const char *vk_compat_summary(void) {
    static char s[200];
    s[0] = 0;
    if (!g_vk.dyn_rendering) strcat(s, "render passes, ");
    if (!g_vk.sync2) strcat(s, "original barriers, ");
    if (!g_vk.eds) strcat(s, "fixed pipeline state, ");
    if (!g_vk.timeline_sem) strcat(s, "fences for the timeline, ");
    if (!g_vk.demote && !g_vk.gl) strcat(s, "no shader demote (slower alpha-tested draws), ");  // (OpenGL: discard as is)
    size_t n = strlen(s);
    if (n >= 2) s[n - 2] = 0;
    return s;
}
