// Vulkan on OpenGL (vkgl.h): objects and helpers shared by vkgl.c, vkgl_cmd.c and vkgl_pipe.c.
#pragma once
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "vkgl.h"
#include "glfn.h"
#include "../../rt.h"  // LOG

#define VKGL_MAX_SETS 8
#define VKGL_MAX_VB 32
#define VKGL_PUSH_SIZE 128
#define VKGL_PUSH_SLOT 0  // the push constants' uniform buffer binding (descriptor sets' uniform buffers from 1)

// ---- contexts (vkgl.c)
typedef struct VkglCtx {
    SDL_GLContext gl;
    SDL_Window *win;  // what it's made current with: the game window (contexts that present), else a hidden one of its
                      // own (WGL made current on one window from several threads at once fails now and then)
    int id;          // 0..VKGL_MAX_CTX-1: per-context caches index by it
    bool sticky;     // kept by the thread that took it (replay / present); else lent for one call (vkgl_enter)
    _Atomic int busy;
} VkglCtx;
#define VKGL_MAX_CTX 12
// GL calls on this thread: its own context, or one lent from the pool until vkgl_leave (glFinish there: objects made
// in a lent context are complete before another context uses them)
void vkgl_enter(void);
void vkgl_leave(void);
VkglCtx *vkgl_sticky(void);  // this thread's own context (a thread that submits or presents); NULL when out of them
extern SDL_Window *vkgl_window;

// ---- formats (vkgl.c)
typedef struct {
    VkFormat vk;
    GLenum internal, format, type;  // (format/type: for transfers; compressed: format = 0)
    uint8_t bpb, bw, bh;            // bytes per block, block size (1x1 uncompressed)
    uint8_t kind;                   // 0 float/norm, 1 sint, 2 uint, 3 depth, 4 stencil, 5 depth+stencil
    // as a vertex attribute: components, GL type, normalized, integer (0: not a vertex format)
    uint8_t vsize, vnorm, vint;
    GLenum vtype;
    bool renderable;
} VkglFmt;
const VkglFmt *vkgl_fmt(VkFormat f);  // NULL: not supported

// ---- memory, buffers, images, views, samplers
typedef struct {
    uint64_t size;
    uint32_t type;
    GLuint buf;  // (buffer memory types)
    uint8_t *map;
} VkglMemory;

typedef struct {
    uint64_t size;
    VkglMemory *mem;
    uint64_t off;
} VkglBuffer;

typedef struct {
    VkImageType type;
    VkFormat format;
    const VkglFmt *fmt;
    uint32_t w, h, d, levels, layers, samples;
    VkImageCreateFlags flags;
    GLuint tex;
    GLenum target;
    uint64_t id;  // unique (per-context framebuffer caches key on it)
} VkglImage;

typedef struct {
    VkglImage *img;
    GLuint tex;    // a texture view, or the image's own texture (whole image, same format, no swizzle)
    GLenum target;
    VkFormat format;
    const VkglFmt *fmt;
    uint32_t base_level, levels, base_layer, layers;
    VkImageAspectFlags aspect;
    uint64_t id;  // unique: framebuffer caches key on it, and drop what used it once it's destroyed
} VkglView;

typedef struct { GLuint s; } VkglSampler;

// ---- descriptors (vkgl_pipe.c)
enum { VKGL_UBO, VKGL_SSBO, VKGL_TEX, VKGL_IMG, VKGL_KINDS };
typedef struct {
    uint32_t binding, count;
    VkDescriptorType type;
    uint8_t kind;   // VKGL_*
    uint32_t base;  // first descriptor of it in a set (VkglSet.d)
} VkglBinding;
typedef struct {
    uint32_t n, total;
    VkglBinding b[];
} VkglSetLayout;
typedef struct {
    VkDescriptorType type;
    VkglBuffer *buf;
    uint64_t off, range;
    VkglView *view;
    VkglSampler *smp;
} VkglDesc;
typedef struct {
    VkglSetLayout *layout;
    VkglDesc d[];
} VkglSet;
typedef struct {
    uint32_t nsets;
    VkglSetLayout *sets[VKGL_MAX_SETS];
    uint32_t *slot[VKGL_MAX_SETS];  // per set, per descriptor (VkglBinding.base + element): its GL binding point
    uint32_t push_size;
} VkglPipeLayout;
const VkglBinding *vkgl_binding(const VkglSetLayout *l, uint32_t binding);

