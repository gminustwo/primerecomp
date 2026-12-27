// Vulkan textures: NVN formats, images, change-detected uploads from guest memory, views and samplers
// (the texture half of LAS Recomp's Metal renderer, ported).
#include <SDL3/SDL_timer.h>
#include <float.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "vk.h"
#include "suitmods.h"
#include "texmods.h"
#include "../../glyphs.h"
#include "../astc.h"
#include "../renderer.h"
#include "../../settings.h"

// ================================================================== formats
typedef struct { VkFormat vf; uint8_t expand_rgb, alpha_one; } VkFmt;

// DEPTH24_STENCIL8 as itself where the GPU has it for everything the game does with depth (NVIDIA, Intel): half the
// bytes of D32_SFLOAT_S8_UINT (4 instead of 8 per pixel) for every depth test, clear and copy - the game copies its
// full-size depth twice a frame. AMD has no D24S8 attachments: D32S8 there (and on Metal). LARECOMP_VK_D24=0: D32S8.
static VkFormat depth24_stencil8(void) {
    static VkFormat f;
    if (!f) {
        const char *e = getenv("LARECOMP_VK_D24");
        VkFormatProperties p;
        vkGetPhysicalDeviceFormatProperties(g_vk.phys, VK_FORMAT_D24_UNORM_S8_UINT, &p);
        VkFormatFeatureFlags want = VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT |
                                    VK_FORMAT_FEATURE_TRANSFER_SRC_BIT | VK_FORMAT_FEATURE_TRANSFER_DST_BIT |
                                    VK_FORMAT_FEATURE_BLIT_SRC_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT;
        bool ok = (p.optimalTilingFeatures & want) == want && !(e && !atoi(e));
        f = ok ? VK_FORMAT_D24_UNORM_S8_UINT : VK_FORMAT_D32_SFLOAT_S8_UINT;
        LOG("[vk] depth24 stencil8: %s\n", ok ? "D24_UNORM_S8_UINT" : "D32_SFLOAT_S8_UINT");
    }
    return f;
}
VkFormat vk_depth24_stencil8(void) { return depth24_stencil8(); }  // (exec.c: the shipped shader list's pipelines)

static VkFmt fmt_of(uint32_t f) {
    switch (f) {
    case 0x01: return (VkFmt){VK_FORMAT_R8_UNORM};
    case 0x02: return (VkFmt){VK_FORMAT_R8_SNORM};
    case 0x03: return (VkFmt){VK_FORMAT_R8_UINT};
    case 0x04: return (VkFmt){VK_FORMAT_R8_SINT};
    case 0x05: return (VkFmt){VK_FORMAT_R16_SFLOAT};
    case 0x06: return (VkFmt){VK_FORMAT_R16_UNORM};
    case 0x07: return (VkFmt){VK_FORMAT_R16_SNORM};
    case 0x08: return (VkFmt){VK_FORMAT_R16_UINT};
    case 0x09: return (VkFmt){VK_FORMAT_R16_SINT};
    case 0x0A: return (VkFmt){VK_FORMAT_R32_SFLOAT};
    case 0x0B: return (VkFmt){VK_FORMAT_R32_UINT};
    case 0x0C: return (VkFmt){VK_FORMAT_R32_SINT};
    case 0x0D: return (VkFmt){VK_FORMAT_R8G8_UNORM};
    case 0x0E: return (VkFmt){VK_FORMAT_R8G8_SNORM};
    case 0x0F: return (VkFmt){VK_FORMAT_R8G8_UINT};
    case 0x10: return (VkFmt){VK_FORMAT_R8G8_SINT};
    case 0x11: return (VkFmt){VK_FORMAT_R16G16_SFLOAT};
    case 0x12: return (VkFmt){VK_FORMAT_R16G16_UNORM};
    case 0x13: return (VkFmt){VK_FORMAT_R16G16_SNORM};
    case 0x14: return (VkFmt){VK_FORMAT_R16G16_UINT};
    case 0x15: return (VkFmt){VK_FORMAT_R16G16_SINT};
    case 0x16: return (VkFmt){VK_FORMAT_R32G32_SFLOAT};
    case 0x17: return (VkFmt){VK_FORMAT_R32G32_UINT};
    case 0x18: return (VkFmt){VK_FORMAT_R32G32_SINT};
    case 0x19: return (VkFmt){VK_FORMAT_R8G8B8A8_UNORM, 1, 1};  // RGB8: expanded on upload
    case 0x25: return (VkFmt){VK_FORMAT_R8G8B8A8_UNORM};
    case 0x26: return (VkFmt){VK_FORMAT_R8G8B8A8_SNORM};
    case 0x27: return (VkFmt){VK_FORMAT_R8G8B8A8_UINT};
    case 0x28: return (VkFmt){VK_FORMAT_R8G8B8A8_SINT};
    case 0x29: return (VkFmt){VK_FORMAT_R16G16B16A16_SFLOAT};
    case 0x2A: return (VkFmt){VK_FORMAT_R16G16B16A16_UNORM};
    case 0x2B: return (VkFmt){VK_FORMAT_R16G16B16A16_SNORM};
    case 0x2C: return (VkFmt){VK_FORMAT_R16G16B16A16_UINT};
    case 0x2D: return (VkFmt){VK_FORMAT_R16G16B16A16_SINT};
    case 0x2E: return (VkFmt){VK_FORMAT_R32G32B32A32_SFLOAT};
    case 0x2F: return (VkFmt){VK_FORMAT_R32G32B32A32_UINT};
    case 0x30: return (VkFmt){VK_FORMAT_R32G32B32A32_SINT};
    case 0x31: return (VkFmt){VK_FORMAT_S8_UINT};
    case 0x32: return (VkFmt){VK_FORMAT_D16_UNORM};
    case 0x33: return (VkFmt){VK_FORMAT_D32_SFLOAT};  // DEPTH24 (as on Metal: no 24-bit depth there)
    case 0x34: return (VkFmt){VK_FORMAT_D32_SFLOAT};
    case 0x35: return (VkFmt){depth24_stencil8()};
    case 0x36: return (VkFmt){VK_FORMAT_D32_SFLOAT_S8_UINT};
    case 0x37: return (VkFmt){VK_FORMAT_R8G8B8A8_SRGB, 0, 1};
    case 0x38: return (VkFmt){VK_FORMAT_R8G8B8A8_SRGB};
    case 0x39: return (VkFmt){VK_FORMAT_R4G4B4A4_UNORM_PACK16};   // Metal ABGR4Unorm
    case 0x3A: return (VkFmt){VK_FORMAT_R5G6B5_UNORM_PACK16};     // Metal B5G6R5Unorm
    case 0x3B: return (VkFmt){VK_FORMAT_R5G5B5A1_UNORM_PACK16};   // Metal A1BGR5Unorm
    case 0x3C: return (VkFmt){VK_FORMAT_R5G6B5_UNORM_PACK16};
    case 0x3D: return (VkFmt){VK_FORMAT_A2B10G10R10_UNORM_PACK32};
    case 0x3E: return (VkFmt){VK_FORMAT_A2B10G10R10_UINT_PACK32};
    case 0x3F: return (VkFmt){VK_FORMAT_B10G11R11_UFLOAT_PACK32};
    case 0x40: return (VkFmt){VK_FORMAT_E5B9G9R9_UFLOAT_PACK32};
    case 0x41: case 0x42: return (VkFmt){VK_FORMAT_BC1_RGBA_UNORM_BLOCK};
    case 0x43: return (VkFmt){VK_FORMAT_BC2_UNORM_BLOCK};
    case 0x44: return (VkFmt){VK_FORMAT_BC3_UNORM_BLOCK};
    case 0x45: case 0x46: return (VkFmt){VK_FORMAT_BC1_RGBA_SRGB_BLOCK};
    case 0x47: return (VkFmt){VK_FORMAT_BC2_SRGB_BLOCK};
    case 0x48: return (VkFmt){VK_FORMAT_BC3_SRGB_BLOCK};
    case 0x49: return (VkFmt){VK_FORMAT_BC4_UNORM_BLOCK};
    case 0x4A: return (VkFmt){VK_FORMAT_BC4_SNORM_BLOCK};
    case 0x4B: return (VkFmt){VK_FORMAT_BC5_UNORM_BLOCK};
    // 0x4C = signed RGTC2; LARECOMP_BC5_UNORM=1 decodes it unsigned
    case 0x4C: return (VkFmt){getenv("LARECOMP_BC5_UNORM") ? VK_FORMAT_BC5_UNORM_BLOCK : VK_FORMAT_BC5_SNORM_BLOCK};
    case 0x4D: return (VkFmt){VK_FORMAT_BC7_UNORM_BLOCK};
    case 0x4E: return (VkFmt){VK_FORMAT_BC7_SRGB_BLOCK};
    case 0x4F: return (VkFmt){VK_FORMAT_BC6H_SFLOAT_BLOCK};
    case 0x50: return (VkFmt){VK_FORMAT_BC6H_UFLOAT_BLOCK};
    case 0x6D: return (VkFmt){VK_FORMAT_R8G8B8A8_UNORM, 0, 1};
    case 0x71: return (VkFmt){VK_FORMAT_R16G16B16A16_SFLOAT, 0, 1};
    case 0x76: return (VkFmt){VK_FORMAT_R32G32B32A32_SFLOAT, 0, 1};
    case 0x79: return (VkFmt){VK_FORMAT_ASTC_4x4_UNORM_BLOCK};
    case 0x7A: return (VkFmt){VK_FORMAT_ASTC_5x4_UNORM_BLOCK};
    case 0x7B: return (VkFmt){VK_FORMAT_ASTC_5x5_UNORM_BLOCK};
    case 0x7C: return (VkFmt){VK_FORMAT_ASTC_6x5_UNORM_BLOCK};
    case 0x7D: return (VkFmt){VK_FORMAT_ASTC_6x6_UNORM_BLOCK};
    case 0x7E: return (VkFmt){VK_FORMAT_ASTC_8x5_UNORM_BLOCK};
    case 0x7F: return (VkFmt){VK_FORMAT_ASTC_8x6_UNORM_BLOCK};
    case 0x80: return (VkFmt){VK_FORMAT_ASTC_8x8_UNORM_BLOCK};
    case 0x81: return (VkFmt){VK_FORMAT_ASTC_10x5_UNORM_BLOCK};
    case 0x82: return (VkFmt){VK_FORMAT_ASTC_10x6_UNORM_BLOCK};
    case 0x83: return (VkFmt){VK_FORMAT_ASTC_10x8_UNORM_BLOCK};
    case 0x84: return (VkFmt){VK_FORMAT_ASTC_10x10_UNORM_BLOCK};
    case 0x85: return (VkFmt){VK_FORMAT_ASTC_12x10_UNORM_BLOCK};
    case 0x86: return (VkFmt){VK_FORMAT_ASTC_12x12_UNORM_BLOCK};
    case 0x87: return (VkFmt){VK_FORMAT_ASTC_4x4_SRGB_BLOCK};
    case 0x88: return (VkFmt){VK_FORMAT_ASTC_5x4_SRGB_BLOCK};
    case 0x89: return (VkFmt){VK_FORMAT_ASTC_5x5_SRGB_BLOCK};
    case 0x8A: return (VkFmt){VK_FORMAT_ASTC_6x5_SRGB_BLOCK};
    case 0x8B: return (VkFmt){VK_FORMAT_ASTC_6x6_SRGB_BLOCK};
    case 0x8C: return (VkFmt){VK_FORMAT_ASTC_8x5_SRGB_BLOCK};
    case 0x8D: return (VkFmt){VK_FORMAT_ASTC_8x6_SRGB_BLOCK};
    case 0x8E: return (VkFmt){VK_FORMAT_ASTC_8x8_SRGB_BLOCK};
    case 0x8F: return (VkFmt){VK_FORMAT_ASTC_10x5_SRGB_BLOCK};
    case 0x90: return (VkFmt){VK_FORMAT_ASTC_10x6_SRGB_BLOCK};
    case 0x91: return (VkFmt){VK_FORMAT_ASTC_10x8_SRGB_BLOCK};
    case 0x92: return (VkFmt){VK_FORMAT_ASTC_10x10_SRGB_BLOCK};
    case 0x93: return (VkFmt){VK_FORMAT_ASTC_12x10_SRGB_BLOCK};
    case 0x94: return (VkFmt){VK_FORMAT_ASTC_12x12_SRGB_BLOCK};
    case 0x95: case 0x96: case 0x97: return (VkFmt){VK_FORMAT_R5G5B5A1_UNORM_PACK16};
    case 0x98: return (VkFmt){VK_FORMAT_B8G8R8A8_UNORM, 0, 1};
    case 0x99: return (VkFmt){VK_FORMAT_B8G8R8A8_UNORM};
    case 0x9A: return (VkFmt){VK_FORMAT_B8G8R8A8_SRGB, 0, 1};
    case 0x9B: return (VkFmt){VK_FORMAT_B8G8R8A8_SRGB};
    default: return (VkFmt){VK_FORMAT_R8G8B8A8_UNORM};
    }
}

bool renderer_format_is_depth(uint32_t f) { return f >= 0x31 && f <= 0x36; }
bool renderer_format_has_stencil(uint32_t f) { return f == 0x31 || f == 0x35 || f == 0x36; }
VkFormat vk_format(uint32_t f) { return fmt_of(f).vf; }
bool renderer_format_alpha_one(uint32_t f) { return fmt_of(f).alpha_one; }

static VkImageAspectFlags aspect_of(uint32_t f) {
    if (f == 0x31) return VK_IMAGE_ASPECT_STENCIL_BIT;
    if (f == 0x35 || f == 0x36) return VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
    if (renderer_format_is_depth(f)) return VK_IMAGE_ASPECT_DEPTH_BIT;
    return VK_IMAGE_ASPECT_COLOR_BIT;
}

static bool format_supports(VkFormat f, VkFormatFeatureFlags want) {
    VkFormatProperties p;
    vkGetPhysicalDeviceFormatProperties(g_vk.phys, f, &p);
    return (p.optimalTilingFeatures & want) == want;
}

// ================================================================== output resolution / per-frame clears
// (The rules of LAS Recomp's Metal renderer.)
static float g_rs_x = 1, g_rs_y = 1;
static uint32_t g_rs_gen;  // a new one each time the scale changes: targets check whether they're scaled (tex_backend_for)
void renderer_set_scale(float sx, float sy) {
    if (sx != g_rs_x || sy != g_rs_y) g_rs_gen++;
    g_rs_x = sx, g_rs_y = sy;
}

// HDR output (hdr.c), set at each present like the scale: the game's full-size 8-bit sRGB render targets - the one
// it tonemaps into and draws its visor, anti-aliasing and HUD on, which it presents, and its anti-aliasing's copy -
// are RGBA16F instead, so the tonemapper's highlights past 1 survive to the present. Both hold linear light (an sRGB
// target's shaders write linear values, and blending is linear), so nothing else changes. The smaller ones (the
// half-size average of the picture the visor glass dims by) stay as they are.
static bool g_hdr_targets;
void renderer_set_hdr(bool on) { g_hdr_targets = on; }
static bool hdr_target(const NvnTexture *t, const TexBackend *b) {
    return g_hdr_targets && b->scalable && t->format == 0x38 && t->width >= 1280 && t->samples <= 1 && t->levels <= 1;
}
uint64_t renderer_present_count(void);

// The game's 16:9 render targets drawn at the output resolution - but not the quarter-size ones and smaller (under
// 480 wide: the 1600x900 frame's 400x225 to 50x28), or half-size ones (800x450, under 960 wide) when rendering below
// 900p (a scale under 1; in a window taller than 16:9 its width's is the lower one): its glow (bloom), exposure and fog/lighting chains, whose blurs step a texel of the game's size
// at a time. Scaled, each step skipped texels, breaking into a grid (2160p frigate lights; sub-900p fog/lighting,
// issue #104); at the game's size they're what the Switch draws. (test) LARECOMP_SCALE_SMALL=1: scaled as before.
static bool tex_scalable(const NvnTexture *t) {
    static int off = -1, small = -1;
    if (off < 0) off = getenv("LARECOMP_NO_SCALE") != NULL, small = getenv("LARECOMP_SCALE_SMALL") != NULL;
    if (off || t->target != 1 || t->samples > 1 || !(t->flags & 8) || t->width < 32 || t->height < 16) return false;
    float a = (float)t->width / (float)t->height;
    if (a <= 1.74f || a >= 1.81f || ((t->width < 480 || (t->width < 960 && fminf(g_rs_x, g_rs_y) < 0.99f)) && !small)) {
        static int said;
        if (t->width >= 480 && t->width < 960 && a > 1.74f && a < 1.81f && !small && said < 4)
            said++, LOG("[scale] %ux%u target kept at the game's size (half-size, below 900p: issue #104)\n", t->width,
                        t->height);
        return false;
    }
    return true;
}

