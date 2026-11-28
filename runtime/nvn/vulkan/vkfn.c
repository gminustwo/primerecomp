// Vulkan function pointers (vkfn.h): the system's loader or the Vulkan-on-OpenGL layer.
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include "vk.h"
#include "../gl/vkgl.h"

#define VKFN_DEF(n) PFN_##n n;
VK_FUNCS(VKFN_DEF)
#undef VKFN_DEF
PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr;

static void load_global(void) {
#define LOAD(n) n = (PFN_##n)vkGetInstanceProcAddr(NULL, #n);
    VK_FUNCS_GLOBAL(LOAD)
#undef LOAD
}

bool vkfn_load_vulkan(void) {
    if (!SDL_Vulkan_LoadLibrary(NULL)) {
        LOG("[vk] no Vulkan loader: %s\n", SDL_GetError());
        return false;
    }
    vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
    if (!vkGetInstanceProcAddr) return false;
    load_global();
    return vkCreateInstance != NULL;
}

void vkfn_load_gl(void) {
    vkGetInstanceProcAddr = vkgl_get_instance_proc_addr;
    load_global();
}

void vkfn_load_instance(void *inst) {
#define LOAD(n) n = (PFN_##n)vkGetInstanceProcAddr((VkInstance)inst, #n);
    VK_FUNCS_INSTANCE(LOAD)
    VK_FUNCS_DEVICE(LOAD)
#undef LOAD
}