// ---- pipelines (vkgl_pipe.c)
typedef struct {
    bool compute;
    VkglPipeLayout *layout;
    GLuint prog;
    GLint base_instance_loc;  // SPIRV-Cross's base instance uniform (gl_InstanceIndex), -1: unused
    uint32_t local[3];        // (compute) work group size
    // graphics
    GLenum mode;              // GL primitive type
    bool restart;
    uint32_t nattr;
    struct { uint32_t loc, binding, off; const VkglFmt *fmt; } attr[32];  // (binding: GL's - the index into bind[])
    uint32_t nbind;
    struct { uint32_t binding, stride, divisor; } bind[VKGL_MAX_VB];
    uint32_t vb_stride[VKGL_MAX_VB];
    bool depth_clamp, discard, line_mode;
    GLenum cull, front;
    bool cull_on, depth_bias_on;
    float bias_const, bias_clamp, bias_slope, line_width;
    uint32_t samples;
    bool a2c, sample_shading;
    bool depth_test, depth_write, stencil_test;
    GLenum depth_op;
    struct { GLenum fail, pass, zfail, func; uint32_t cmask, wmask, ref; } st[2];
    uint32_t ncolor;
    struct { bool on; GLenum src, dst, srca, dsta, op, opa; uint8_t mask; } blend[8];
    float blend_const[4];
    uint64_t dyn;  // VkDynamicState bits set dynamically (1ull << value; the extended ones folded to 32+)
    uint32_t clip;  // clip distances the vertex / geometry shader writes (GL enables each: GL_CLIP_DISTANCEi)
    GLuint vao[VKGL_MAX_CTX];  // per context
} VkglPipeline;
#define VKGL_DYN_BIT(s) (1ull << ((s) < 32 ? (s) : 32 + ((s) - VK_DYNAMIC_STATE_CULL_MODE) % 31))

// ---- command buffers (vkgl_cmd.c)
typedef struct VkglCmdBuf {
    uint8_t *data;
    size_t len, cap;
} VkglCmdBuf;
// Plays a recorded command buffer on this thread's context (sticky). seq: the submission it belongs to.
void vkgl_replay(VkglCmdBuf *cb, uint64_t seq);
void vkgl_ctx_collect(void);  // (at each submission) per-context objects of destroyed views and pipelines freed

// ---- queries (vkgl.c / vkgl_cmd.c)
typedef struct {
    VkQueryType type;
    uint32_t count;
    GLuint buf;              // results, 8 bytes each (written on the GPU: glGetQueryBufferObjectui64v)
    uint64_t *map;
    uint64_t *seq;           // per query: the submission that wrote it (0: none since its reset)
    GLuint *gl[VKGL_MAX_CTX];  // per context: the query objects
} VkglQueryPool;

// ---- submissions (vkgl.c)
uint64_t vkgl_completed(void);           // the newest submission finished
void vkgl_wait(uint64_t seq);            // until that submission has finished
uint64_t vkgl_next_seq(void);            // the number the next submission gets

// Destroyed views (vkgl.c), for the per-context framebuffers holding them: their ids since *pos (advanced) through fn;
// false if more died than the record keeps (the caller drops all its framebuffers instead)
void vkgl_view_dead(uint64_t id);
bool vkgl_dead_since(uint64_t *pos, void (*fn)(uint64_t id, void *arg), void *arg);