bool renderer_texture_first_write(NvnTexture *t) {
    TexBackend *b = t ? (TexBackend *)t->backend : NULL;
    uint64_t total_frames = renderer_present_count();
    if (!b || !b->presented || (b->sx == b->sy) || b->touched_frame == total_frames + 1) return false;
    b->touched_frame = total_frames + 1;
    return true;
}

static uint32_t g_level_gen = 1;
void vk_level_change_check(void) {
    extern const char *game_level_name(void);
    static char last[64];
    const char *lv = game_level_name();
    if (strncmp(lv, last, sizeof last - 1) != 0) {
        strlcpy(last, lv, sizeof last);
        if (getenv("LARECOMP_CLEAR_ALL_LEVELS")) g_level_gen++;
    }
}

bool renderer_texture_frame_fresh(NvnTexture *t) {
    static int on = -1;
    if (on < 0) on = getenv("LARECOMP_NO_FRAME_CLEAR") == NULL;
    TexBackend *b = t ? (TexBackend *)t->backend : NULL;
    uint64_t total_frames = renderer_present_count();
    if (!on || !b || !b->scalable || b->frame_cleared == total_frames + 1) return false;
    b->frame_cleared = total_frames + 1;
    return true;
}

bool renderer_texture_level_fresh(NvnTexture *t) {
    TexBackend *b = t ? (TexBackend *)t->backend : NULL;
    static int keep = -1;
    if (keep < 0) keep = getenv("LARECOMP_KEEP_TARGETS") != NULL;
    if (!b || keep || b->level_gen == g_level_gen) return false;
    if (!b->scalable) { b->level_gen = g_level_gen; return false; }
    bool fresh = b->level_gen != 0;
    b->level_gen = g_level_gen;
    return fresh;
}

void renderer_texture_mark_presented(NvnTexture *t) {
    TexBackend *b = t ? (TexBackend *)t->backend : NULL;
    if (b) b->presented = true;
}

bool renderer_texture_presented(NvnTexture *t) {
    TexBackend *b = t ? (TexBackend *)t->backend : NULL;
    return b && b->presented;
}

void renderer_texture_scale(NvnTexture *t, float *sx, float *sy) {
    TexBackend *b = t ? (TexBackend *)t->backend : NULL;
    if (b && b->scalable) { *sx = b->sx; *sy = b->sy; }
    else { *sx = 1; *sy = 1; }
}

// ================================================================== images
void vk_image_init_layout(VkCommandBuffer cb, VkImage img, VkImageAspectFlags aspect) {
    VkImageMemoryBarrier2 b = {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
                               .srcStageMask = VK_PIPELINE_STAGE_2_NONE, .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                               .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT,
                               .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED, .newLayout = VK_IMAGE_LAYOUT_GENERAL, .image = img,
                               .subresourceRange = {aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS},
                               .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED};
    VkDependencyInfo di = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = 1, .pImageMemoryBarriers = &b};
    vkCmdPipelineBarrier2(cb, &di);
}

// Images destroyed by the guest are kept until the submissions that may use them have completed.
typedef struct { VkImage img; VmaAllocation mem; VkImageView view; VkBuffer buf; uint64_t seq; } Dead;  // (buf: staging)
static Dead *dead;
static int ndead, cap_dead;
static void views_forget(TexBackend *b);

void vk_collect_dead(void) {
    uint64_t done = vk_completed_seq();
    int k = 0;
    for (int i = 0; i < ndead; i++) {
        if (dead[i].seq > done) { dead[k++] = dead[i]; continue; }
        if (dead[i].view) vkDestroyImageView(g_vk.dev, dead[i].view, NULL);
        else if (dead[i].buf) vmaDestroyBuffer(g_vk.vma, dead[i].buf, dead[i].mem);
        else vmaDestroyImage(g_vk.vma, dead[i].img, dead[i].mem);
    }
    ndead = k;
}

// Textures first used for sampling (loaded ones, not render targets) suballocate from VMA's memory blocks even where the
// driver prefers a dedicated allocation (NVIDIA, for any image that could be a color attachment): those dedicated
// vkAllocateMemory calls took 14-42 ms each on the render thread while a room loaded (on a save's load, 91 ms of the
// frame). The same memory type vmaCreateImage would take; an image that requires its own allocation still gets one.
static VkResult create_sampled_image(const VkImageCreateInfo *ci, const VmaAllocationCreateInfo *ai, TexBackend *b) {
    VkResult r = vkCreateImage(g_vk.dev, ci, NULL, &b->image);
    if (r != VK_SUCCESS) return r;
    VkImageMemoryRequirementsInfo2 ri = {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2, .image = b->image};
    VkMemoryDedicatedRequirements dr = {.sType = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS};
    VkMemoryRequirements2 mr = {.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2, .pNext = &dr};
    vkGetImageMemoryRequirements2(g_vk.dev, &ri, &mr);
    uint32_t type;
    if (dr.requiresDedicatedAllocation || vmaFindMemoryTypeIndexForImageInfo(g_vk.vma, ci, ai, &type) != VK_SUCCESS ||
        !(mr.memoryRequirements.memoryTypeBits & 1u << type)) {
        vkDestroyImage(g_vk.dev, b->image, NULL);
        return VK_ERROR_UNKNOWN;
    }
    VmaAllocationCreateInfo one = {.memoryTypeBits = 1u << type};
    r = vmaAllocateMemory(g_vk.vma, &mr.memoryRequirements, &one, &b->mem, NULL);
    if (r == VK_SUCCESS) r = vmaBindImageMemory(g_vk.vma, b->mem, b->image);
    if (r != VK_SUCCESS) {
        if (b->mem) vmaFreeMemory(g_vk.vma, b->mem);
        vkDestroyImage(g_vk.dev, b->image, NULL);
        b->mem = NULL;
    }
    return r;
}

// Video memory by kind, what the images were given: the "[vram]" line (vk_vram_note) says where it went whenever the
// total moved by 256 MB - running out of it on a 3 GB card in the frigate (#201) and an integrated GPU (#202)
enum { VRAM_ASTC, VRAM_TARGET, VRAM_TEX, VRAM_KINDS };
static int64_t g_vram[VRAM_KINDS], g_vram_packed, g_vram_host;
static void vram_count(TexBackend *b, int kind, uint64_t packed) {
    VmaAllocationInfo inf;
    vmaGetAllocationInfo(g_vk.vma, b->mem, &inf);
    const VkPhysicalDeviceMemoryProperties *mp;
    vmaGetMemoryProperties(g_vk.vma, &mp);
    b->vram_size = inf.size, b->vram_kind = (uint8_t)kind, b->vram_packed = kind == VRAM_ASTC ? packed : 0;
    b->vram_host = !(mp->memoryHeaps[mp->memoryTypes[inf.memoryType].heapIndex].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT);
    g_vram[kind] += (int64_t)b->vram_size, g_vram_packed += (int64_t)b->vram_packed;
    if (b->vram_host) g_vram_host += (int64_t)b->vram_size;
}
static void vram_uncount(TexBackend *b) {
    if (!b->vram_size) return;
    g_vram[b->vram_kind] -= (int64_t)b->vram_size, g_vram_packed -= (int64_t)b->vram_packed;
    if (b->vram_host) g_vram_host -= (int64_t)b->vram_size;
    b->vram_size = b->vram_packed = 0, b->vram_host = false;
}
void vk_vram_note(void) {  // (exec.c renderer_stats, once per stats interval)
    static int64_t last = -1;
    int64_t total = g_vram[VRAM_ASTC] + g_vram[VRAM_TARGET] + g_vram[VRAM_TEX];
    if (last >= 0 && llabs(total - last) < (256ll << 20)) return;
    last = total;
    // (the device-local heaps: the driver's count for this process, the allocator's blocks, what's handed out of them -
    // images here, the rest buffers; the driver's count past the blocks is outside the allocator: the swapchain, the
    // game's memory imported for the GPU, the driver's own)
    const VkPhysicalDeviceMemoryProperties *mp;
    vmaGetMemoryProperties(g_vk.vma, &mp);
    VmaBudget bud[VK_MAX_MEMORY_HEAPS];
    vmaGetHeapBudgets(g_vk.vma, bud);
    uint64_t usage = 0, blocks = 0, given = 0;
    for (uint32_t i = 0; i < mp->memoryHeapCount; i++)
        if (mp->memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT)
            usage += bud[i].usage, blocks += bud[i].statistics.blockBytes, given += bud[i].statistics.allocationBytes;
    int64_t img_dev = total - g_vram_host;
    extern uint64_t vk_vcache_bytes(void);
    LOG("[vram] video memory %llu MB: allocator blocks %llu MB (images %lld MB, buffers %lld MB of which the vertex cache %llu "
        "MB, free %llu MB), outside the allocator %lld MB. Images %lld MB: ASTC textures unpacked to RGBA8 %lld MB (packed %lld MB), render targets %lld MB, "
        "other textures %lld MB, in system memory %lld MB\n", (unsigned long long)(usage >> 20), (unsigned long long)(blocks >> 20),
        (long long)(img_dev >> 20), (long long)(((int64_t)given - img_dev) >> 20), (unsigned long long)(vk_vcache_bytes() >> 20),
        (unsigned long long)((blocks - given) >> 20),
        (long long)(((int64_t)usage - (int64_t)blocks) >> 20), (long long)(total >> 20), (long long)(g_vram[VRAM_ASTC] >> 20),
        (long long)(g_vram_packed >> 20), (long long)(g_vram[VRAM_TARGET] >> 20), (long long)(g_vram[VRAM_TEX] >> 20),
        (long long)(g_vram_host >> 20));
}

static void create_image(NvnTexture *t, TexBackend *b, bool render) {
    VkFmt mf = fmt_of(t->format);
    b->sx = b->scalable ? g_rs_x : 1;
    b->sy = b->scalable ? g_rs_y : 1;
    uint32_t tw = t->width ? t->width : 1, th = t->height ? t->height : 1;
    if (b->scalable) {
        tw = (uint32_t)lroundf(tw * b->sx); th = (uint32_t)lroundf(th * b->sy);
        if (tw < 1) tw = 1;
        if (th < 1) th = 1;
    }
    VkImageType type = VK_IMAGE_TYPE_2D;
    uint32_t layers = 1, depth = 1;
    switch (t->target) {
    case 0: type = VK_IMAGE_TYPE_1D; th = 1; break;
    case 2: type = VK_IMAGE_TYPE_3D; depth = t->depth ? t->depth : 1; break;
    case 3: type = VK_IMAGE_TYPE_1D; layers = t->height ? t->height : 1; th = 1; break;
    case 4: case 6: layers = t->depth ? t->depth : 1; break;
    case 8: layers = 6; break;
    case 9: layers = t->depth ? t->depth : 6; break;
    default: break;
    }
    uint32_t levels = t->levels ? t->levels : 1;
    {   // never more levels than the size allows (scaled targets, odd guest values)
        uint32_t m = 1, sz = tw > th ? tw : th;
        if (depth > sz) sz = depth;
        while (sz > 1) { sz >>= 1; m++; }
        if (levels > m) levels = m;
    }
    uint32_t samples = t->samples > 1 ? t->samples : 1;
    if (samples > 1) levels = 1;
    VkFormat vf = mf.vf;
    b->hdr = hdr_target(t, b);
    if (b->hdr) vf = VK_FORMAT_R16G16B16A16_SFLOAT;
    VkFormatFeatureFlags need = VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | VK_FORMAT_FEATURE_TRANSFER_DST_BIT;
    b->astc_bw = b->astc_bh = 0;
    if (!format_supports(vf, need)) {
        bool astc = vf >= VK_FORMAT_ASTC_4x4_UNORM_BLOCK && vf <= VK_FORMAT_ASTC_12x12_SRGB_BLOCK;
        const FormatInfo *fi = t->layout.fmt;
        if (astc && fi && fi->bpb == 16) {  // desktop GPUs: decoded on the CPU into an RGBA8 image of the same color space
            b->astc_bw = fi->bw;
            b->astc_bh = fi->bh;
            b->astc_srgb = t->format >= 0x87;
            vf = b->astc_srgb ? VK_FORMAT_R8G8B8A8_SRGB : VK_FORMAT_R8G8B8A8_UNORM;
        } else {
            static int nlog;
            if (nlog++ < 20) LOG("[vk] format %d (nvn %#x) not supported: RGBA8 instead\n", vf, t->format);
            vf = VK_FORMAT_R8G8B8A8_UNORM;
        }
    }
    bool depthfmt = renderer_format_is_depth(t->format);
    VkImageUsageFlags usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    if (depthfmt) usage |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
    else if (format_supports(vf, VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT)) usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if (!depthfmt && format_supports(vf, VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT)) usage |= VK_IMAGE_USAGE_STORAGE_BIT;  // (SUST)
    VkImageCreateFlags flags = 0;
    if (!depthfmt) flags |= VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT;  // format views (NVN texture views, raw sRGB views)
    if (type == VK_IMAGE_TYPE_2D && layers >= 6 && tw == th && samples == 1) flags |= VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT;
    VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .flags = flags, .imageType = type, .format = vf,
                            .extent = {tw, th, depth}, .mipLevels = levels, .arrayLayers = layers,
                            .samples = (VkSampleCountFlagBits)samples, .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = usage,
                            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED};
    VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    VkResult r = render ? VK_ERROR_UNKNOWN : create_sampled_image(&ci, &ai, b);
    if (r != VK_SUCCESS) r = vmaCreateImage(g_vk.vma, &ci, &ai, &b->image, &b->mem, NULL);
    {   // LARECOMP_VK_IMAGE_FAIL=<n>: the n-th image made finds no memory, once (a test of what follows)
        static long fail_at = -1, made;
        if (fail_at < 0) fail_at = getenv("LARECOMP_VK_IMAGE_FAIL") ? atol(getenv("LARECOMP_VK_IMAGE_FAIL")) : 0;
        if (r == VK_SUCCESS && ++made == fail_at) {
            vmaDestroyImage(g_vk.vma, b->image, b->mem);
            b->image = VK_NULL_HANDLE, b->mem = VK_NULL_HANDLE, r = VK_ERROR_OUT_OF_DEVICE_MEMORY;
        }
    }
    if (r == VK_ERROR_OUT_OF_DEVICE_MEMORY || r == VK_ERROR_OUT_OF_HOST_MEMORY) {
        // No memory for it, in video memory or out of it (a 3 GB card in the frigate, #201; an integrated GPU, #202):
        // the vertex cache's copies go (exec.c), the GPU is waited for and the images the game let go are freed, then
        // once more
        extern uint64_t vk_vcache_trim(void);
        uint64_t freed = vk_vcache_trim();
        vk_collect_dead();
        r = vmaCreateImage(g_vk.vma, &ci, &ai, &b->image, &b->mem, NULL);
        LOG("[vram] no memory for a %ux%u texture: the vertex cache gave back %llu MB and textures let go were freed - %s\n",
            tw, th, (unsigned long long)freed, r == VK_SUCCESS ? "it fits now" : "still none");
    }
    if (r != VK_SUCCESS) {
        LOG("[vk] image creation failed (%d): nvn fmt %#x %ux%ux%u target %u\n", r, t->format, t->width, t->height, t->depth, t->target);
        ci.format = vf = VK_FORMAT_R8G8B8A8_UNORM;
        ci.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                   VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        ci.flags &= ~VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT;
        r = vmaCreateImage(g_vk.vma, &ci, &ai, &b->image, &b->mem, NULL);
        if (r == VK_ERROR_OUT_OF_DEVICE_MEMORY || r == VK_ERROR_OUT_OF_HOST_MEMORY)
            FATAL("out of memory for the game's textures (a %ux%u one, error %d): the graphics card's memory and the "
                  "system's are full. A lower Resolution (Graphics) or closing other programs leaves more\n", tw, th, r);
        VK_CHECK(r);
        depthfmt = false;
    }
    b->format = vf;
    vram_count(b, b->astc_bw ? VRAM_ASTC : render || b->scalable ? VRAM_TARGET : VRAM_TEX, tegra_total_size(&t->layout));
    b->width = tw; b->height = th; b->depth = depth; b->layers = layers; b->levels = levels; b->samples = samples;
    b->aspect = depthfmt ? aspect_of(t->format) : VK_IMAGE_ASPECT_COLOR_BIT;
    b->base_type = type == VK_IMAGE_TYPE_1D ? (layers > 1 ? VK_IMAGE_VIEW_TYPE_1D_ARRAY : VK_IMAGE_VIEW_TYPE_1D)
                 : type == VK_IMAGE_TYPE_3D ? VK_IMAGE_VIEW_TYPE_3D
                 : t->target == 8 ? VK_IMAGE_VIEW_TYPE_CUBE : t->target == 9 ? VK_IMAGE_VIEW_TYPE_CUBE_ARRAY
                 : layers > 1 || t->target == 4 || t->target == 6 ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
    VkCommandBuffer icb = vk_upload_cmd();
    vk_image_init_layout(icb, b->image, b->aspect);
    bool cleared = false;
    if (depthfmt) {
        // New depth / stencil images start zeroed (as fresh memory reads on Apple GPUs). The game builds its depth
        // pyramid with depth-only copies, so the stencil of those images was never written: whatever the memory
        // held, different per image and per run, then failed or passed the depth-of-field passes' stencil test in
        // patches (flicker that came and went between runs, every other frame, below 1x internal resolution).
        VkClearDepthStencilValue zero = {0.0f, 0};
        VkImageSubresourceRange rg = {b->aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
        vkCmdClearDepthStencilImage(icb, b->image, VK_IMAGE_LAYOUT_GENERAL, &zero, 1, &rg);
        cleared = true;
    } else if (!(vf >= VK_FORMAT_BC1_RGB_UNORM_BLOCK && vf <= VK_FORMAT_ASTC_12x12_SRGB_BLOCK) && samples == 1) {
        // Color images too: a level or layer nothing writes (the cube faces a geometry shader picks, before that
        // was emulated) read uninitialized memory - garbage colors over whole rooms. (Compressed formats can't
        // be cleared; they are uploaded whole.)
        VkClearColorValue zero = {0};
        VkImageSubresourceRange rg = {VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
        vkCmdClearColorImage(icb, b->image, VK_IMAGE_LAYOUT_GENERAL, &zero, 1, &rg);
        cleared = true;
    }
    if (cleared) {
        VkCommandBuffer cb = icb;
        VkMemoryBarrier2 mb = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, .srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                               .srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT, .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                               .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
        VkDependencyInfo di = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &mb};
        vkCmdPipelineBarrier2(cb, &di);
    }
}

