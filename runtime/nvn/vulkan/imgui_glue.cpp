// Dear ImGui's Vulkan backend on our device (start screen and in-game menu; both draw inside the window image's
// dynamic rendering begun by vk_frame_begin).
#include "imgui.h"
#include "imgui_impl_vulkan.h"

extern "C" {
#include "vk.h"
}

// Per ImGui context (the start screen and the in-game menu each have one, and the start screen comes back after an
// in-place reboot while the menu's context lives on): the backend keeps its data in the current context.
extern "C" bool vk_imgui_backend_init(void) {
    if (ImGui::GetIO().BackendRendererUserData) return true;
#ifdef VK_NO_PROTOTYPES  // (Vulkan functions through pointers: vkfn.h)
    static bool loaded;
    if (!loaded)
        loaded = ImGui_ImplVulkan_LoadFunctions(g_vk.api, [](const char *name, void *) {
            return vkGetInstanceProcAddr(g_vk.inst, name);
        });
#endif
    ImGui_ImplVulkan_InitInfo ii = {};
    ii.ApiVersion = g_vk.api;
    ii.Instance = g_vk.inst;
    ii.PhysicalDevice = g_vk.phys;
    ii.Device = g_vk.dev;
    ii.QueueFamily = g_vk.qfam;
    ii.Queue = g_vk.queue;
    ii.DescriptorPoolSize = 64;
    ii.MinImageCount = 2;
    ii.ImageCount = (g_vk.sc_count > 3 ? g_vk.sc_count : 3) + 1;  // vertex buffers rotate per image: cover frames in flight
    ii.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
    ii.PipelineCache = g_vk.pcache;
    // (no dynamic rendering: a render pass its pipeline is compatible with - compat.c begins one for the window image)
    ii.UseDynamicRendering = g_vk.dyn_rendering;
    if (!g_vk.dyn_rendering) ii.RenderPass = vk_compat_render_pass(1, &g_vk.sdr_format, VK_FORMAT_UNDEFINED, 1);
    // the backend's Vulkan errors in the log (they went unseen: issue #143's device loss at the menu's first opening)
    ii.CheckVkResultFn = [](VkResult err) {
        static int n;
        if (err != VK_SUCCESS && n < 20) n++, LOG("[vk] ImGui backend: Vulkan error %d\n", (int)err);
    };
    ii.PipelineRenderingCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO_KHR;
    ii.PipelineRenderingCreateInfo.colorAttachmentCount = 1;
    ii.PipelineRenderingCreateInfo.pColorAttachmentFormats = &g_vk.sdr_format;  // (HDR frames: hdr.c vk_hdr_menu_begin)
    bool ok = ImGui_ImplVulkan_Init(&ii);
    if (!ok) LOG("[vk] ImGui Vulkan backend init failed\n");
    return ok;
}

extern "C" void vk_imgui_backend_shutdown(void) {
    if (!ImGui::GetIO().BackendRendererUserData) return;
    vkDeviceWaitIdle(g_vk.dev);
    ImGui_ImplVulkan_Shutdown();
}

