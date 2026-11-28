// Vulkan on OpenGL 4.5: the part of Vulkan the renderer (runtime/nvn/vulkan) uses, implemented on an OpenGL context,
// for GPUs and drivers without Vulkan (issue #125). The renderer runs unchanged on it - every fix for the game stays in
// one place. vkfn.c takes its functions from vkgl_get_instance_proc_addr.
//
// What it reports: one GPU (the context's renderer) at Vulkan 1.3 with dynamic rendering, synchronization2, timeline
// semaphores and extended dynamic state - all of them cheap on OpenGL, where every piece of state is dynamic - and none
// of the extensions for importing host memory (the renderer mirrors the guest heap instead: exec.c gmem_mirror).
//  - Memory: an allocation for buffers is one GL buffer (persistently mapped where host-visible); images have a memory
//    type of their own that holds nothing - each image is a GL texture made at creation.
//  - Shaders: SPIR-V to GLSL 4.50 through SPIRV-Cross when a pipeline is made, with every (set, binding) of its layout
//    given a GL binding point of its kind (vkgl_pipe.c). Push constants are a uniform buffer at binding 0.
//  - Command buffers are recorded and played on the GL context at submission (vkgl_cmd.c).
//  - Coordinates: memory row 0 is row 0 on both APIs, so images need no flipping; a negative viewport height (the
//    renderer's y-up NDC) is glClipControl's GL_UPPER_LEFT, depth is GL_ZERO_TO_ONE. Presenting flips the window image.
//  - Threads: each thread that calls in gets its own context sharing the first one's objects; per-context objects
//    (framebuffers, vertex arrays, queries) are made in the context that uses them.
#pragma once
#include <stdbool.h>
#include <SDL3/SDL.h>
#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES
#endif
#include <vulkan/vulkan.h>

PFN_vkVoidFunction VKAPI_CALL vkgl_get_instance_proc_addr(VkInstance inst, const char *name);
// The window's GL context (the window was made with SDL_WINDOW_OPENGL) and the surface the swapchain presents to.
// False (logged) if OpenGL 4.5 or a function or extension it needs is missing.
bool vkgl_create_surface(SDL_Window *window, VkSurfaceKHR *out);
// Whether this computer can run the renderer on OpenGL: a hidden window's context is made and checked
bool vkgl_probe(char *why, size_t n);
const char *vkgl_description(void);  // "<renderer> (<GL version>)" for the log and bug reports