static void defer(Dead d) {
    if (ndead == cap_dead) { cap_dead = cap_dead ? cap_dead * 2 : 256; dead = realloc(dead, cap_dead * sizeof *dead); }
    d.seq = vk_pending_seq();
    dead[ndead++] = d;
}

void vk_defer_image(VkImage img, VmaAllocation mem) { defer((Dead){.img = img, .mem = mem}); }

void vk_dl_note_upload(void *img, uint32_t w, uint32_t h, uint32_t lv);  // (exec.c: LARECOMP_VK_DEVLOST_TRACE)

static uint32_t level_w(const TexBackend *b, uint32_t lv) { uint32_t v = b->width >> lv; return v ? v : 1; }
static uint32_t level_h(const TexBackend *b, uint32_t lv) { uint32_t v = b->height >> lv; return v ? v : 1; }

static void destroy_image(TexBackend *b) {
    views_forget(b);
    vram_uncount(b);
    if (b->image || b->mem) defer((Dead){.img = b->image, .mem = b->mem});  // (never the same allocation twice)
    b->image = VK_NULL_HANDLE;
    b->mem = VK_NULL_HANDLE;
}

// Live game textures: an in-place reboot (vk_textures_reset) destroys them all.
static NvnTexture **g_live;
static int g_nlive, g_cap_live;
static int g_nimages;  // TexBackends (images) alive
int vk_live_textures(void) { return g_nlive; }
int vk_live_images(void) { return g_nimages; }

static void live_add(NvnTexture *t) {
    if (g_nlive == g_cap_live) { g_cap_live = g_cap_live ? g_cap_live * 2 : 1024; g_live = realloc(g_live, g_cap_live * sizeof *g_live); }
    g_live[g_nlive++] = t;
    t->live_slot = g_nlive;
}
static void live_remove(NvnTexture *t) {
    if (!t->live_slot) return;
    NvnTexture *last = g_live[--g_nlive];
    g_live[t->live_slot - 1] = last;
    last->live_slot = t->live_slot;
    t->live_slot = 0;
}

// The game makes several texture objects over one allocation: MPR renders its refraction mip chain (the blue doors'
// shield samples it) one level per object and samples it through yet another. Each with an image of its own, the
// levels never met. Objects with the same storage and shape now share one image; other aliasing (another format or
// size over the same memory) still gets separate images.
#define SHARE_TAB 4096
static TexBackend *share_tab[SHARE_TAB];
static uint32_t share_slot(uint64_t addr) { return (uint32_t)((addr >> 9) * 0x9E3779B97F4A7C15ull >> 52) & (SHARE_TAB - 1); }

// gpu_write: t's first use writes it (a render target, a copy or dispatch destination).
static TexBackend *share_find(const NvnTexture *t, TexBackend *key_out, bool gpu_write) {
    static int off = -1;
    if (off < 0) off = getenv("LARECOMP_NO_TEX_SHARE") != NULL;  // (debug) every texture object its own image
    memset(&key_out->key, 0, sizeof key_out->key);  // (compared with memcmp)
    key_out->shared = false;
    if (off || !t->addr || t->target == 10 || (t->flags & 2) || (t->pool && (t->pool->flags & NVN_POOL_VIRTUAL))) return NULL;
    // GPU-written images only: a texture loaded from disc into memory an older texture object of the same shape
    // still covers must get its own image and upload (sharing left stale and half-updated texels: garbage
    // textures in the room after the first door). Compressed formats are never render targets.
    // The other way round joins: an object about to be rendered into takes over an uploaded image of its shape (that
    // image becomes GPU-written). MPR samples its reflection probe blend target (the arm cannon's and Samus's
    // reflections between two probes) through an object made, and uploaded from memory, before the blend first
    // renders: with an image of its own the blend never reached it - black reflections (user 2026-10-23).
    const FormatInfo *fi = nvn_format_info(t->format);
    if (!fi || fi->bw > 1 || fi->bh > 1) return NULL;
    key_out->key.addr = t->addr;
    key_out->key.stride = t->stride;
    key_out->key.target = t->target;
    key_out->key.scalable = tex_scalable(t);  // (flags differ between the objects; only this depends on them)
    key_out->key.width = t->width;
    key_out->key.height = t->height;
    key_out->key.depth = t->depth;
    key_out->key.levels = t->levels;
    key_out->key.format = t->format;
    key_out->key.samples = t->samples;
    key_out->shared = true;
    for (TexBackend *b = share_tab[share_slot(t->addr)]; b; b = b->share_next) {
        if (memcmp(&b->key, &key_out->key, sizeof b->key)) continue;
        if (gpu_write || !(b->uploaded && !b->gpu_owned)) return b;
        static int log_share = -1;
        if (log_share < 0) log_share = getenv("LARECOMP_LOG_TEX_SHARE") != NULL;
        if (log_share)
            LOG("[share] frame %llu %p @%llx %ux%u f%#x target %u: an uploaded image of that shape not joined\n",
                (unsigned long long)renderer_present_count(), (void *)t, (unsigned long long)t->addr, t->width, t->height,
                t->format, t->target);
    }
    return NULL;
}
static void share_unlink(TexBackend *b) {
    if (!b->shared) return;
    for (TexBackend **p = &share_tab[share_slot(b->key.addr)]; *p; p = &(*p)->share_next)
        if (*p == b) { *p = b->share_next; break; }
    b->shared = false;
}

static TexBackend *tex_backend_for(NvnTexture *t, bool gpu_write) {
    TexBackend *b = t->backend;
    if (b) {
        // the output resolution changed: a half-size target crossing 900p is scaled from now on, or no longer
        // (tex_scalable) - checked once per change, not at every use
        if (b->rs_gen != g_rs_gen) {
            b->rs_gen = g_rs_gen;
            bool sc = tex_scalable(t);
            if (sc != b->scalable) {
                b->scalable = sc;
                destroy_image(b);
                create_image(t, b, true);
                return b;
            }
        }
        // output resolution changed, or HDR output turned on or off: reallocate
        if (b->scalable && (b->sx != g_rs_x || b->sy != g_rs_y || b->hdr != hdr_target(t, b))) {
            if (b->hdr != hdr_target(t, b))
                LOG("[hdr] frame %llu: %p %ux%u f%#x made %s\n", (unsigned long long)renderer_present_count(), (void *)t,
                    t->width, t->height, t->format, b->hdr ? "RGBA8 again" : "RGBA16F");
            destroy_image(b);
            create_image(t, b, true);
        }
        return b;
    }
    vk_collect_dead();
    TexBackend key;
    b = share_find(t, &key, gpu_write);
    if (b) {
        static int log_share = -1;
        if (log_share < 0) log_share = getenv("LARECOMP_LOG_TEX_SHARE") != NULL;
        if (log_share)
            LOG("[share] frame %llu %p joins @%llx %ux%u f%#x flags %#x levels %u: refs %d, %s%s\n",
                (unsigned long long)renderer_present_count(), (void *)t, (unsigned long long)t->addr, t->width, t->height,
                t->format, t->flags, t->levels, b->refs, b->gpu_owned ? "gpu" : "", b->uploaded ? " uploaded" : "");
        b->refs++;
    } else {
        b = calloc(1, sizeof *b);
        b->scalable = tex_scalable(t);
        b->rs_gen = g_rs_gen;
        extern uint64_t prof_up_ns, prof_img_ns;
        uint64_t pt0 = prof_up_ns != ~0ull ? SDL_GetTicksNS() : 0;
        create_image(t, b, gpu_write || b->scalable);
        if (pt0) prof_img_ns += SDL_GetTicksNS() - pt0;
        b->refs = 1;
        g_nimages++;
        if (key.shared) {
            b->key = key.key;
            b->shared = true;
            uint32_t s = share_slot(t->addr);
            b->share_next = share_tab[s];
            share_tab[s] = b;
        }
    }
    t->backend = b;
    live_add(t);
    return b;
}
static TexBackend *tex_backend(NvnTexture *t) { return tex_backend_for(t, false); }

static void late_forget(TexBackend *b);
void backend_texture_destroyed(NvnTexture *t) {
    TexBackend *b = t->backend;
    if (b) {
        extern void vk_alias_texture_destroyed(NvnTexture *t);  // (exec.c copy aliases: a source's contents handed over)
        vk_alias_texture_destroyed(t);
        live_remove(t);
        if (--b->refs == 0) {
            g_nimages--;
            share_unlink(b);
            texmods_release(b->mod_img);
            texmods_forget(b);
            late_forget(b);
            destroy_image(b);
            free(b->pending_rgba);
            free(b->sparse);
            free(b->pg_addr), free(b->pg_hash), free(b->pg_dirty);
            free(b);
        }
    }
    t->backend = NULL;
}

// Reboot (device.c backend_reset; GPU idle): every game texture and its views go.
void vk_textures_reset(void) {
    int n = g_nlive;
    extern void vk_alias_reset(void);
    vk_alias_reset();
    while (g_nlive > 0) backend_texture_destroyed(g_live[g_nlive - 1]);
    vk_collect_dead();
    LOG("[vk] reboot: %d textures released\n", n);
}

// ================================================================== uploads
static uint64_t full_hash_budget, full_hash_budget_frame;

// Four independent lanes (one serial multiply chain ran at ~1.5 bytes/cycle; dynamic textures are hashed every
// frame). Values are only compared within a run.
static uint64_t hash_full(const uint8_t *p, uint64_t n) {
    uint64_t h0 = 0x9E3779B97F4A7C15ull ^ n, h1 = 0xC2B2AE3D27D4EB4Full, h2 = 0x165667B19E3779F9ull, h3 = 0x27D4EB2F165667C5ull;
    uint64_t i = 0;
    for (; i + 32 <= n; i += 32) {
        uint64_t v[4];
        memcpy(v, p + i, 32);
        h0 = (h0 ^ v[0]) * 0x100000001B3ull; h0 ^= h0 >> 29;
        h1 = (h1 ^ v[1]) * 0x100000001B3ull; h1 ^= h1 >> 29;
        h2 = (h2 ^ v[2]) * 0x100000001B3ull; h2 ^= h2 >> 29;
        h3 = (h3 ^ v[3]) * 0x100000001B3ull; h3 ^= h3 >> 29;
    }
    uint64_t h = h0 ^ (h1 * 0x9E3779B97F4A7C15ull) ^ (h2 * 0xC2B2AE3D27D4EB4Full) ^ (h3 * 0x165667B19E3779F9ull);
    for (; i < n; i++) h = (h ^ p[i]) * 0x100000001B3ull;
    return h ^ (h >> 31);
}

static uint64_t fnv_sample(const uint8_t *p, uint64_t n) {
    uint64_t h = 1469598103934665603ull;
    uint64_t step = n > 4096 ? n / 4096 : 1;
    for (uint64_t i = 0; i < n; i += step) { h ^= p[i]; h *= 1099511628211ull; }
    return h ^ n;
}

static pthread_mutex_t pending_lock = PTHREAD_MUTEX_INITIALIZER;

