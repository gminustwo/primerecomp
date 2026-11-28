// The OpenGL 4.5 core functions the Vulkan-on-OpenGL layer calls (runtime/nvn/gl/vkgl.c), loaded through SDL once a
// context exists. Each is called as gl_<Name> (the system's GL headers declare the 1.1 ones as functions; the prefix
// keeps the two apart).
#pragma once
#include <SDL3/SDL_opengl.h>

#define GL_FUNCS(X) \
    X(const GLubyte *, GetString, (GLenum name)) \
    X(const GLubyte *, GetStringi, (GLenum name, GLuint index)) \
    X(void, GetIntegerv, (GLenum pname, GLint *data)) \
    X(void, GetInteger64v, (GLenum pname, GLint64 *data)) \
    X(void, GetIntegeri_v, (GLenum target, GLuint index, GLint *data)) \
    X(void, GetFloatv, (GLenum pname, GLfloat *data)) \
    X(GLenum, GetError, (void)) \
    X(void, Enable, (GLenum cap)) \
    X(void, Disable, (GLenum cap)) \
    X(void, Enablei, (GLenum target, GLuint index)) \
    X(void, Disablei, (GLenum target, GLuint index)) \
    X(void, Viewport, (GLint x, GLint y, GLsizei w, GLsizei h)) \
    X(void, Scissor, (GLint x, GLint y, GLsizei w, GLsizei h)) \
    X(void, DepthRangef, (GLfloat n, GLfloat f)) \
    X(void, ColorMaski, (GLuint buf, GLboolean r, GLboolean g, GLboolean b, GLboolean a)) \
    X(void, DepthMask, (GLboolean flag)) \
    X(void, DepthFunc, (GLenum func)) \
    X(void, StencilMaskSeparate, (GLenum face, GLuint mask)) \
    X(void, StencilFuncSeparate, (GLenum face, GLenum func, GLint ref, GLuint mask)) \
    X(void, StencilOpSeparate, (GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass)) \
    X(void, CullFace, (GLenum mode)) \
    X(void, FrontFace, (GLenum mode)) \
    X(void, PolygonMode, (GLenum face, GLenum mode)) \
    X(void, PolygonOffset, (GLfloat factor, GLfloat units)) \
    X(void, BlendFuncSeparatei, (GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcA, GLenum dstA)) \
    X(void, BlendEquationSeparatei, (GLuint buf, GLenum modeRGB, GLenum modeA)) \
    X(void, BlendColor, (GLfloat r, GLfloat g, GLfloat b, GLfloat a)) \
    X(void, LineWidth, (GLfloat w)) \
    X(void, ProvokingVertex, (GLenum mode)) \
    X(void, ClipControl, (GLenum origin, GLenum depth)) \
    X(void, Finish, (void)) \
    X(void, Flush, (void)) \
    X(void, PixelStorei, (GLenum pname, GLint param)) \
    /* buffers */ \
    X(void, CreateBuffers, (GLsizei n, GLuint *buffers)) \
    X(void, DeleteBuffers, (GLsizei n, const GLuint *buffers)) \
    X(void, NamedBufferStorage, (GLuint buffer, GLsizeiptr size, const void *data, GLbitfield flags)) \
    X(void *, MapNamedBufferRange, (GLuint buffer, GLintptr offset, GLsizeiptr length, GLbitfield access)) \
    X(GLboolean, UnmapNamedBuffer, (GLuint buffer)) \
    X(void, CopyNamedBufferSubData, (GLuint src, GLuint dst, GLintptr srcoff, GLintptr dstoff, GLsizeiptr size)) \
    X(void, ClearNamedBufferSubData, (GLuint buffer, GLenum ifmt, GLintptr off, GLsizeiptr size, GLenum fmt, GLenum type, const void *data)) \
    X(void, NamedBufferSubData, (GLuint buffer, GLintptr off, GLsizeiptr size, const void *data)) \
    X(void, BindBuffer, (GLenum target, GLuint buffer)) \
    X(void, BindBufferRange, (GLenum target, GLuint index, GLuint buffer, GLintptr off, GLsizeiptr size)) \
    /* textures and samplers */ \
    X(void, CreateTextures, (GLenum target, GLsizei n, GLuint *textures)) \
    X(void, GenTextures, (GLsizei n, GLuint *textures)) \
    X(void, DeleteTextures, (GLsizei n, const GLuint *textures)) \
    X(void, TextureView, (GLuint tex, GLenum target, GLuint orig, GLenum ifmt, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers)) \
    X(void, TextureStorage1D, (GLuint tex, GLsizei levels, GLenum ifmt, GLsizei w)) \
    X(void, TextureStorage2D, (GLuint tex, GLsizei levels, GLenum ifmt, GLsizei w, GLsizei h)) \
    X(void, TextureStorage3D, (GLuint tex, GLsizei levels, GLenum ifmt, GLsizei w, GLsizei h, GLsizei d)) \
    X(void, TextureStorage2DMultisample, (GLuint tex, GLsizei samples, GLenum ifmt, GLsizei w, GLsizei h, GLboolean fixed)) \
    X(void, TextureStorage3DMultisample, (GLuint tex, GLsizei samples, GLenum ifmt, GLsizei w, GLsizei h, GLsizei d, GLboolean fixed)) \
    X(void, TextureSubImage1D, (GLuint tex, GLint level, GLint x, GLsizei w, GLenum fmt, GLenum type, const void *pixels)) \
    X(void, TextureSubImage2D, (GLuint tex, GLint level, GLint x, GLint y, GLsizei w, GLsizei h, GLenum fmt, GLenum type, const void *pixels)) \
    X(void, TextureSubImage3D, (GLuint tex, GLint level, GLint x, GLint y, GLint z, GLsizei w, GLsizei h, GLsizei d, GLenum fmt, GLenum type, const void *pixels)) \
    X(void, CompressedTextureSubImage2D, (GLuint tex, GLint level, GLint x, GLint y, GLsizei w, GLsizei h, GLenum fmt, GLsizei size, const void *data)) \
    X(void, CompressedTextureSubImage3D, (GLuint tex, GLint level, GLint x, GLint y, GLint z, GLsizei w, GLsizei h, GLsizei d, GLenum fmt, GLsizei size, const void *data)) \
    X(void, GetTextureSubImage, (GLuint tex, GLint level, GLint x, GLint y, GLint z, GLsizei w, GLsizei h, GLsizei d, GLenum fmt, GLenum type, GLsizei bufsize, void *pixels)) \
    X(void, GetCompressedTextureSubImage, (GLuint tex, GLint level, GLint x, GLint y, GLint z, GLsizei w, GLsizei h, GLsizei d, GLsizei bufsize, void *pixels)) \
    X(void, TextureParameteri, (GLuint tex, GLenum pname, GLint param)) \
    X(void, TextureParameteriv, (GLuint tex, GLenum pname, const GLint *params)) \
    X(void, BindTextureUnit, (GLuint unit, GLuint tex)) \
    X(void, BindImageTexture, (GLuint unit, GLuint tex, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum fmt)) \
    X(void, CopyImageSubData, (GLuint src, GLenum st, GLint sl, GLint sx, GLint sy, GLint sz, GLuint dst, GLenum dt, GLint dl, GLint dx, GLint dy, GLint dz, GLsizei w, GLsizei h, GLsizei d)) \
    X(void, ClearTexSubImage, (GLuint tex, GLint level, GLint x, GLint y, GLint z, GLsizei w, GLsizei h, GLsizei d, GLenum fmt, GLenum type, const void *data)) \
    X(void, CreateSamplers, (GLsizei n, GLuint *samplers)) \
    X(void, DeleteSamplers, (GLsizei n, const GLuint *samplers)) \
    X(void, SamplerParameteri, (GLuint s, GLenum pname, GLint param)) \
    X(void, SamplerParameterf, (GLuint s, GLenum pname, GLfloat param)) \
    X(void, SamplerParameterfv, (GLuint s, GLenum pname, const GLfloat *params)) \
    X(void, BindSampler, (GLuint unit, GLuint s)) \
    /* framebuffers */ \
    X(void, CreateFramebuffers, (GLsizei n, GLuint *fbs)) \
    X(void, DeleteFramebuffers, (GLsizei n, const GLuint *fbs)) \
    X(void, NamedFramebufferTexture, (GLuint fb, GLenum attachment, GLuint tex, GLint level)) \
    X(void, NamedFramebufferTextureLayer, (GLuint fb, GLenum attachment, GLuint tex, GLint level, GLint layer)) \
    X(void, NamedFramebufferDrawBuffers, (GLuint fb, GLsizei n, const GLenum *bufs)) \
    X(void, NamedFramebufferReadBuffer, (GLuint fb, GLenum mode)) \
    X(GLenum, CheckNamedFramebufferStatus, (GLuint fb, GLenum target)) \
    X(void, BindFramebuffer, (GLenum target, GLuint fb)) \
    X(void, ClearNamedFramebufferfv, (GLuint fb, GLenum buffer, GLint drawbuffer, const GLfloat *value)) \
    X(void, ClearNamedFramebufferiv, (GLuint fb, GLenum buffer, GLint drawbuffer, const GLint *value)) \
    X(void, ClearNamedFramebufferuiv, (GLuint fb, GLenum buffer, GLint drawbuffer, const GLuint *value)) \
    X(void, ClearNamedFramebufferfi, (GLuint fb, GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil)) \
    X(void, BlitNamedFramebuffer, (GLuint src, GLuint dst, GLint sx0, GLint sy0, GLint sx1, GLint sy1, GLint dx0, GLint dy0, GLint dx1, GLint dy1, GLbitfield mask, GLenum filter)) \
    /* vertex input */ \
    X(void, CreateVertexArrays, (GLsizei n, GLuint *arrays)) \
    X(void, DeleteVertexArrays, (GLsizei n, const GLuint *arrays)) \
    X(void, BindVertexArray, (GLuint array)) \
    X(void, EnableVertexArrayAttrib, (GLuint vao, GLuint index)) \
    X(void, VertexArrayAttribFormat, (GLuint vao, GLuint index, GLint size, GLenum type, GLboolean norm, GLuint off)) \
    X(void, VertexArrayAttribIFormat, (GLuint vao, GLuint index, GLint size, GLenum type, GLuint off)) \
    X(void, VertexArrayAttribBinding, (GLuint vao, GLuint index, GLuint binding)) \
    X(void, VertexArrayBindingDivisor, (GLuint vao, GLuint binding, GLuint divisor)) \
    X(void, VertexArrayVertexBuffer, (GLuint vao, GLuint binding, GLuint buffer, GLintptr off, GLsizei stride)) \
    X(void, VertexArrayElementBuffer, (GLuint vao, GLuint buffer)) \
    X(void, VertexAttrib4f, (GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w)) \
    /* programs */ \
    X(GLuint, CreateShader, (GLenum type)) \
    X(void, ShaderSource, (GLuint shader, GLsizei count, const GLchar *const *strings, const GLint *lengths)) \
    X(void, CompileShader, (GLuint shader)) \
    X(void, GetShaderiv, (GLuint shader, GLenum pname, GLint *params)) \
    X(void, GetShaderInfoLog, (GLuint shader, GLsizei max, GLsizei *len, GLchar *log)) \
    X(void, DeleteShader, (GLuint shader)) \
    X(GLuint, CreateProgram, (void)) \
    X(void, AttachShader, (GLuint program, GLuint shader)) \
    X(void, DetachShader, (GLuint program, GLuint shader)) \
    X(void, LinkProgram, (GLuint program)) \
    X(void, GetProgramiv, (GLuint program, GLenum pname, GLint *params)) \
    X(void, GetProgramInfoLog, (GLuint program, GLsizei max, GLsizei *len, GLchar *log)) \
    X(void, DeleteProgram, (GLuint program)) \
    X(void, UseProgram, (GLuint program)) \
    X(GLint, GetUniformLocation, (GLuint program, const GLchar *name)) \
    X(void, ProgramUniform1i, (GLuint program, GLint loc, GLint v)) \
    X(void, ProgramParameteri, (GLuint program, GLenum pname, GLint value)) \
    X(void, GetProgramBinary, (GLuint program, GLsizei bufsize, GLsizei *len, GLenum *fmt, void *binary)) \
    X(void, ProgramBinary, (GLuint program, GLenum fmt, const void *binary, GLsizei len)) \
    /* drawing */ \
    X(void, DrawArraysInstancedBaseInstance, (GLenum mode, GLint first, GLsizei count, GLsizei inst, GLuint baseinst)) \
    X(void, DrawElementsInstancedBaseVertexBaseInstance, (GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei inst, GLint basevertex, GLuint baseinst)) \
    X(void, DispatchCompute, (GLuint x, GLuint y, GLuint z)) \
    X(void, MemoryBarrier, (GLbitfield barriers)) \
    /* queries and sync */ \
    X(void, CreateQueries, (GLenum target, GLsizei n, GLuint *ids)) \
    X(void, DeleteQueries, (GLsizei n, const GLuint *ids)) \
    X(void, BeginQuery, (GLenum target, GLuint id)) \
    X(void, EndQuery, (GLenum target)) \
    X(void, QueryCounter, (GLuint id, GLenum target)) \
    X(void, GetQueryBufferObjectui64v, (GLuint id, GLuint buffer, GLenum pname, GLintptr offset)) \
    X(GLsync, FenceSync, (GLenum condition, GLbitfield flags)) \
    X(GLenum, ClientWaitSync, (GLsync sync, GLbitfield flags, GLuint64 timeout)) \
    X(void, DeleteSync, (GLsync sync)) \
    X(void, DebugMessageCallback, (void (APIENTRY *cb)(GLenum, GLenum, GLuint, GLenum, GLsizei, const GLchar *, const void *), const void *user))

#define GL_FN_DECL(ret, name, args) typedef ret (APIENTRY *PFN_gl_##name) args; extern PFN_gl_##name gl_##name;
GL_FUNCS(GL_FN_DECL)
#undef GL_FN_DECL

// Loads them all with the context current; the name of the first one missing, or NULL
const char *glfn_load(void);