// A static RGBA8 image for ImGui (start screen background). Returns the ImTextureID.
extern "C" uint64_t vk_imgui_texture_rgba(const void *rgba, int w, int h) {
    VkImageCreateInfo ci = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = VK_FORMAT_R8G8B8A8_UNORM;
    ci.extent = {(uint32_t)w, (uint32_t)h, 1};
    ci.mipLevels = 1;
    ci.arrayLayers = 1;
    ci.samples = VK_SAMPLE_COUNT_1_BIT;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    VmaAllocationCreateInfo ai = {};
    ai.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    VkImage img;
    VmaAllocation mem;
    if (vmaCreateImage(g_vk.vma, &ci, &ai, &img, &mem, NULL) != VK_SUCCESS) return 0;
    VkCommandBuffer cb = vk_upload_cmd();
    vk_image_init_layout(cb, img, VK_IMAGE_ASPECT_COLOR_BIT);
    VkSpan s = vk_transient_copy(rgba, (uint64_t)w * h * 4, 16);
    VkBufferImageCopy rg = {};
    rg.bufferOffset = s.off;
    rg.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    rg.imageExtent = {(uint32_t)w, (uint32_t)h, 1};
    vkCmdCopyBufferToImage(cb, s.buf, img, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
    VkImageViewCreateInfo vi = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    vi.image = img;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = VK_FORMAT_R8G8B8A8_UNORM;
    vi.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    VkImageView view;
    if (vkCreateImageView(g_vk.dev, &vi, NULL, &view) != VK_SUCCESS) return 0;
    uint64_t id = (uint64_t)ImGui_ImplVulkan_AddTexture(vk_default_sampler(true), view, VK_IMAGE_LAYOUT_GENERAL);
    extern void imgui_texture_remember(uint64_t id, VkImage img, int w, int h);
    imgui_texture_remember(id, img, w, h);
    return id;
}

// Textures made above, for vk_imgui_texture_update (a few: the start screen's background)
static struct { uint64_t id; VkImage img; int w, h; } g_tex[8];
void imgui_texture_remember(uint64_t id, VkImage img, int w, int h) {
    static int next;
    g_tex[next % 8] = {id, img, w, h};
    next++;
}

// New pixels for a texture vk_imgui_texture_rgba made (the start screen's movie, each of its frames): copied in the
// pending submission's upload commands, between full barriers - the frames before have sampled the image, the frame
// being drawn samples it next.
extern "C" void vk_imgui_texture_update(uint64_t id, const void *rgba, int w, int h) {
    VkImage img = VK_NULL_HANDLE;
    for (auto &t : g_tex)
        if (t.id == id && t.w == w && t.h == h) img = t.img;
    if (!img) return;
    VkCommandBuffer cb = vk_upload_cmd();
    VkSpan s = vk_transient_copy(rgba, (uint64_t)w * h * 4, 16);
    vk_full_barrier(cb);
    VkBufferImageCopy rg = {};
    rg.bufferOffset = s.off;
    rg.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    rg.imageExtent = {(uint32_t)w, (uint32_t)h, 1};
    vkCmdCopyBufferToImage(cb, s.buf, img, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
    vk_full_barrier(cb);
}

// A picture shown smaller than it is, with its smaller levels (runtime/ui/costumes_ui.mm): level[0] w x h, RGBA8, each
// after it half as big (at least 1). Its own list: it comes and goes, unlike the textures above.
struct Picture { uint64_t id; VkImage img; VmaAllocation mem; VkImageView view; };
static ImVector<Picture> g_pictures;

extern "C" uint64_t vk_imgui_picture(const uint8_t *const *level, int levels, int w, int h) {
    static VkSampler smp;
    if (!smp) {
        VkSamplerCreateInfo si = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        si.magFilter = si.minFilter = VK_FILTER_LINEAR;
        si.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        si.addressModeU = si.addressModeV = si.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        si.maxLod = 16;
        si.mipLodBias = -0.4f;  // (a little sharper than exact)
        if (vkCreateSampler(g_vk.dev, &si, NULL, &smp) != VK_SUCCESS) return 0;
    }
    VkImageCreateInfo ci = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = VK_FORMAT_R8G8B8A8_UNORM;
    ci.extent = {(uint32_t)w, (uint32_t)h, 1};
    ci.mipLevels = (uint32_t)levels;
    ci.arrayLayers = 1;
    ci.samples = VK_SAMPLE_COUNT_1_BIT;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    VmaAllocationCreateInfo ai = {};
    ai.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    Picture p = {};
    if (vmaCreateImage(g_vk.vma, &ci, &ai, &p.img, &p.mem, NULL) != VK_SUCCESS) return 0;
    VkCommandBuffer cb = vk_upload_cmd();
    vk_image_init_layout(cb, p.img, VK_IMAGE_ASPECT_COLOR_BIT);
    for (int l = 0; l < levels; l++) {
        uint32_t lw = (uint32_t)(w >> l ? w >> l : 1), lh = (uint32_t)(h >> l ? h >> l : 1);
        VkSpan s = vk_transient_copy(level[l], (uint64_t)lw * lh * 4, 16);
        VkBufferImageCopy rg = {};
        rg.bufferOffset = s.off;
        rg.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, (uint32_t)l, 0, 1};
        rg.imageExtent = {lw, lh, 1};
        vkCmdCopyBufferToImage(cb, s.buf, p.img, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
    }
    vk_full_barrier(cb);
    VkImageViewCreateInfo vi = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    vi.image = p.img;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = VK_FORMAT_R8G8B8A8_UNORM;
    vi.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, (uint32_t)levels, 0, 1};
    if (vkCreateImageView(g_vk.dev, &vi, NULL, &p.view) != VK_SUCCESS) {
        vk_defer_image(p.img, p.mem);
        return 0;
    }
    p.id = (uint64_t)ImGui_ImplVulkan_AddTexture(smp, p.view, VK_IMAGE_LAYOUT_GENERAL);
    g_pictures.push_back(p);
    return p.id;
}

// Pictures no longer shown: not drawn for some frames, in the ImGui context they were made in - or all at once with
// `wait`, before its backend ends
extern "C" void vk_imgui_pictures_drop(const uint64_t *id, int n, bool wait) {
    if (n && wait) vkDeviceWaitIdle(g_vk.dev);
    for (int i = 0; i < n; i++)
        for (int k = 0; k < g_pictures.Size; k++) {
            Picture p = g_pictures[k];
            if (p.id != id[i]) continue;
            ImGui_ImplVulkan_RemoveTexture((VkDescriptorSet)p.id);
            vkDestroyImageView(g_vk.dev, p.view, NULL);
            vk_defer_image(p.img, p.mem);
            g_pictures.erase(&g_pictures[k]);
            break;
        }
}