static void upload_pending(TexBackend *b) {
    pthread_mutex_lock(&pending_lock);
    void *px = b->pending_rgba;
    uint32_t w = b->pending_w, h = b->pending_h, stride = b->pending_stride;
    b->pending_rgba = NULL;
    pthread_mutex_unlock(&pending_lock);
    if (!px) return;
    if (w > b->width) w = b->width;
    if (h > b->height) h = b->height;
    VkSpan s = vk_transient_copy(px, (uint64_t)stride * h, 16);
    free(px);
    VkBufferImageCopy rg = {.bufferOffset = s.off, .bufferRowLength = stride / 4,
                            .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .imageExtent = {w, h, 1}};
    VkCommandBuffer cb = vk_upload_cmd();
    vk_dl_note_upload((void *)b->image, rg.imageExtent.width, rg.imageExtent.height, rg.imageSubresource.mipLevel);
                vkCmdCopyBufferToImage(cb, s.buf, b->image, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
}

// Sparse textures (storage in a virtual pool, objects.c nvnMemoryPoolMapVirtual): may the bytes have changed since
// the last gather? 0 no, 1 yes, -1 unknown (mapped pages the write tracking doesn't cover).
static int sparse_changed(NvnTexture *t, TexBackend *b, uint64_t total, uint64_t frame) {
    extern int vk_pages_changed(uint64_t addr, uint64_t size, uint32_t since, uint32_t *now);
    NvnPool *p = t->pool;
    if (!p->pages) return 0;  // nothing mapped yet
    int ch = b->sparse_gen != p->map_gen;
    b->sparse_gen = p->map_gen;
    if (ch) b->sparse_hot = frame + 64;  // (the game fills the pages it just mapped: upload_texture)
    uint32_t now = b->wgen, since = b->wgen;
    for (uint64_t o = t->pool_offset & ~(uint64_t)(NVN_SPARSE_PAGE - 1); o < t->pool_offset + total; o += NVN_SPARSE_PAGE) {
        uint64_t a = p->pages[o / NVN_SPARSE_PAGE];
        if (!a) continue;
        int c = vk_pages_changed(a, NVN_SPARSE_PAGE, since, &now);
        if (c < 0 && ch == 0) ch = -1;
        if (c > 0) ch = 1;
        if (c && b->pg_dirty) b->pg_dirty[(o - (t->pool_offset & ~(uint64_t)(NVN_SPARSE_PAGE - 1))) / NVN_SPARSE_PAGE] = 1;
    }
    b->wgen = now;
    return ch;
}

// Without write tracking (Linux, macOS; sparse_changed -1) a sample of the mapped bytes, read in place, decides
// whether to look closer: 8-byte words at least 8 to a page (unmapped: zero). Gathering and hashing every sparse
// texture whole at each check cost ~5 ms a frame on an i9 in the Landing Site - several times that on a Steam Deck.
static uint64_t sparse_sample(NvnTexture *t, uint64_t total) {
    NvnPool *p = t->pool;
    uint64_t h = 1469598103934665603ull, step = total / 4096;
    if (step > NVN_SPARSE_PAGE / 8) step = NVN_SPARSE_PAGE / 8;
    step = step < 8 ? 8 : step & ~7ull;
    for (uint64_t o = 0; o + 8 <= total; o += step) {
        uint64_t v = (t->pool_offset + o) & ~7ull, a = p->pages ? p->pages[v / NVN_SPARSE_PAGE] : 0, w = 0;
        if (a) memcpy(&w, (const void *)(uintptr_t)(a + v % NVN_SPARSE_PAGE), 8);
        h = (h ^ w) * 1099511628211ull;
    }
    return h ^ total;
}

// ... the closer look: the mapped pages' bytes hashed where they are (no gather, unmapped pages skipped - a mapping
// change is seen by sparse_changed). *bytes: how many that was.
static uint64_t sparse_mapped_hash(NvnTexture *t, uint64_t total, uint64_t *bytes) {
    NvnPool *p = t->pool;
    uint64_t h = 0x9E3779B97F4A7C15ull ^ total, n = 0;
    for (uint64_t o = 0; o < total;) {
        uint64_t v = t->pool_offset + o, in = v % NVN_SPARSE_PAGE, len = NVN_SPARSE_PAGE - in;
        if (len > total - o) len = total - o;
        uint64_t a = p->pages ? p->pages[v / NVN_SPARSE_PAGE] : 0;
        if (a) {
            h = (h ^ hash_full((const uint8_t *)(uintptr_t)(a + in), len) ^ o) * 0x100000001B3ull;
            n += len;
        }
        o += len;
    }
    *bytes = n;
    return h;
}

// ... and the bytes themselves: mapped pages copied, unmapped ones zero (what the hardware returns for them).
static const uint8_t *sparse_gather(NvnTexture *t, TexBackend *b, uint64_t total) {
    NvnPool *p = t->pool;
    if (!b->sparse) b->sparse = malloc(total);
    for (uint64_t o = 0; o < total;) {
        uint64_t v = t->pool_offset + o, in = v % NVN_SPARSE_PAGE, n = NVN_SPARSE_PAGE - in;
        if (n > total - o) n = total - o;
        uint64_t a = p->pages ? p->pages[v / NVN_SPARSE_PAGE] : 0;
        if (a) memcpy(b->sparse + o, (const void *)(uintptr_t)(a + in), n);
        else memset(b->sparse + o, 0, n);
        o += n;
    }
    return b->sparse;
}

// Sparse 3D textures (the lighting volumes: 512x192x784 BC1 / BC6H, 37 / 73 MB virtual with 1-2 MB mapped) go up page
// by page. A 64 KB page holds whole blocks of one block row - a box of 32x16x16 compression blocks at 8 bytes - so a
// page mapped, unmapped, remapped or written since the last upload is deswizzled and copied into its box alone (an
// unmapped page's box: zero bytes, what the hardware reads there). (Boxes in compression blocks; texels for the copy.) The whole texture gathered, hashed, deswizzled and uploaded took 10-20 ms each at every mapping
// change: a room's lighting at its door, half a dozen of them on loading a save.
static bool sparse_by_page(NvnTexture *t, TexBackend *b, uint64_t total) {
    const FormatInfo *fi = t->layout.fmt;
    if (t->target != 2 || t->layout.levels != 1 || t->layout.layers > 1 || b->depth <= 1 || b->astc_bw) return false;
    if ((t->pool_offset | total) & (NVN_SPARSE_PAGE - 1)) return false;
    VkFmt mf = fmt_of(t->format);
    if (b->format != mf.vf || mf.expand_rgb) return false;
    LevelLayout l = tegra_level(&t->layout, 0);
    uint64_t block = 512ull << (l.block_height_log2 + l.block_depth_log2);
    uint32_t width_gobs = (l.wb * fi->bpb + 63) / 64;
    if (NVN_SPARSE_PAGE % block) return false;
    uint32_t per_page = (uint32_t)(NVN_SPARSE_PAGE / block);
    return width_gobs % per_page == 0 && (per_page * 64) % fi->bpb == 0;
}

static void upload_sparse_pages(NvnTexture *t, TexBackend *b, uint64_t total) {
    NvnPool *p = t->pool;
    const FormatInfo *fi = t->layout.fmt;
    LevelLayout l = tegra_level(&t->layout, 0);
    uint32_t bpb = fi->bpb, bh = l.block_height_log2, bd = l.block_depth_log2;
    uint64_t first = t->pool_offset / NVN_SPARSE_PAGE, npg = total / NVN_SPARSE_PAGE;
    uint32_t width_gobs = (l.wb * bpb + 63) / 64, gob_rows = 8u << bh, slab = 1u << bd;
    uint32_t blocks_y = (l.hb + gob_rows - 1) / gob_rows, per_page = (uint32_t)(NVN_SPARSE_PAGE / (512ull << (bh + bd)));
    uint32_t box_w = per_page * 64 / bpb;
    VkCommandBuffer cb = vk_upload_cmd();
    bool fresh = !b->pg_addr;
    if (fresh) {
        b->pg_addr = calloc(npg, sizeof *b->pg_addr);
        b->pg_hash = calloc(npg, sizeof *b->pg_hash);
        b->pg_dirty = calloc(npg, 1);
    }
    // unmapped pages' boxes: zero bytes (compressed images can't be cleared), one span read by one copy of them all
    VkSpan zero = {0};
    VkBufferImageCopy *zr = NULL;
    uint32_t nz = 0;
    for (uint64_t i = 0; i < npg; i++) {
        uint64_t a = p->pages ? p->pages[first + i] : 0, h = 0;
        bool up = fresh || a != b->pg_addr[i] || (a && b->pg_dirty[i]);
        b->pg_dirty[i] = 0;
        if (up && a) {
            h = hash_full((const uint8_t *)(uintptr_t)a, NVN_SPARSE_PAGE);
            if (!fresh && a == b->pg_addr[i] && h == b->pg_hash[i]) up = false;  // (written, but the same bytes)
        }
        b->pg_addr[i] = a, b->pg_hash[i] = h;
        if (!up) continue;
        uint64_t b0 = i * per_page;  // the page's first block: its box
        uint32_t x0 = (uint32_t)(b0 % width_gobs) * 64 / bpb, y0 = (uint32_t)(b0 / width_gobs % blocks_y) * gob_rows;
        uint32_t z0 = (uint32_t)(b0 / width_gobs / blocks_y) * slab;
        if (x0 >= l.wb || y0 >= l.hb || z0 >= l.d) continue;  // (the level's padding)
        uint32_t w = l.wb - x0 < box_w ? l.wb - x0 : box_w, hh = l.hb - y0 < gob_rows ? l.hb - y0 : gob_rows;
        uint32_t d = l.d - z0 < slab ? l.d - z0 : slab;
        VkSpan s = {0};
        if (a) {
            s = vk_transient((uint64_t)w * hh * d * bpb, 16);
            tegra_deswizzle_box((const uint8_t *)(uintptr_t)a, i * NVN_SPARSE_PAGE, s.ptr, x0, y0, z0, w, hh, d, l.wb, l.hb,
                                bpb, bh, bd);
        } else if (!zero.buf) {
            zero = vk_transient(NVN_SPARSE_PAGE, 16);
            memset(zero.ptr, 0, NVN_SPARSE_PAGE);
            zr = malloc(npg * sizeof *zr);
        }
        uint32_t tx = x0 * fi->bw, ty = y0 * fi->bh, tw = w * fi->bw, th = hh * fi->bh;  // (texels)
        VkBufferImageCopy rg = {.bufferOffset = a ? s.off : zero.off, .bufferRowLength = tw, .bufferImageHeight = th,
                                .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                                .imageOffset = {(int32_t)tx, (int32_t)ty, (int32_t)z0},
                                .imageExtent = {tw < l.w - tx ? tw : l.w - tx, th < l.h - ty ? th : l.h - ty, d}};
        if (a) vkCmdCopyBufferToImage(cb, s.buf, b->image, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
        else zr[nz++] = rg;
    }
    if (nz) vkCmdCopyBufferToImage(cb, zero.buf, b->image, VK_IMAGE_LAYOUT_GENERAL, nz, zr);
    free(zr);
    static int check = -1;  // (test) LARECOMP_SPARSE_CHECK=1: the volume put together from its pages' boxes, as against
    if (check < 0) check = getenv("LARECOMP_SPARSE_CHECK") != NULL;  // the whole texture gathered and deswizzled
    if (!check) return;
    uint64_t lin_sz = (uint64_t)l.wb * l.hb * l.d * bpb;
    uint8_t *whole = malloc(lin_sz), *boxes = calloc(1, lin_sz), *tmp = malloc(NVN_SPARSE_PAGE * 4);
    tegra_deswizzle(sparse_gather(t, b, total), whole, l.wb, l.hb, l.d, bpb, bh, bd);
    for (uint64_t i = 0; i < npg; i++) {
        uint64_t a = p->pages ? p->pages[first + i] : 0, b0 = i * per_page;
        uint32_t x0 = (uint32_t)(b0 % width_gobs) * 64 / bpb, y0 = (uint32_t)(b0 / width_gobs % blocks_y) * gob_rows;
        uint32_t z0 = (uint32_t)(b0 / width_gobs / blocks_y) * slab;
        if (!a || x0 >= l.wb || y0 >= l.hb || z0 >= l.d) continue;
        uint32_t w = l.wb - x0 < box_w ? l.wb - x0 : box_w, hh = l.hb - y0 < gob_rows ? l.hb - y0 : gob_rows;
        uint32_t d = l.d - z0 < slab ? l.d - z0 : slab;
        tegra_deswizzle_box((const uint8_t *)(uintptr_t)a, i * NVN_SPARSE_PAGE, tmp, x0, y0, z0, w, hh, d, l.wb, l.hb,
                            bpb, bh, bd);
        for (uint32_t z = 0; z < d; z++)
            for (uint32_t y = 0; y < hh; y++)
                memcpy(boxes + (((uint64_t)(z0 + z) * l.hb + y0 + y) * l.wb + x0) * bpb, tmp + ((uint64_t)z * hh + y) * w * bpb,
                       (uint64_t)w * bpb);
    }
    uint64_t diff = 0, mapped = 0;
    for (uint64_t i = 0; i < lin_sz; i++) diff += whole[i] != boxes[i];
    for (uint64_t i = 0; i < npg; i++) mapped += p->pages && p->pages[first + i];
    LOG("[sparse] check %ux%ux%u fmt %#x: %llu of %llu pages mapped, %llu of %llu bytes differ\n", l.w, l.h, l.d,
        t->format, (unsigned long long)mapped, (unsigned long long)npg, (unsigned long long)diff,
        (unsigned long long)lin_sz);
    free(whole), free(boxes), free(tmp);
}

uint64_t prof_tex_checks, prof_tex_samples, prof_tex_full, prof_tex_full_bytes, prof_tex_dyn, prof_tex_watch_skips;
// (debug) LARECOMP_BH_PROBE=1: for uploads whose height doesn't fill a power of two GOBs, level 0 decoded with each
// block height up to the one in use and scored - ASTC by its error blocks (only a wrong layout makes them),
// uncompressed by the mean difference between vertically adjacent bytes - to learn the driver's default rule.
// Once per texture address.
static void bh_probe(const uint8_t *src, const LevelLayout *l, uint32_t bpb, uint32_t abw, uint32_t abh, uint32_t fmt) {
    static int on = -1;
    if (on < 0) on = getenv("LARECOMP_BH_PROBE") != NULL;
    if (!on || l->hb <= 8) return;
    uint32_t g = (l->hb + 7) / 8;
    if (!(g & (g - 1)) && l->hb % 8 == 0) return;  // (fills its GOBs exactly: every rule agrees)
    static const uint8_t *seen[4096];
    static int nseen;
    for (int i = 0; i < nseen; i++) if (seen[i] == src) return;
    if (nseen < 4096) seen[nseen++] = src;
    bool astc = abw != 0, bc = !astc && (bpb == 8 || bpb == 16) && fmt >= 0x41 && fmt <= 0x50;
    if (!bc && bpb != 1 && bpb != 2 && bpb != 4 && bpb != 8 && !astc) return;
    uint32_t row = l->wb * bpb;
    uint8_t *lin = malloc((uint64_t)row * l->hb);
    uint8_t *rgba = astc ? malloc((uint64_t)l->w * l->h * 4) : NULL;
    char line[256];
    int n = snprintf(line, sizeof line, "[bh] %ux%u f%#x rows %u in use %u:", l->w, l->h, fmt, l->hb, l->block_height_log2);
    double best = 1e30;
    int besti = -1;
    // BC: every block height that fits the level's storage, scored by the all-zero blocks inside the image (a wrong
    // layout brings the padding's zeroes in; the right one leaves none - the Ruined Courtyard's 156x180 BC7 water mask)
    uint64_t width_gobs = ((uint64_t)row + 63) / 64, have = width_gobs * (512ull << l->block_height_log2) *
                          ((l->hb + (8u << l->block_height_log2) - 1) / (8u << l->block_height_log2));
    for (uint32_t bh = 0; bh <= (bc ? 4u : l->block_height_log2); bh++) {
        if (bc && width_gobs * (512ull << bh) * ((l->hb + (8u << bh) - 1) / (8u << bh)) > have) {
            n += snprintf(line + n, sizeof line - n, " -");
            continue;
        }
        tegra_deswizzle(src, lin, l->wb, l->hb, 1, bpb, bh, 0);
        double score = 0;
        if (bc) {
            uint64_t zero = 0, nb = (uint64_t)l->wb * l->hb;
            for (uint64_t i = 0; i < nb; i++) {
                const uint8_t *p = lin + i * bpb;
                bool z = true;
                for (uint32_t k = 0; k < bpb && z; k++) z = p[k] == 0;
                zero += z;
            }
            score = (double)zero / (double)nb;
        } else if (astc) {
            astc_decode_ldr(lin, l->w, l->h, abw, abh, false, rgba);
            uint64_t bad = 0;
            for (uint64_t i = 0; i < (uint64_t)l->w * l->h; i++)
                bad += rgba[4 * i] == 255 && rgba[4 * i + 1] == 0 && rgba[4 * i + 2] == 255 && rgba[4 * i + 3] == 255;
            score = (double)bad / ((double)l->w * l->h);
        } else {
            uint64_t sum = 0;
            for (uint32_t y = 0; y + 1 < l->hb; y++)
                for (uint32_t x = 0; x < row; x++) sum += (uint64_t)abs((int)lin[y * row + x] - (int)lin[(y + 1) * row + x]);
            score = (double)sum / ((double)row * (l->hb - 1));
        }
        n += snprintf(line + n, sizeof line - n, " %.3f", score);
        if (score < best - 1e-9) best = score, besti = (int)bh;
    }
    LOG("%s -> best %d\n", line, besti);
    free(lin);
    free(rgba);
}

// (debug) LARECOMP_LOG_SLOW_UPLOADS=<ms>: uploads that took longer, with where the time went
static double slow_ms = -1;  // (ms; fractions too)
static uint64_t ut0, ut_hash, ut_swz, ut_astc;

// ---- Background fills (issue #6, the hitch at doors): a texture's blocks deswizzled (or its rows copied) into its
// transient staging span by helper threads while the render thread goes on recording. Only the GPU reads the span, by
// the copies recorded here, once the submission goes out: vk_submit_extra waits for the fills first
// (vk_tex_fills_wait), the render thread running queued ones itself meanwhile. Their source - the game's texture
// memory - stays as it is until then: an NVN fence completes only with its submission. At a Phendrana door the render
// thread deswizzled ~8 ms of the ~20 ms of a new room's first textures. Spans of 64 KB and up; smaller ones, and
// anything read on the CPU afterwards (RGB expanded, button icons, dumps, ASTC on the CPU), inline as before.
// LARECOMP_SYNC_FILLS=1: all inline.
// A first upload's full hash (data_hash, ~half of a new texture's cost) goes to them too: it isn't looked at before the
// texture's next check, a frame or more later. The job leaves it in a slot with its ticket (TexBackend.hash_ticket),
// taken up there; no pointer to the texture, which the game may destroy meanwhile.
typedef struct {
    const uint8_t *src;
    uint8_t *dst;
    uint64_t stride;  // (linear: the source's row pitch)
    uint32_t wb, hb, d, bpb, bhl, bdl, row;
    bool linear;
    uint64_t ticket, n;  // a hash job: src's n bytes hashed into hash_slot[ticket % HASH_SLOTS]
} Fill;
#define FILL_Q 1024
#define FILL_THREADS 3
#define HASH_SLOTS 4096
static Fill fill_q[FILL_Q];
static uint32_t fill_head, fill_tail;  // (head: the next to take; tail: the next free)
static int fill_pending;               // queued and running
static pthread_mutex_t fill_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t fill_cond = PTHREAD_COND_INITIALIZER, fill_done = PTHREAD_COND_INITIALIZER;
static struct { _Atomic uint64_t ticket; uint64_t hash; } hash_slot[HASH_SLOTS];
static uint64_t hash_tickets;  // (render thread)

static void fill_run(const Fill *f) {
    if (f->ticket) {
        uint64_t h = hash_full(f->src, f->n);
        hash_slot[f->ticket % HASH_SLOTS].hash = h;
        atomic_store(&hash_slot[f->ticket % HASH_SLOTS].ticket, f->ticket);
    } else if (f->linear)
        for (uint32_t y = 0; y < f->hb; y++) memcpy(f->dst + (uint64_t)y * f->row, f->src + (uint64_t)y * f->stride, f->row);
    else
        tegra_deswizzle(f->src, f->dst, f->wb, f->hb, f->d, f->bpb, f->bhl, f->bdl);
}
static bool fill_take_locked(Fill *f) {  // (under fill_lock) the next queued one
    if (fill_head == fill_tail) return false;
    *f = fill_q[fill_head % FILL_Q];
    fill_head++;
    return true;
}
static void fill_finished_locked(void) {
    if (--fill_pending == 0) pthread_cond_broadcast(&fill_done);
}
static void *fill_worker(void *a) {
    (void)a;
    for (;;) {
        Fill f;
        pthread_mutex_lock(&fill_lock);
        while (!fill_take_locked(&f)) pthread_cond_wait(&fill_cond, &fill_lock);
        pthread_mutex_unlock(&fill_lock);
        fill_run(&f);
        pthread_mutex_lock(&fill_lock);
        fill_finished_locked();
        pthread_mutex_unlock(&fill_lock);
    }
    return NULL;
}
static void tex_fill(const Fill *f, uint64_t bytes) {
    static int pool = -1;
    if (pool < 0) {
        pool = getenv("LARECOMP_SYNC_FILLS") ? 0 : 1;
        for (int i = 0; pool && i < FILL_THREADS; i++) { pthread_t t; pthread_create(&t, NULL, fill_worker, NULL); }
    }
    if (!pool || bytes < 65536) { fill_run(f); return; }
    pthread_mutex_lock(&fill_lock);
    if (fill_tail - fill_head == FILL_Q) {  // (full: this one inline)
        pthread_mutex_unlock(&fill_lock);
        fill_run(f);
        return;
    }
    fill_q[fill_tail % FILL_Q] = *f;
    fill_tail++;
    fill_pending++;
    pthread_cond_signal(&fill_cond);
    pthread_mutex_unlock(&fill_lock);
}
void vk_tex_fills_wait(void) {
    pthread_mutex_lock(&fill_lock);
    while (fill_pending) {
        Fill f;
        if (fill_take_locked(&f)) {
            pthread_mutex_unlock(&fill_lock);
            fill_run(&f);
            pthread_mutex_lock(&fill_lock);
            fill_finished_locked();
            continue;
        }
        pthread_cond_wait(&fill_done, &fill_lock);
    }
    pthread_mutex_unlock(&fill_lock);
}

// ASTC where the GPU has none (desktop, Steam Deck): the blocks go into one transient span, every level and layer, and
// the compute decoder (astc_gpu.c) turns them into RGBA8 texels behind them in the span, copied into the image. The CPU
// decoder took ~10 ms per 1024x1024 texture on the render thread: half a second at a door. False: decode on the CPU.
// With the ring in system memory (no resizable BAR) the span the decoder works in is GPU scratch in video memory
// instead (exec.c vk_gpu_scratch: the decoder's reads and writes across PCIe took seconds), the blocks copied there
// from the ring in one go. LARECOMP_ASTC_SCRATCH=0: never, =1: always (test).
static bool upload_astc_gpu(const NvnTexture *t, TexBackend *b, const uint8_t *base, uint32_t layers, uint32_t first,
                            uint32_t levels, uint64_t layer_size, bool linear) {  // (levels first to levels - 1)
    if (!vk_astc_gpu_ready()) return false;
    uint32_t bw = b->astc_bw, bh = b->astc_bh;
    uint64_t in_sz = 0, out_sz = 0;
    for (uint32_t lv = first; lv < levels; lv++) {
        LevelLayout l = tegra_level(&t->layout, lv);
        if (l.wb != (l.w + bw - 1) / bw || l.hb < (l.h + bh - 1) / bh) return false;  // (the decoders' block rows)
        in_sz += (uint64_t)l.wb * l.hb * 16;
        out_sz += ((uint64_t)l.w * l.h * 4 + 15) & ~15ull;
    }
    in_sz *= layers, out_sz *= layers;
    static int scratch = -2;
    if (scratch == -2) scratch = getenv("LARECOMP_ASTC_SCRATCH") ? atoi(getenv("LARECOMP_ASTC_SCRATCH")) : -1;
    VkCommandBuffer cb = vk_upload_cmd();
    VkSpan s = {0}, w = {0};  // s: the blocks as the CPU writes them, w: where the decoder works (blocks, then texels)
    if (scratch > 0 || (scratch < 0 && vk_transient_sysmem())) {
        w = vk_gpu_scratch(in_sz + out_sz, vk_astc_gpu_align());
        if (w.buf) {
            s = vk_transient(in_sz, 16);
            vk_astc_gpu_stage(cb, s, w, in_sz);
        }
    }
    if (!w.buf) s = w = vk_transient(in_sz + out_sz, vk_astc_gpu_align());
    vk_astc_gpu_bind(cb, w.buf, w.off, in_sz + out_sz);
    uint64_t in = 0, out = in_sz;
    for (uint32_t layer = 0; layer < layers; layer++) {
        for (uint32_t lv = first; lv < levels; lv++) {
            LevelLayout l = tegra_level(&t->layout, lv);
            const uint8_t *src = base + layer * layer_size + l.offset;
            uint8_t *blocks = (uint8_t *)s.ptr + in;
            uint64_t q0 = slow_ms ? SDL_GetTicksNS() : 0;
            static int check = -1;  // (LARECOMP_ASTC_CHECK reads the blocks here: inline then)
            if (check < 0) check = getenv("LARECOMP_ASTC_CHECK") != NULL;
            Fill f = {.src = src, .dst = blocks, .stride = t->stride, .wb = l.wb, .hb = l.hb, .d = 1, .bpb = 16,
                      .bhl = l.block_height_log2, .bdl = l.block_depth_log2, .row = l.wb * 16, .linear = linear};
            if (check) fill_run(&f);
            else tex_fill(&f, (uint64_t)l.wb * l.hb * 16);
            if (slow_ms) ut_swz += SDL_GetTicksNS() - q0;
            vk_astc_gpu_check_note(blocks, l.w, l.h, bw, bh, b->astc_srgb);  // (LARECOMP_ASTC_CHECK)
            vk_astc_gpu_dispatch(cb, in, out, l.w, l.h, bw, bh, b->astc_srgb);
            in += (uint64_t)l.wb * l.hb * 16;
            out += ((uint64_t)l.w * l.h * 4 + 15) & ~15ull;
        }
    }
    vk_astc_gpu_barrier(cb);
    out = in_sz;
    for (uint32_t layer = 0; layer < layers; layer++) {
        for (uint32_t lv = first; lv < levels; lv++) {
            LevelLayout l = tegra_level(&t->layout, lv);
            VkBufferImageCopy rg = {.bufferOffset = w.off + out, .bufferRowLength = l.w, .bufferImageHeight = l.h,
                                    .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, lv, layer, 1},
                                    .imageExtent = {l.w < level_w(b, lv) ? l.w : level_w(b, lv), l.h < level_h(b, lv) ? l.h : level_h(b, lv), 1}};
            vk_dl_note_upload((void *)b->image, rg.imageExtent.width, rg.imageExtent.height, rg.imageSubresource.mipLevel);
            vkCmdCopyBufferToImage(cb, w.buf, b->image, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
            out += ((uint64_t)l.w * l.h * 4 + 15) & ~15ull;
        }
    }
    return true;
}

// ---- A texture's largest levels a few frames later (issue #160, the stutter at a new room's door)
// The frame that first shows a room draws 10 to 25 MB of new textures. Unpacking them is the GPU's work, over 40 ms of a
// Steam Deck's: two or three frames came late at a door. Three quarters of that is each texture's largest level, which a
// small screen seldom reads. So on a GPU that shares the system's memory, once a frame's first draws have unpacked
// LATE_WHOLE bytes, the textures after them start without their largest level, and past LATE_ONE without their two
// largest; the views start at the levels that are there (vk_view). vk_textures_late adds the others over the next
// frames, LATE_RATE bytes unpacked a second, the smaller ones first. LARECOMP_TEX_LATE=0: all at once; =1: on any GPU.
#define LATE_WHOLE (6 << 20)
#define LATE_ONE (12 << 20)
#define LATE_RATE (480.0 * (1 << 20))
typedef struct { TexBackend *b; NvnTexture t; } Late;  // (t: a copy, for its layout and address: of the textures that
static Late *late;                                     // share b, this one may be destroyed first)
static int nlate, late_cap;
static pthread_mutex_t late_lock = PTHREAD_MUTEX_INITIALIZER;  // (the game's threads destroy textures)

static uint32_t late_levels(TexBackend *b, uint32_t layers, uint32_t levels) {  // (how many of them can wait)
    static int on = -1;
    if (on < 0) on = getenv("LARECOMP_TEX_LATE") ? atoi(getenv("LARECOMP_TEX_LATE"))
                                                 : g_vk.props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU;
    static uint64_t frame, spent;
    if (frame != vk_frame_counter()) frame = vk_frame_counter(), spent = 0;
    uint64_t size = (uint64_t)b->width * b->height * layers * 4;
    uint32_t n = 0;
    if (on && b->base_type == VK_IMAGE_VIEW_TYPE_2D && !b->dynamic && levels > 4 && size >= 512 * 512 * 4)
        n = spent < LATE_WHOLE ? 0 : spent < LATE_ONE ? 1 : 2;
    spent += (size >> (2 * n)) * 4 / 3;
    return n;
}

static void late_add(const NvnTexture *t, TexBackend *b, uint32_t n) {
    pthread_mutex_lock(&late_lock);
    if (nlate == late_cap) late = realloc(late, (late_cap = late_cap ? late_cap * 2 : 256) * sizeof *late);
    late[nlate].b = b, late[nlate++].t = *t;
    b->late = (uint8_t)n;
    pthread_mutex_unlock(&late_lock);
}

static void late_drop(int i) { memmove(&late[i], &late[i + 1], (size_t)(--nlate - i) * sizeof *late); }

static void late_forget(TexBackend *b) {  // (destroyed, or about to be uploaded again)
    if (!b->late) return;
    pthread_mutex_lock(&late_lock);
    for (int i = 0; i < nlate; i++) if (late[i].b == b) { late_drop(i); break; }
    b->late = 0;
    pthread_mutex_unlock(&late_lock);
}

static uint64_t late_level(Late *l) {  // (late_lock held) the next larger level; its bytes
    TexBackend *b = l->b;
    uint32_t lv = b->late - 1u;
    if (!upload_astc_gpu(&l->t, b, (const uint8_t *)(uintptr_t)l->t.addr, 1, lv, lv + 1, tegra_layer_size(&l->t.layout), false))
        b->uploaded = false;  // (not again after the first time: uploaded anew, whole)
    b->late = (uint8_t)lv;
    return (uint64_t)(b->width >> lv) * (b->height >> lv) * 4;
}

void vk_tex_whole(TexBackend *b) {  // (a copy reads it, or a view of its largest levels alone: they can't wait)
    if (!b->late) return;
    pthread_mutex_lock(&late_lock);
    for (int i = 0; i < nlate; i++)
        if (late[i].b == b) {
            while (b->late) late_level(&late[i]);
            late_drop(i);
            break;
        }
    pthread_mutex_unlock(&late_lock);
}

void vk_textures_late(void) {  // (the render thread, after each frame)
    static uint64_t last;
    static double credit;
    static int log = -1;  // (debug) LARECOMP_LOG_TEX_LATE=1
    if (log < 0) log = getenv("LARECOMP_LOG_TEX_LATE") != NULL;
    uint64_t now = SDL_GetTicksNS();
    double took = fmin((now - last) / 1e9, 0.05);
    last = now;
    if (!nlate) { credit = 0; return; }
    credit = fmin(credit + LATE_RATE * took, LATE_RATE / 30);
    pthread_mutex_lock(&late_lock);
    int n = 0;
    for (int lv = 2; lv > 0; lv--)
        for (int i = 0; i < nlate && credit > 0;) {
            if (late[i].b->late != lv) { i++; continue; }
            credit -= (double)late_level(&late[i]), n++;
            if (late[i].b->late) i++;
            else late_drop(i);
        }
    if (log) LOG("[late] frame %llu: %d levels, %d textures without theirs yet\n", (unsigned long long)vk_frame_counter(), n, nlate);
    pthread_mutex_unlock(&late_lock);
}

// (debug) LARECOMP_DUMP_SMALL_TEX=<n>: level 0 of every texture up to n x n the first time its contents are seen,
// as linear blocks (ASTC: decoded RGBA8), to build/texdump/small/<hash>_<w>x<h>_f<format>.bin - for finding the
// game's own textures by content (runtime/hle/glyphs.c's button icons were found so; decoded offline)
static int dump_small = -1;
static void dump_small_tex(uint64_t hash, uint32_t w, uint32_t h, uint32_t format, const void *data, uint64_t size) {
    static uint64_t seen[4096];
    static int nseen;
    for (int i = 0; i < nseen; i++) if (seen[i] == hash) return;
    if (nseen == 4096) return;
    seen[nseen++] = hash;
    mkdir("build/texdump", 0755);
    mkdir("build/texdump/small", 0755);
    char path[256];
    snprintf(path, sizeof path, "build/texdump/small/%016llx_%ux%u_f%x.bin", (unsigned long long)hash, w, h, format);
    FILE *f = fopen(path, "wb");
    if (f) { fwrite(data, 1, size, f); fclose(f); }
}

// ================================================================== texture mods (texmods.c)
static bool vk_format_srgb(VkFormat f) {
    return f == VK_FORMAT_R8G8B8A8_SRGB || f == VK_FORMAT_B8G8R8A8_SRGB || f == VK_FORMAT_BC1_RGB_SRGB_BLOCK ||
           f == VK_FORMAT_BC1_RGBA_SRGB_BLOCK || f == VK_FORMAT_BC2_SRGB_BLOCK || f == VK_FORMAT_BC3_SRGB_BLOCK ||
           f == VK_FORMAT_BC7_SRGB_BLOCK ||
           (f >= VK_FORMAT_ASTC_4x4_UNORM_BLOCK && f <= VK_FORMAT_ASTC_12x12_SRGB_BLOCK && ((f - VK_FORMAT_ASTC_4x4_UNORM_BLOCK) & 1));
}

// Textures mods take: plain 2D textures the game loads (not its targets, not ones it rewrites), 8-bit unsigned or
// compressed - what a PNG holds
static bool mod_eligible(NvnTexture *t, TexBackend *b) {
    if (t->target != 1 || t->samples > 1 || b->gpu_owned || b->dynamic || b->glyph || b->hdr || b->scalable ||
        (t->flags & 0x10) || t->width < 8 || t->height < 8 || (t->pool && (t->pool->flags & NVN_POOL_VIRTUAL)) || b->layers > 1)
        return false;
    VkFormat f = fmt_of(t->format).vf;
    return (f >= VK_FORMAT_R4G4B4A4_UNORM_PACK16 && f <= VK_FORMAT_A1R5G5B5_UNORM_PACK16) || f == VK_FORMAT_R8_UNORM ||
           f == VK_FORMAT_R8G8_UNORM || f == VK_FORMAT_R8G8B8A8_UNORM || f == VK_FORMAT_R8G8B8A8_SRGB ||
           f == VK_FORMAT_B8G8R8A8_UNORM || f == VK_FORMAT_B8G8R8A8_SRGB ||
           (f >= VK_FORMAT_BC1_RGB_UNORM_BLOCK && f <= VK_FORMAT_BC4_UNORM_BLOCK) || f == VK_FORMAT_BC5_UNORM_BLOCK ||
           f == VK_FORMAT_BC7_UNORM_BLOCK || f == VK_FORMAT_BC7_SRGB_BLOCK ||
           (f >= VK_FORMAT_ASTC_4x4_UNORM_BLOCK && f <= VK_FORMAT_ASTC_12x12_SRGB_BLOCK);
}

// The replacement in the texture's place: a new image of the file's size and encoding, read in the game texture's
// color space (the old image goes once the GPU is done with it). Views take the image's own format (vk_view: it
// differs from the game's), the shaders' texel lookups its size (mod_sx / mod_sy: exec.c texture_info).
static bool mod_apply(NvnTexture *t, TexBackend *b, ModImage *m) {
    static const VkFormat lin[] = {VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_BC1_RGBA_UNORM_BLOCK, VK_FORMAT_BC2_UNORM_BLOCK,
                                   VK_FORMAT_BC3_UNORM_BLOCK, VK_FORMAT_BC4_UNORM_BLOCK, VK_FORMAT_BC5_UNORM_BLOCK,
                                   VK_FORMAT_BC7_UNORM_BLOCK};
    static const VkFormat srg[] = {VK_FORMAT_R8G8B8A8_SRGB, VK_FORMAT_BC1_RGBA_SRGB_BLOCK, VK_FORMAT_BC2_SRGB_BLOCK,
                                   VK_FORMAT_BC3_SRGB_BLOCK, VK_FORMAT_BC4_UNORM_BLOCK, VK_FORMAT_BC5_UNORM_BLOCK,
                                   VK_FORMAT_BC7_SRGB_BLOCK};
    VkFormat vf = (vk_format_srgb(fmt_of(t->format).vf) ? srg : lin)[m->kind];
    if (!format_supports(vf, VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | VK_FORMAT_FEATURE_TRANSFER_DST_BIT)) {
        static int nlog;
        if (nlog++ < 5) LOG("[mods] this GPU can't sample format %d: tex_%ux%u_%016llx stays the game's (a PNG works)\n", vf,
                            t->width, t->height, (unsigned long long)m->key);
        return false;
    }
    VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .flags = VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT,
                            .imageType = VK_IMAGE_TYPE_2D, .format = vf, .extent = {m->w, m->h, 1}, .mipLevels = m->levels,
                            .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                            .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED};
    VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    VkImage img;
    VmaAllocation mem;
    if (vmaCreateImage(g_vk.vma, &ci, &ai, &img, &mem, NULL) != VK_SUCCESS) return false;
    // (its own staging buffer, gone with the submission: a 4K texture is up to 85 MB - the transient ring would keep a
    // chunk that size for good)
    uint64_t total = m->off[m->levels - 1] + m->len[m->levels - 1];
    VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = total, .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT};
    VmaAllocationCreateInfo bai = {.usage = VMA_MEMORY_USAGE_AUTO,
                                   .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
    VkBuffer buf;
    VmaAllocation bmem;
    VmaAllocationInfo info;
    if (vmaCreateBuffer(g_vk.vma, &bi, &bai, &buf, &bmem, &info) != VK_SUCCESS) {
        vmaDestroyImage(g_vk.vma, img, mem);
        return false;
    }
    memcpy(info.pMappedData, m->data, total);
    VkCommandBuffer cb = vk_upload_cmd();
    vk_image_init_layout(cb, img, VK_IMAGE_ASPECT_COLOR_BIT);
    VkBufferImageCopy rg[16];
    for (uint32_t l = 0; l < m->levels; l++) {
        uint32_t w = m->w >> l, h = m->h >> l;
        rg[l] = (VkBufferImageCopy){.bufferOffset = m->off[l], .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, l, 0, 1},
                                    .imageExtent = {w ? w : 1, h ? h : 1, 1}};
    }
    vkCmdCopyBufferToImage(cb, buf, img, VK_IMAGE_LAYOUT_GENERAL, m->levels, rg);
    defer((Dead){.buf = buf, .mem = bmem});
    destroy_image(b);
    b->image = img, b->mem = mem, b->format = vf;
    vram_count(b, VRAM_TEX, 0);
    b->width = m->w, b->height = m->h, b->depth = 1, b->layers = 1, b->levels = m->levels;
    b->base_type = VK_IMAGE_VIEW_TYPE_2D, b->aspect = VK_IMAGE_ASPECT_COLOR_BIT, b->astc_bw = b->astc_bh = 0;
    b->mod = true, b->mod_sx = (float)m->w / (float)t->width, b->mod_sy = (float)m->h / (float)t->height;
    LOG("[mods] tex_%ux%u_%016llx replaced: %ux%u, %u levels\n", t->width, t->height, (unsigned long long)m->key, m->w, m->h,
        m->levels);
    return true;
}

static void mod_revert(NvnTexture *t, TexBackend *b) {  // (the game's own image again, of its own size and format)
    destroy_image(b);
    create_image(t, b, false);
    b->mod = false;
}

static void mod_poll(NvnTexture *t, TexBackend *b) {  // a replacement loading: in place once it's ready
    ModImage *m = b->mod_img;
    int s = atomic_load(&m->state);
    if (!s) return;
    b->mod_img = NULL;
    if (s == 1 && m->key == b->mod_key && mod_eligible(t, b)) mod_apply(t, b, m);
    texmods_release(m);
}

// At an upload of new data: its name; a replacement for it is asked for (the game's own texture shows meanwhile),
// one in place for other data goes, and without one, Dump textures takes the game's. True: the replacement in place
// is this data's - nothing to upload.
static bool mod_upload(NvnTexture *t, TexBackend *b, const uint8_t *base, bool sparse) {
    // (one of Samus' suits, Suit colors on: suitmods.c makes its replacement, for the colors of suit_gen)
    bool elig = !sparse && (texmods_active() || suitmods_candidate(t->width, t->height, t->format)) && mod_eligible(t, b);
    uint64_t key = 0, end = 0;
    LevelLayout l0 = {0};
    uint32_t sg = suitmods_generation();
    bool suit_stale = b->suit && b->suit_gen != sg;
    if (elig) {
        l0 = tegra_level(&t->layout, 0);
        end = t->layout.levels > 1 ? tegra_level(&t->layout, 1).offset : tegra_layer_size(&t->layout);
        key = texmods_key(base + l0.offset, end - l0.offset, t->width, t->height, t->format);
        if (b->mod && b->mod_key == key && !suit_stale) return true;
    }
    if (b->mod_img && (!elig || b->mod_img->key != key || suit_stale)) texmods_release(b->mod_img), b->mod_img = NULL;
    if (b->mod) mod_revert(t, b);
    b->suit = false;
    if (!elig) return false;
    b->mod_key = key;
    if (texmods_has(key)) {
        if (!b->mod_img) b->mod_img = texmods_request(key);
    } else if (suitmods_wants(key)) {
        b->suit = true, b->suit_gen = sg;
        const FormatInfo *fi = t->layout.fmt;
        SuitSource s = {.level0 = base + l0.offset, .size = end - l0.offset, .w = t->width, .h = t->height, .wb = l0.wb,
                        .hb = l0.hb, .bw = fi ? fi->bw : 0, .bh = fi ? fi->bh : 0, .block_height_log2 = l0.block_height_log2,
                        .block_depth_log2 = l0.block_depth_log2, .srgb = vk_format_srgb(fmt_of(t->format).vf)};
        if (!b->mod_img) b->mod_img = suitmods_request(key, &s);
    } else if (g_settings.dump_textures) {
        texmods_dump_request(b, key, t->width, t->height);
    }
    return false;
}

static void upload_texture_(NvnTexture *t, TexBackend *b);
static void upload_texture(NvnTexture *t, TexBackend *b) {
    if (slow_ms < 0) slow_ms = getenv("LARECOMP_LOG_SLOW_UPLOADS") ? atof(getenv("LARECOMP_LOG_SLOW_UPLOADS")) : 0;
    if (!slow_ms) { upload_texture_(t, b); return; }
    ut0 = SDL_GetTicksNS(), ut_hash = ut_swz = ut_astc = 0;
    upload_texture_(t, b);
    uint64_t dt = SDL_GetTicksNS() - ut0;
    if (dt >= slow_ms * 1e6)
        LOG("[upload] f%llu %ux%u x%u lv%u fmt %#x%s %.1f MB: %.2f ms (hash %.2f, deswizzle %.2f, astc %.2f)\n",
            (unsigned long long)vk_frame_counter(), t->width, t->height, t->layout.layers ? t->layout.layers : 1,
            t->layout.levels, t->format, b->astc_bw ? " astc" : "", tegra_total_size(&t->layout) / 1048576.0, dt / 1e6,
            ut_hash / 1e6, ut_swz / 1e6, ut_astc / 1e6);
}

static void upload_texture_(NvnTexture *t, TexBackend *b) {
    bool sparse = t->pool && (t->pool->flags & NVN_POOL_VIRTUAL);
    if ((!t->addr && !sparse) || t->target == 10) return;
    if (b->mod_img) mod_poll(t, b);
    if (b->glyph && b->glyph_gen != glyph_generation()) b->uploaded = false;  // (a button icon to draw another way)
    if (b->suit && b->suit_gen != suitmods_generation()) b->uploaded = false;  // (a suit in other colors: made again)
    // (Suit colors turned on: a suit texture loaded before then is named and made at its next check)
    if (!b->suit && !b->mod && b->uploaded && suitmods_candidate(t->width, t->height, t->format) &&
        b->suit_gen != suitmods_generation())
        b->suit_gen = suitmods_generation(), b->uploaded = false;
    const uint8_t *base = (const uint8_t *)(uintptr_t)t->addr;
    uint64_t frame = vk_frame_counter();
    if (b->uploaded && b->checked_frame == frame) return;
    if (b->uploaded && !b->dynamic && ((frame + ((uintptr_t)b >> 6)) & 7)) return;
    const FormatInfo *fi = t->layout.fmt;
    if (!fi || !fi->bpb) return;
    VkFmt mf = fmt_of(t->format);
    uint64_t total = tegra_total_size(&t->layout);
    b->checked_frame = frame;
    prof_tex_checks++;
    if (sparse) {
        int ch = sparse_changed(t, b, total, frame);
        if (!ch && b->uploaded) return;
        // Unknown (no write tracking): the mapped pages are hashed in place (sparse_mapped_hash) at each check for a
        // while after a mapping change - the game fills the pages it just mapped - and now and then as a safety net
        // (every 240 frames per 16 MB mapped); otherwise only when the sample changed. Gathered only when that hash
        // changed.
        extern bool vk_write_tracking(void);
        bool tracked = vk_write_tracking();
        if (ch < 0 && b->uploaded) {
            uint64_t period = 240 * (1 + b->sparse_mapped / (16 << 20));
            if (frame >= b->sparse_hot && frame - b->full_frame < period) {
                prof_tex_samples++;
                if (sparse_sample(t, total) == b->sample_hash) return;
            }
            static int log = -1;  // LARECOMP_LOG_SPARSE: these checks too
            if (log < 0) log = getenv("LARECOMP_LOG_SPARSE") ? 200 : 0;
            uint64_t t0 = log ? SDL_GetTicksNS() : 0, mapped, mh = sparse_mapped_hash(t, total, &mapped);
            if (log) log--, LOG("[sparse] f%llu check %ux%u: %.1f of %.1f MB mapped, %.2f ms%s\n", (unsigned long long)frame,
                                t->width, t->height, mapped / 1048576.0, total / 1048576.0, (SDL_GetTicksNS() - t0) / 1e6,
                                mh == b->sparse_mhash ? "" : ", changed");
            prof_tex_full++; prof_tex_full_bytes += mapped;
            b->full_frame = frame;
            b->sample_hash = sparse_sample(t, total);
            if (mh == b->sparse_mhash) return;
        }
        if (sparse_by_page(t, b, total)) {
            b->full_frame = frame;
            b->sample_hash = sparse_sample(t, total);
            if (!tracked) b->sparse_mhash = sparse_mapped_hash(t, total, &b->sparse_mapped);
            upload_sparse_pages(t, b, total);
            b->uploaded = true;
            return;
        }
        base = sparse_gather(t, b, total);
        uint64_t sh = hash_full(base, total);
        b->full_frame = frame;
        b->sample_hash = sparse_sample(t, total);
        if (!tracked) b->sparse_mhash = sparse_mapped_hash(t, total, &b->sparse_mapped);
        if (b->uploaded && sh == b->data_hash) return;
        b->data_hash = sh;
        b->uploaded = true;
        goto upload;
    }
    if (t->flags & 0x10) b->dynamic = true;
    if (full_hash_budget_frame != frame) { full_hash_budget_frame = frame; full_hash_budget = 4 << 20; }
    const uint8_t *mem = (const uint8_t *)(uintptr_t)t->addr;
    if (b->hash_ticket) {  // (the first upload's hash, worked out by a fill thread - done: vk_tex_fills_wait came since)
        uint64_t tk = b->hash_ticket, *slot_t = (uint64_t *)&hash_slot[tk % HASH_SLOTS].ticket;
        uint64_t t1 = atomic_load((_Atomic uint64_t *)slot_t), h = hash_slot[tk % HASH_SLOTS].hash;
        b->hash_ticket = 0;
        if (t1 == tk && atomic_load((_Atomic uint64_t *)slot_t) == tk) b->data_hash = h;
        else b->uploaded = false;  // (its slot taken since, 4096 uploads on: uploaded again, as new)
    }
    static int always_full = -1;
    if (always_full < 0) always_full = getenv("LARECOMP_TEX_FULLHASH") ? 1 : 0;
    bool full = b->dynamic || !b->uploaded || always_full;
    bool periodic = frame - b->full_frame >= 120 && full_hash_budget >= total;  // (safety net: a full hash now and then)
    if (!full && periodic) { full = true; full_hash_budget -= total; }
    // The OS's page write tracking (exec.c vk_pages_changed, shared with the vertex cache): texture memory the CPU
    // hasn't written since the last check is not hashed at all (dynamic textures were fully hashed every frame,
    // ~2.4 MB a frame in the overworld). The periodic full hash stays as a safety net. LARECOMP_VK_TEX_WATCH=0: off.
    static int watch = -1;
    if (watch < 0) { const char *e = getenv("LARECOMP_VK_TEX_WATCH"); watch = !e || atoi(e) != 0; }
    if (watch && !always_full) {
        extern int vk_pages_changed(uint64_t addr, uint64_t size, uint32_t since, uint32_t *now);
        uint32_t now = 0;
        int ch = vk_pages_changed(t->addr, total, b->wgen, &now);
        if (ch >= 0) {
            b->wgen = now;
            if (!ch && b->uploaded) {
                if (!periodic) { prof_tex_watch_skips++; return; }
                if (b->dynamic) full_hash_budget -= total;  // (the others took theirs above)
            }
        }
    }
    if (!full) {
        prof_tex_samples++;
        uint64_t sh = fnv_sample(mem, total);
        if (sh == b->sample_hash) return;
    }
    prof_tex_full++; prof_tex_full_bytes += total; if (b->dynamic) prof_tex_dyn++;
    if (!b->uploaded && !b->dynamic && total >= 65536) {  // a first upload: its hash by a fill thread (tex_fill)
        Fill f = {.src = mem, .ticket = ++hash_tickets, .n = total};
        if (!f.ticket) f.ticket = ++hash_tickets;
        b->hash_ticket = f.ticket;
        tex_fill(&f, total);
        b->full_frame = frame;
        b->sample_hash = fnv_sample(mem, total);
        b->data_hash = 0;
        b->uploaded = true;
        goto upload;
    }
    if (slow_ms) ut_hash = SDL_GetTicksNS();
    uint64_t h = hash_full(mem, total);
    if (slow_ms) ut_hash = SDL_GetTicksNS() - ut_hash;
    b->full_frame = frame;
    b->sample_hash = fnv_sample(mem, total);
    if (b->uploaded && h == b->data_hash) return;
    if (b->uploaded && h != b->data_hash) b->dynamic = true;
    b->data_hash = h;
    b->uploaded = true;
upload:
    late_forget(b);
    if ((b->mod || b->mod_img || b->suit || texmods_active() || suitmods_candidate(t->width, t->height, t->format)) &&
        mod_upload(t, b, base, sparse))
        return;
    if (b->format != mf.vf && !b->astc_bw) return;  // unsupported format: nothing sensible to copy
    VkCommandBuffer cb = vk_upload_cmd();
    uint32_t layers = t->layout.layers ? t->layout.layers : 1;
    if (layers > b->layers && b->depth == 1) layers = b->layers;
    uint64_t layer_size = tegra_layer_size(&t->layout);
    bool linear = (t->flags & 0x10) != 0;
    uint32_t levels = t->layout.levels < b->levels ? t->layout.levels : b->levels;
    if (dump_small < 0) dump_small = getenv("LARECOMP_DUMP_SMALL_TEX") ? atoi(getenv("LARECOMP_DUMP_SMALL_TEX")) : 0;
    bool dumping = dump_small && (int)t->width <= dump_small && (int)t->height <= dump_small;
    if (b->astc_bw && !dumping) {
        uint32_t first = sparse || linear ? 0 : late_levels(b, layers, levels);
        if (upload_astc_gpu(t, b, base, layers, first, levels, layer_size, linear)) {
            if (first) late_add(t, b, first);
            return;
        }
    }
    for (uint32_t layer = 0; layer < layers; layer++) {
        for (uint32_t lv = 0; lv < levels; lv++) {
            LevelLayout l = tegra_level(&t->layout, lv);
            if (lv == 0 && layer == 0 && !linear && l.d == 1) bh_probe(base + l.offset, &l, fi->bpb, b->astc_bw, b->astc_bh, t->format);
            if (b->astc_bw) {  // blocks -> linear block rows -> RGBA8 texels
                const uint8_t *src = base + layer * layer_size + l.offset;
                uint8_t *blocks = malloc((uint64_t)l.wb * l.hb * 16);
                uint64_t q0 = slow_ms ? SDL_GetTicksNS() : 0;
                if (linear) for (uint32_t y = 0; y < l.hb; y++) memcpy(blocks + (uint64_t)y * l.wb * 16, src + (uint64_t)y * t->stride, l.wb * 16);
                else tegra_deswizzle(src, blocks, l.wb, l.hb, 1, 16, l.block_height_log2, l.block_depth_log2);
                uint64_t q1 = slow_ms ? SDL_GetTicksNS() : 0;
                VkSpan s = vk_transient((uint64_t)l.w * l.h * 4, 16);
                astc_decode_ldr(blocks, l.w, l.h, b->astc_bw, b->astc_bh, b->astc_srgb, s.ptr);
                if (dumping && lv == 0 && layer == 0) dump_small_tex(b->data_hash, l.w, l.h, t->format, s.ptr, (uint64_t)l.w * l.h * 4);
                if (slow_ms) ut_swz += q1 - q0, ut_astc += SDL_GetTicksNS() - q1;
                free(blocks);
                VkBufferImageCopy rg = {.bufferOffset = s.off, .bufferRowLength = l.w, .bufferImageHeight = l.h,
                                        .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, lv, layer, 1},
                                        .imageExtent = {l.w < level_w(b, lv) ? l.w : level_w(b, lv), l.h < level_h(b, lv) ? l.h : level_h(b, lv), 1}};
                vk_dl_note_upload((void *)b->image, rg.imageExtent.width, rg.imageExtent.height, rg.imageSubresource.mipLevel);
                vkCmdCopyBufferToImage(cb, s.buf, b->image, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
                continue;
            }
            uint32_t row = l.wb * fi->bpb;
            uint64_t sz = (uint64_t)row * l.hb * l.d;
            bool expand = mf.expand_rgb && fi->bpb == 3;
            uint32_t out_row = expand ? l.wb * 4 : row;
            VkSpan s = vk_transient((uint64_t)out_row * l.hb * l.d, 16);
            uint8_t *lin = expand ? malloc(sz) : s.ptr;
            const uint8_t *src = base + layer * layer_size + l.offset;
            uint64_t q0 = slow_ms ? SDL_GetTicksNS() : 0;
            {
                Fill f = {.src = src, .dst = lin, .stride = t->stride, .wb = l.wb, .hb = l.hb, .d = l.d, .bpb = fi->bpb,
                          .bhl = l.block_height_log2, .bdl = l.block_depth_log2, .row = row, .linear = linear};
                if (expand || dumping) fill_run(&f);  // (read below: RGB expanded, dumped)
                else tex_fill(&f, sz);                // (the button icons' check reads only 36 x 36: filled inline)
            }
            if (slow_ms) ut_swz += SDL_GetTicksNS() - q0;
            if (dumping && lv == 0 && layer == 0) dump_small_tex(b->data_hash, l.w, l.h, t->format, lin, sz);
            // the game's button prompt icons, drawn for the controller in use (runtime/hle/glyphs.c)
            if (lv == 0 && layer == 0 && !expand) {
                b->glyph = (int16_t)(glyph_match(l.w, l.h, t->format, t->layout.levels, lin, sz) + 1);
                if (b->glyph) glyph_redraw(b->glyph - 1, lin, l.w, l.h), b->glyph_gen = glyph_generation();
            }
            {   // (debug) LARECOMP_DUMP_TEX=<w>x<h>: level 0 of uploads that size, as stored and as decoded
                static int dw = -1, dh;
                if (dw < 0 && !(getenv("LARECOMP_DUMP_TEX") && sscanf(getenv("LARECOMP_DUMP_TEX"), "%dx%d", &dw, &dh) == 2)) dw = 0;
                static int ndump;
                if (dw && lv == 0 && layer == 0 && (int)l.w == dw && (int)l.h == dh && ndump < 64) {
                    ndump++;
                    mkdir("build/texdump", 0755);
                    char path[256];
                    LevelLayout l1 = lv + 1 < t->layout.levels ? tegra_level(&t->layout, lv + 1) : l;
                    uint64_t raw = lv + 1 < t->layout.levels ? l1.offset - l.offset : tegra_layer_size(&t->layout) - l.offset;
                    snprintf(path, sizeof path, "build/texdump/%llx_%ux%u_f%x_bh%u_lin%d_stride%u.raw", (unsigned long long)(uintptr_t)base,
                             l.w, l.h, t->format, l.block_height_log2, linear, (unsigned)t->stride);
                    FILE *f = fopen(path, "wb");
                    if (f) { fwrite(src, 1, raw, f); fclose(f); }
                    LOG("[tex] dumped %s (%llu bytes, flags %#x)\n", path, (unsigned long long)raw, (unsigned)t->flags);
                }
            }
            if (expand) {  // RGB8 -> RGBA8
                uint8_t *o = s.ptr;
                uint64_t n = (uint64_t)l.wb * l.hb * l.d;
                for (uint64_t i = 0; i < n; i++) { o[i * 4] = lin[i * 3]; o[i * 4 + 1] = lin[i * 3 + 1]; o[i * 4 + 2] = lin[i * 3 + 2]; o[i * 4 + 3] = 255; }
                free(lin);
            }
            uint32_t w = l.w, hh = l.h, d = l.d;
            // the copy stays inside the image's level: a texture allocated at the internal resolution (16:9, render
            // target sized) can still be filled from the CPU - the save slots' screenshots on the title screen. Its
            // full-size data overran the scaled image (only the width was clamped): GPU writes past the allocation,
            // a device loss below 1x after a seed switch.
            if (w > level_w(b, lv)) w = level_w(b, lv);
            if (hh > level_h(b, lv)) hh = level_h(b, lv);
            VkBufferImageCopy rg = {.bufferOffset = s.off, .bufferRowLength = l.wb * fi->bw, .bufferImageHeight = l.hb * fi->bh,
                                    .imageSubresource = {b->aspect & VK_IMAGE_ASPECT_DEPTH_BIT ? VK_IMAGE_ASPECT_DEPTH_BIT : b->aspect, lv,
                                                         b->depth > 1 ? 0 : layer, 1},
                                    .imageExtent = {w, b->base_type == VK_IMAGE_VIEW_TYPE_1D || b->base_type == VK_IMAGE_VIEW_TYPE_1D_ARRAY ? 1 : hh,
                                                    b->depth > 1 ? d : 1}};
            if (b->aspect == (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT)) continue;  // packed D/S: no CPU layout
            vk_dl_note_upload((void *)b->image, rg.imageExtent.width, rg.imageExtent.height, rg.imageSubresource.mipLevel);
                vkCmdCopyBufferToImage(cb, s.buf, b->image, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
        }
    }
}

TexBackend *vk_tex(NvnTexture *t, bool for_render) {
    TexBackend *b = tex_backend_for(t, for_render);
    if (b->pending_rgba) upload_pending(b);
    if (for_render) b->gpu_owned = true;
    else if (!b->gpu_owned) {
        extern uint64_t prof_up_ns;
        uint64_t t0 = prof_up_ns != ~0ull ? SDL_GetTicksNS() : 0;
        upload_texture(t, b);
        if (prof_up_ns != ~0ull) prof_up_ns += SDL_GetTicksNS() - t0;
    }
    return b;
}

void renderer_mark_gpu_owned(NvnTexture *t) { tex_backend_for(t, true)->gpu_owned = true; }
bool renderer_is_gpu_owned(NvnTexture *t) { return tex_backend(t)->gpu_owned; }
void backend_pool_written(uint64_t addr, uint64_t size) { (void)addr; (void)size; }

// Host-produced texel data (decoded video, any thread): applied on the render thread at the texture's next use.
void renderer_upload_rgba(NvnTexture *t, const void *rgba, uint32_t w, uint32_t h, uint32_t stride) {
    TexBackend *b = t->backend;
    if (!b) return;  // the game binds the texture before decoding into it; first frames may arrive earlier
    void *copy = malloc((size_t)stride * h);
    memcpy(copy, rgba, (size_t)stride * h);
    pthread_mutex_lock(&pending_lock);
    free(b->pending_rgba);
    b->pending_rgba = copy;
    b->pending_w = w; b->pending_h = h; b->pending_stride = stride;
    b->gpu_owned = true;
    b->movie = true;  // (exec.c shows_movie: not stretched to an ultrawide window's sides)
    pthread_mutex_unlock(&pending_lock);
}

// ================================================================== views
#define VIEW_TAB 16384
typedef struct { TexBackend *b; uint64_t k1, k2; VkImageView view; } ViewEnt;
static ViewEnt view_tab[VIEW_TAB];

// Views may still be referenced by submitted or pending work: destroyed once that has completed.
void vk_views_forget(TexBackend *b) { views_forget(b); }
uint32_t vk_view_gen;  // bumped whenever a cached view may be destroyed (exec.c's per-frame texture memo)
static void views_forget(TexBackend *b) {
    vk_view_gen++;
    for (int i = 0; i < VIEW_TAB; i++)
        if (view_tab[i].b == b) { defer((Dead){.view = view_tab[i].view}); view_tab[i].b = NULL; view_tab[i].view = VK_NULL_HANDLE; }
}

VkImageView vk_image_view(TexBackend *b, VkImageViewType type, VkFormat fmt, uint32_t lv0, uint32_t nlv, uint32_t ly0,
                          uint32_t nly, VkComponentMapping sw, VkImageAspectFlags aspect) {
    uint64_t k1 = (uint64_t)type | (uint64_t)fmt << 8 | (uint64_t)lv0 << 40 | (uint64_t)nlv << 48 | (uint64_t)aspect << 56;
    uint64_t k2 = (uint64_t)ly0 | (uint64_t)nly << 16 | (uint64_t)sw.r << 32 | (uint64_t)sw.g << 40 | (uint64_t)sw.b << 48 | (uint64_t)sw.a << 56;
    uint64_t h = ((uint64_t)(uintptr_t)b * 0x9E3779B97F4A7C15ull) ^ (k1 * 0xC2B2AE3D27D4EB4Full) ^ (k2 * 0x165667B19E3779F9ull);
    uint32_t slot = (uint32_t)(h ^ (h >> 32)) & (VIEW_TAB - 1);
    for (int probe = 0; probe < 16; probe++, slot = (slot + 1) & (VIEW_TAB - 1)) {
        ViewEnt *e = &view_tab[slot];
        if (e->b == b && e->k1 == k1 && e->k2 == k2) return e->view;
        if (!e->b) break;
    }
    extern uint64_t prof_views_created;
    prof_views_created++;
    VkImageViewCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = b->image, .viewType = type,
                                .format = fmt, .components = sw, .subresourceRange = {aspect, lv0, nlv, ly0, nly}};
    VkImageView v;
    extern uint64_t prof_up_ns, prof_view_ns;
    uint64_t pt0 = prof_up_ns != ~0ull ? SDL_GetTicksNS() : 0;
    VkResult vr = vkCreateImageView(g_vk.dev, &vi, NULL, &v);
    if (pt0) prof_view_ns += SDL_GetTicksNS() - pt0;
    if (vr != VK_SUCCESS) {
        static int nfail;
        if (nfail++ < 20) LOG("[vk] view failed: type %d fmt %d (image fmt %d) levels %u+%u layers %u+%u\n", type, fmt, b->format, lv0, nlv, ly0, nly);
        return VK_NULL_HANDLE;
    }
    ViewEnt *e = &view_tab[slot];
    if (e->b) { defer((Dead){.view = e->view}); vk_view_gen++; }  // evict (16 probes taken)
    *e = (ViewEnt){b, k1, k2, v};
    return v;
}

static VkImageViewType view_type_for(int textype) {
    switch (textype) {
    case TEXTYPE_1D: return VK_IMAGE_VIEW_TYPE_1D;
    case TEXTYPE_3D: return VK_IMAGE_VIEW_TYPE_3D;
    case TEXTYPE_CUBE: return VK_IMAGE_VIEW_TYPE_CUBE;
    case TEXTYPE_2D_ARRAY: return VK_IMAGE_VIEW_TYPE_2D_ARRAY;
    case TEXTYPE_CUBE_ARRAY: return VK_IMAGE_VIEW_TYPE_CUBE_ARRAY;
    case TEXTYPE_1D_ARRAY: return VK_IMAGE_VIEW_TYPE_1D_ARRAY;
    default: return VK_IMAGE_VIEW_TYPE_2D;
    }
}

static const VkComponentMapping IDENTITY = {VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY,
                                            VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY};

// render: attachment view (one level, one layer). Otherwise a sampled view of type want_textype (TEXTYPE_*),
// with the NVN component swizzle, converting between compatible types.
// Layers a render target binds: all of an array / cube image unless its view picks some (a draw without a layer
// output writes layer 0; with one, the passthrough geometry shader emulation picks the face).
uint32_t vk_render_layers(NvnTexture *t, const NvnTextureView *v, bool has_view) {
    TexBackend *b = t ? t->backend : NULL;
    if (!b || b->base_type == VK_IMAGE_VIEW_TYPE_3D || b->layers <= 1) return 1;
    if (!has_view) v = NULL;
    uint32_t ly0 = v && (v->setmask & 2) ? v->min_layer : 0;
    if (ly0 >= b->layers) return 1;
    uint32_t nly = v && (v->setmask & 2) && v->num_layers ? v->num_layers : b->layers - ly0;
    return ly0 + nly > b->layers ? b->layers - ly0 : nly;
}

// The format a texture the shaders read is viewed as. The translation declares every texture a float sampler (Maxwell's
// TEX returns a texel's bits and the shader decides what they are), so an integer texture is viewed as the float format
// of its size: the same bits come back. Read through its own format, an integer texture behind a float sampler is
// undefined (the validation layer's VUID-vkCmdDrawIndexed-format-07753). The game's models read their lights from such
// textures (646x32 R32_UINT, 1x1 RGBA32_UINT; read as zero, the intro's asteroids are drawn black): Samus, the gunship
// and crates drawn black on NVIDIA drivers from 617 and on Intel (issues #149, #152, #159) - the bits came back changed
// there, likely. On OpenGL an integer texture with a linear filter is incomplete, read as zero (vkgl makes its views
// with the view's format too).
// Narrower integer formats have no float format that keeps their bits: read as they are (logged once).
static VkFormat sampled_format(VkFormat f) {
    switch (f) {
    case VK_FORMAT_R32_UINT: case VK_FORMAT_R32_SINT: f = VK_FORMAT_R32_SFLOAT; break;
    case VK_FORMAT_R32G32_UINT: case VK_FORMAT_R32G32_SINT: f = VK_FORMAT_R32G32_SFLOAT; break;
    case VK_FORMAT_R32G32B32A32_UINT: case VK_FORMAT_R32G32B32A32_SINT: f = VK_FORMAT_R32G32B32A32_SFLOAT; break;
    case VK_FORMAT_R8_UINT: case VK_FORMAT_R8_SINT: case VK_FORMAT_R8G8_UINT: case VK_FORMAT_R8G8_SINT:
    case VK_FORMAT_R8G8B8A8_UINT: case VK_FORMAT_R8G8B8A8_SINT: case VK_FORMAT_R16_UINT: case VK_FORMAT_R16_SINT:
    case VK_FORMAT_R16G16_UINT: case VK_FORMAT_R16G16_SINT: case VK_FORMAT_R16G16B16A16_UINT:
    case VK_FORMAT_R16G16B16A16_SINT: case VK_FORMAT_A2B10G10R10_UINT_PACK32: {
        static uint64_t seen;  // (one line per format)
        uint64_t bit = 1ull << (f & 63);
        if (!(seen & bit)) {
            seen |= bit;
            LOG("[tex] a shader reads an integer texture (Vulkan format %d) through a float sampler: undefined\n", (int)f);
        }
        return f;
    }
    default: return f;
    }
    static bool said;
    if (!said) said = true, LOG("[tex] integer textures are read through float views of the same size (issue #149)\n");
    return f;
}

VkImageView vk_view(NvnTexture *t, const NvnTextureView *v, bool has_view, bool render, int want_textype) {
    TexBackend *b = vk_tex(t, render);
    if (!has_view) v = NULL;
    VkFormat fmt = b->format;
    if (v && (v->setmask & 4) && !(b->aspect & (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT))) {
        VkFormat vf = fmt_of(v->format).vf;
        if (vk_format(t->format) == b->format) fmt = vf;  // (fallback images keep their own format)
    }
    uint32_t lv0 = v && (v->setmask & 1) ? v->base_level : 0;
    uint32_t nlv = v && (v->setmask & 1) && v->num_levels ? v->num_levels : b->levels - (lv0 < b->levels ? lv0 : 0);
    uint32_t ly0 = v && (v->setmask & 2) ? v->min_layer : 0;
    uint32_t nly = v && (v->setmask & 2) && v->num_layers ? v->num_layers : b->layers - (ly0 < b->layers ? ly0 : 0);
    if (lv0 >= b->levels) lv0 = b->levels - 1;
    if (lv0 + nlv > b->levels) nlv = b->levels - lv0;
    if (ly0 >= b->layers) ly0 = b->layers - 1;
    if (ly0 + nly > b->layers) nly = b->layers - ly0;
    if (b->late > lv0 && !render) {  // (its largest levels are still to come)
        uint32_t skip = b->late - lv0;
        if (nlv > skip) lv0 += skip, nlv -= skip;
        else vk_tex_whole(b);  // (a view of just those)
    }
    if (render) {
        VkImageViewType type = b->base_type == VK_IMAGE_VIEW_TYPE_3D ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
        // 3D: storage images only (exec.c image_view asks with the shader's type) - the volumetric fog volume. It got
        // no view before, so its descriptor was never written and the writer stored through whatever a recycled set
        // held: the fog worked by luck, and in the intro's first shot every froxel stayed zero (a black screen).
        // (3D render targets: not used by the game)
        if (b->base_type == VK_IMAGE_VIEW_TYPE_3D)
            return want_textype == TEXTYPE_3D ? vk_image_view(b, VK_IMAGE_VIEW_TYPE_3D, fmt, lv0, 1, 0, 1, IDENTITY, b->aspect)
                                              : VK_NULL_HANDLE;
        uint32_t rl = vk_render_layers(t, v, v != NULL);
        if (rl > 1) return vk_image_view(b, VK_IMAGE_VIEW_TYPE_2D_ARRAY, fmt, lv0, 1, ly0, rl, IDENTITY, b->aspect);
        return vk_image_view(b, type, fmt, lv0, 1, ly0, 1, IDENTITY, b->aspect);
    }
    VkImageAspectFlags aspect = b->aspect & VK_IMAGE_ASPECT_DEPTH_BIT ? VK_IMAGE_ASPECT_DEPTH_BIT : b->aspect;
    VkComponentMapping sw = IDENTITY;
    if (!(b->aspect & (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT)) && b->samples == 1) {
        const uint8_t *s = v && (v->setmask & 8) ? v->swizzle : t->swizzle;
        uint8_t c[4];
        for (int i = 0; i < 4; i++) c[i] = s[i] <= 5 ? s[i] : (uint8_t)(2 + i);
        if (c[0] || c[1] || c[2] || c[3]) {  // never set: identity
            if (fmt_of(t->format).alpha_one)
                for (int i = 0; i < 4; i++) if (c[i] == 5) c[i] = 1;
            // NVN swizzle 0 zero, 1 one, 2..5 r,g,b,a == VkComponentSwizzle - 1
            sw = (VkComponentMapping){(VkComponentSwizzle)(c[0] + 1), (VkComponentSwizzle)(c[1] + 1), (VkComponentSwizzle)(c[2] + 1),
                                      (VkComponentSwizzle)(c[3] + 1)};
        } else if (fmt_of(t->format).alpha_one) {
            sw.a = VK_COMPONENT_SWIZZLE_ONE;
        }
    }
    fmt = sampled_format(fmt);
    VkImageViewType want = view_type_for(want_textype);
    VkImageViewType have = b->base_type;
    if (b->samples > 1) return vk_dummy_view(want_textype);  // multisampled images can't be sampled as 2D
    if (want == have) {
        if (have == VK_IMAGE_VIEW_TYPE_CUBE) nly = 6;
        return vk_image_view(b, want, fmt, lv0, nlv, ly0, nly, sw, aspect);
    }
    if (want == VK_IMAGE_VIEW_TYPE_2D && (have == VK_IMAGE_VIEW_TYPE_2D_ARRAY || have == VK_IMAGE_VIEW_TYPE_CUBE))
        return vk_image_view(b, want, fmt, lv0, nlv, ly0, 1, sw, aspect);
    if (want == VK_IMAGE_VIEW_TYPE_2D_ARRAY && (have == VK_IMAGE_VIEW_TYPE_2D || have == VK_IMAGE_VIEW_TYPE_CUBE))
        return vk_image_view(b, want, fmt, lv0, nlv, ly0, have == VK_IMAGE_VIEW_TYPE_CUBE ? nly : 1, sw, aspect);
    if (want == VK_IMAGE_VIEW_TYPE_CUBE && have == VK_IMAGE_VIEW_TYPE_2D_ARRAY && b->layers >= 6 && b->width == b->height)
        return vk_image_view(b, want, fmt, lv0, nlv, ly0 + 6 <= b->layers ? ly0 : 0, 6, sw, aspect);
    if (want == VK_IMAGE_VIEW_TYPE_1D_ARRAY && have == VK_IMAGE_VIEW_TYPE_1D)
        return vk_image_view(b, want, fmt, lv0, nlv, 0, 1, sw, aspect);
    static int nlog;
    if (nlog++ < 30) LOG("[tex] type mismatch: want %d have %d (%ux%ux%u target %u fmt %#x layers %u)\n", want, have, t->width,
                         t->height, t->depth, t->target, t->format, b->layers);
    return vk_dummy_view(want_textype);
}

// 1x1 black textures for unbound slots, per type
VkImageView vk_dummy_view(int textype) {
    static TexBackend dummies[10];
    static VkImageView views[10];
    if (textype < 0 || textype >= 10) textype = TEXTYPE_2D;
    if (views[textype]) return views[textype];
    TexBackend *b = &dummies[textype];
    VkImageViewType vt = view_type_for(textype);
    bool cube = vt == VK_IMAGE_VIEW_TYPE_CUBE || vt == VK_IMAGE_VIEW_TYPE_CUBE_ARRAY;
    VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .flags = cube ? VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT : 0,
                            .imageType = vt == VK_IMAGE_VIEW_TYPE_3D ? VK_IMAGE_TYPE_3D
                                       : vt == VK_IMAGE_VIEW_TYPE_1D || vt == VK_IMAGE_VIEW_TYPE_1D_ARRAY ? VK_IMAGE_TYPE_1D : VK_IMAGE_TYPE_2D,
                            .format = VK_FORMAT_R8G8B8A8_UNORM, .extent = {1, 1, 1}, .mipLevels = 1, .arrayLayers = cube ? 6 : 1,
                            .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                            .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT};
    VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &b->image, &b->mem, NULL));
    VkCommandBuffer cb = vk_upload_cmd();
    vk_image_init_layout(cb, b->image, VK_IMAGE_ASPECT_COLOR_BIT);
    VkClearColorValue zero = {{0, 0, 0, 0}};
    VkImageSubresourceRange all = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, cube ? 6 : 1};
    vkCmdClearColorImage(cb, b->image, VK_IMAGE_LAYOUT_GENERAL, &zero, 1, &all);
    b->format = VK_FORMAT_R8G8B8A8_UNORM;
    b->levels = 1;
    b->layers = cube ? 6 : 1;
    views[textype] = vk_image_view(b, vt, b->format, 0, 1, 0, cube ? 6 : 1, IDENTITY, VK_IMAGE_ASPECT_COLOR_BIT);
    return views[textype];
}

// ================================================================== samplers
static VkCompareOp compare_op(uint32_t f) {
    switch (f) {
    case 1: return VK_COMPARE_OP_NEVER;
    case 2: return VK_COMPARE_OP_LESS;
    case 3: return VK_COMPARE_OP_EQUAL;
    case 4: return VK_COMPARE_OP_LESS_OR_EQUAL;
    case 5: return VK_COMPARE_OP_GREATER;
    case 6: return VK_COMPARE_OP_NOT_EQUAL;
    case 7: return VK_COMPARE_OP_GREATER_OR_EQUAL;
    default: return VK_COMPARE_OP_ALWAYS;
    }
}

// Texture filtering (Video tab, g_settings.aniso; LARECOMP_ANISO overrides): anisotropic filtering forced on the
// game's mipmapped, linearly filtered samplers (depth compare ones aside), so floors and walls seen at an angle keep
// their detail instead of fading into smaller mips. 0 = the game's own. A change applies at once: each sampler is made
// again on its next use (backend_gen). Samplers are shared by their settings - the same few hundred serve every pool
// entry, switching back finds the old ones, and Vulkan's sampler count limit (4000) stays far off.
static int aniso_setting(void) {
    static int env = -2;
    if (env == -2) env = getenv("LARECOMP_ANISO") ? atoi(getenv("LARECOMP_ANISO")) : -1;
    return env >= 0 ? env : g_settings.aniso;
}

typedef struct {
    VkFilter mag, min;
    VkSamplerMipmapMode mip;
    VkSamplerAddressMode u, v, w;
    float min_lod, max_lod, bias, aniso;
    VkBool32 aniso_on, compare_on;
    VkCompareOp compare;
    VkBorderColor border;
    float border_rgba[4];
} SamplerKey;

static VkSampler sampler_shared(const VkSamplerCreateInfo *si, const float *border_rgba) {
    static struct { SamplerKey k; VkSampler s; } *tab;
    static int n, cap;
    SamplerKey k;
    memset(&k, 0, sizeof k);  // (padding: keys compare with memcmp)
    k.mag = si->magFilter, k.min = si->minFilter, k.mip = si->mipmapMode;
    k.u = si->addressModeU, k.v = si->addressModeV, k.w = si->addressModeW;
    k.min_lod = si->minLod, k.max_lod = si->maxLod, k.bias = si->mipLodBias;
    k.aniso_on = si->anisotropyEnable, k.aniso = si->anisotropyEnable ? si->maxAnisotropy : 0;
    k.compare_on = si->compareEnable, k.compare = si->compareEnable ? si->compareOp : 0;
    k.border = si->borderColor;
    if (si->borderColor == VK_BORDER_COLOR_FLOAT_CUSTOM_EXT) memcpy(k.border_rgba, border_rgba, 16);
    for (int i = 0; i < n; i++)
        if (!memcmp(&tab[i].k, &k, sizeof k)) return tab[i].s;
    if (n == cap) tab = realloc(tab, (cap = cap ? cap * 2 : 64) * sizeof *tab);
    VK_CHECK(vkCreateSampler(g_vk.dev, si, NULL, &tab[n].s));
    tab[n].k = k;
    return tab[n++].s;
}

VkSampler vk_sampler(NvnSamplerDesc *d) {
    static int aniso = -1;
    static uint32_t gen = 1;
    int a = aniso_setting();
    if (a != aniso) {
        if (aniso >= 0) LOG("[sampler] texture filtering: %dx anisotropic%s\n", a > 1 ? a : 1, a > 1 ? "" : " (the game's own)");
        if (aniso >= 0) gen++;
        aniso = a;
    }
    if (d->backend && d->backend_gen == gen) return (VkSampler)d->backend;
    VkSamplerCreateInfo si = {.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    si.magFilter = d->mag_filter == 1 ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    uint32_t mf = d->min_filter;
    si.minFilter = (mf == 1 || mf == 3 || mf == 5) ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    si.mipmapMode = mf == 4 || mf == 5 ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST;
    VkSamplerAddressMode modes[3];
    bool border = false;
    for (int i = 0; i < 3; i++) {
        switch (d->wrap[i]) {
        case 0: case 7: modes[i] = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE; break;
        case 1: modes[i] = VK_SAMPLER_ADDRESS_MODE_REPEAT; break;
        case 2: case 3:  // (a device without mirror-clamp: mirrored repeat, the same within one mirroring)
            modes[i] = g_vk.mirror_clamp ? VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE : VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
            break;
        case 4: case 5: modes[i] = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER; border = true; break;
        case 6: modes[i] = VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT; break;
        default: modes[i] = VK_SAMPLER_ADDRESS_MODE_REPEAT;
        }
    }
    si.addressModeU = modes[0]; si.addressModeV = modes[1]; si.addressModeW = modes[2];
    si.minLod = d->lod_min;
    si.maxLod = d->lod_max > 1000 ? VK_LOD_CLAMP_NONE : d->lod_max;
    if (mf <= 1) si.maxLod = si.minLod + 0.25f;  // not mipmapped: stay on the base level
    if (si.maxLod < si.minLod) si.maxLod = si.minLod;
    si.mipLodBias = d->lod_bias;
    if (d->max_aniso > 1) { si.anisotropyEnable = VK_TRUE; si.maxAnisotropy = fminf(d->max_aniso, 16); }
    // forced: a linear minifying filter between mips (3: linear, mip nearest; 5: trilinear), linear magnification
    if (a > 1 && (mf == 3 || mf == 5) && si.magFilter == VK_FILTER_LINEAR && !d->compare_mode && a > si.maxAnisotropy) {
        si.anisotropyEnable = VK_TRUE;
        si.maxAnisotropy = (float)a;
    }
    if (si.anisotropyEnable) {
        float lim = g_vk.props.limits.maxSamplerAnisotropy;
        if (si.maxAnisotropy > lim) si.maxAnisotropy = lim;
        if (si.maxAnisotropy <= 1) si.anisotropyEnable = VK_FALSE;
    }
    if (getenv("LARECOMP_LOG_SAMPLERS"))
        LOG("[sampler] min %u mag %u lod %g..%g bias %g aniso %g -> %g wrap %u %u compare %u\n", mf, d->mag_filter,
            d->lod_min, d->lod_max, d->lod_bias, d->max_aniso, si.anisotropyEnable ? si.maxAnisotropy : 1, d->wrap[0],
            d->wrap[1], d->compare_mode);
    static float lodmin = -1;
    if (lodmin < 0) lodmin = getenv("LARECOMP_LOD_MIN") ? (float)atof(getenv("LARECOMP_LOD_MIN")) : 0;
    if (lodmin > 0 && mf > 1) si.minLod = fmaxf(si.minLod, lodmin);
    static int stest = -1;
    if (stest < 0) stest = getenv("LARECOMP_SAMPLER_TEST") != NULL;
    if (stest && mf > 1) { si.minLod = 0; si.maxLod = VK_LOD_CLAMP_NONE; si.anisotropyEnable = VK_TRUE; si.maxAnisotropy = 16; }
    if (d->compare_mode) {
        si.compareEnable = VK_TRUE;
        si.compareOp = getenv("LARECOMP_NO_SHADOW") ? VK_COMPARE_OP_ALWAYS : compare_op(d->compare_func);
    }
    VkSamplerCustomBorderColorCreateInfoEXT cb = {.sType = VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_CREATE_INFO_EXT};
    if (border) {
        const float *c = d->border;
        if (c[0] == 0 && c[1] == 0 && c[2] == 0 && c[3] == 0) si.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
        else if (c[0] == 0 && c[1] == 0 && c[2] == 0 && c[3] == 1) si.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK;
        else if (c[0] == 1 && c[1] == 1 && c[2] == 1 && c[3] == 1) si.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE;
        else if (g_vk.custom_border) {
            memcpy(cb.customBorderColor.float32, c, 16);
            si.borderColor = VK_BORDER_COLOR_FLOAT_CUSTOM_EXT;
            si.pNext = &cb;
        } else si.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
    }
    VkSampler s = sampler_shared(&si, d->border);
    d->backend = (void *)s;
    d->backend_gen = gen;
    return s;
}

VkSampler vk_default_sampler(bool linear) {
    static VkSampler s[2];
    if (!s[linear]) {
        VkSamplerCreateInfo si = {.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
                                  .magFilter = linear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST,
                                  .minFilter = linear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST,
                                  .addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
                                  .addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
                                  .addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, .maxLod = 0.25f};
        VK_CHECK(vkCreateSampler(g_vk.dev, &si, NULL, &s[linear]));
    }
    return s[linear];
}
