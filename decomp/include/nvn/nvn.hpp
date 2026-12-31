#pragma once

#include "types.h"

// The console's graphics library, as far as the game's own code shows it. Its objects are only
// storage here, of the size the game gives them; the functions are the pointers that
// src/nvn/nvn_loader.cpp fills in. What the parameters are is worked out from the calls, and values
// are numbers, as their names aren't in the game.

struct NVNdevice {
  ulong mStorage[0x3000 / 8];
};
struct NVNqueue {
  ulong mStorage[0x2000 / 8];
};
struct NVNmemoryPool {
  ulong mStorage[0x100 / 8];
};
struct NVNbuffer {
  ulong mStorage[0x30 / 8];
};
struct NVNtexture {
  ulong mStorage[0x80 / 8];
};
struct NVNtextureView {
  ulong mStorage[0x10 / 8];
};
struct NVNsampler {
  ulong mStorage[0x40 / 8];
};
struct NVNprogram {
  ulong mStorage[0x80 / 8];
};
struct NVNwindow {
  ulong mStorage[0x180 / 8];
};
struct NVNsync {
  ulong mStorage[0x40 / 8];
};
struct NVNcommandBuffer {
  ulong mStorage[0xa0 / 8];
};
struct NVNtexturePool {
  ulong mStorage[0x20 / 8];
};
struct NVNsamplerPool {
  ulong mStorage[0x20 / 8];
};

struct NVNdeviceBuilder {
  ulong mStorage[0x40 / 8];
};
struct NVNqueueBuilder {
  ulong mStorage[0x40 / 8];
};
struct NVNmemoryPoolBuilder {
  ulong mStorage[0x40 / 8];
};
struct NVNbufferBuilder {
  ulong mStorage[0x40 / 8];
};
struct NVNtextureBuilder {
  ulong mStorage[0x80 / 8];
};
struct NVNsamplerBuilder {
  ulong mStorage[0x40 / 8];
};
struct NVNwindowBuilder {
  ulong mStorage[0x40 / 8];
};

struct NVNblendState {
  ulong mStorage[1];
};
struct NVNcolorState {
  uint mStorage[1];
};
struct NVNdepthStencilState {
  ulong mStorage[1];
};
struct NVNpolygonState {
  uint mStorage[1];
};
struct NVNchannelMaskState {
  uint mStorage[1];
};
struct NVNmultisampleState {
  ulong mStorage[3];
};
struct NVNvertexAttribState {
  uint mStorage[1];
};
struct NVNvertexStreamState {
  ulong mStorage[1];
};

// The game fills these in itself.
struct NVNcopyRegion {
  uint mX;
  uint mY;
  uint mZ;
  uint mWidth;
  uint mHeight;
  uint mDepth;
};
struct NVNbufferRange {
  ulong mAddress;
  ulong mSize;
};
// The code of one shader stage.
struct NVNshaderData {
  ulong mData; // where the graphics card finds it
  const void* mControl;
};
// The time and value of a counter that the graphics card writes.
enum NVNcounterType : int { // only the values that are used
  NVN_COUNTER_TYPE_TIMESTAMP,
  NVN_COUNTER_TYPE_SAMPLES_PASSED,
  NVN_COUNTER_TYPE_ZCULL_STATS = 15,
};
struct NVNcounterData {
  ulong mCounter;
  ulong mTimestamp;
};
struct NVNtextureSparseTileLayout {
  uint mStorage[0x24 / 4];
};
struct NVNmappingRequest {
  NVNmemoryPool* mPool;
  ulong mPhysicalOffset;
  ulong mVirtualOffset;
  ulong mSize;
  int mStorageClass;
  int x24_;
};

typedef ulong NVNcommandHandle;

enum NVNdeviceInfo : int {};
enum NVNwindowOriginMode : int {};
enum NVNcommandBufferMemoryEvent : int {};

typedef void (*NVNcommandBufferMemoryCallback)(NVNcommandBuffer* commands,
                                               NVNcommandBufferMemoryEvent event, ulong minSize,
                                               void* data);

typedef void* (*GetProcAddress)(NVNdevice* device, const char* name);

extern "C" {
// Fills in all the pointers below.
void nvnLoadCProcs(NVNdevice* device, GetProcAddress getProcAddress);
// The library's only function that the game calls by name.
void* nvnBootstrapLoader(const char* name);

extern void (*pfnc_nvnDeviceBuilderSetDefaults)(NVNdeviceBuilder* builder);
extern void (*pfnc_nvnDeviceBuilderSetFlags)(NVNdeviceBuilder* builder, int flags);
extern uchar (*pfnc_nvnDeviceInitialize)(NVNdevice* device, const NVNdeviceBuilder* builder);
extern void (*pfnc_nvnDeviceFinalize)(NVNdevice* device);
extern void (*pfnc_nvnDeviceGetInteger)(const NVNdevice* device, NVNdeviceInfo info, int* value);
extern uchar (*pfnc_nvnDeviceRegisterFastClearColor)(NVNdevice* device, const float* color,
                                                     int format);
extern uchar (*pfnc_nvnDeviceRegisterFastClearDepth)(NVNdevice* device, float depth);
extern void (*pfnc_nvnDeviceSetWindowOriginMode)(NVNdevice* device, NVNwindowOriginMode mode);
extern ulong (*pfnc_nvnDeviceGetTextureHandle)(const NVNdevice* device, int texture, int sampler);
extern ulong (*pfnc_nvnDeviceGetImageHandle)(const NVNdevice* device, int image);
extern ulong (*pfnc_nvnDeviceGetTimestampInNanoseconds)(const NVNdevice* device,
                                                        const NVNcounterData* counter);

extern void (*pfnc_nvnQueueBuilderSetDevice)(NVNqueueBuilder* builder, NVNdevice* device);
extern void (*pfnc_nvnQueueBuilderSetDefaults)(NVNqueueBuilder* builder);
extern void (*pfnc_nvnQueueBuilderSetControlMemorySize)(NVNqueueBuilder* builder, ulong size);
extern uchar (*pfnc_nvnQueueInitialize)(NVNqueue* queue, const NVNqueueBuilder* builder);
extern void (*pfnc_nvnQueueFinalize)(NVNqueue* queue);
extern void (*pfnc_nvnQueueFinish)(NVNqueue* queue);
extern void (*pfnc_nvnQueueFlush)(NVNqueue* queue);
extern void (*pfnc_nvnQueueSubmitCommands)(NVNqueue* queue, int count,
                                           const NVNcommandHandle* handles);
extern void (*pfnc_nvnQueueFenceSync)(NVNqueue* queue, NVNsync* sync, int condition, int flags);
extern uchar (*pfnc_nvnQueueWaitSync)(NVNqueue* queue, const NVNsync* sync);
extern void (*pfnc_nvnQueuePresentTexture)(NVNqueue* queue, NVNwindow* window, int texture);

extern uchar (*pfnc_nvnSyncInitialize)(NVNsync* sync, NVNdevice* device);
extern void (*pfnc_nvnSyncFinalize)(NVNsync* sync);
extern int (*pfnc_nvnSyncWait)(const NVNsync* sync, ulong timeout);

extern void (*pfnc_nvnMemoryPoolBuilderSetDevice)(NVNmemoryPoolBuilder* builder, NVNdevice* device);
extern void (*pfnc_nvnMemoryPoolBuilderSetDefaults)(NVNmemoryPoolBuilder* builder);
extern void (*pfnc_nvnMemoryPoolBuilderSetStorage)(NVNmemoryPoolBuilder* builder, void* memory,
                                                   ulong size);
extern void (*pfnc_nvnMemoryPoolBuilderSetFlags)(NVNmemoryPoolBuilder* builder, int flags);
extern uchar (*pfnc_nvnMemoryPoolInitialize)(NVNmemoryPool* pool,
                                             const NVNmemoryPoolBuilder* builder);
extern void (*pfnc_nvnMemoryPoolFinalize)(NVNmemoryPool* pool);
extern void* (*pfnc_nvnMemoryPoolMap)(const NVNmemoryPool* pool);
extern ulong (*pfnc_nvnMemoryPoolGetSize)(const NVNmemoryPool* pool);
extern void (*pfnc_nvnMemoryPoolFlushMappedRange)(const NVNmemoryPool* pool, long offset,
                                                  ulong size);
extern void (*pfnc_nvnMemoryPoolInvalidateMappedRange)(const NVNmemoryPool* pool, long offset,
                                                       ulong size);
extern uchar (*pfnc_nvnMemoryPoolMapVirtual)(NVNmemoryPool* pool, int count,
                                             const NVNmappingRequest* requests);

extern void (*pfnc_nvnBufferBuilderSetDevice)(NVNbufferBuilder* builder, NVNdevice* device);
extern void (*pfnc_nvnBufferBuilderSetDefaults)(NVNbufferBuilder* builder);
extern void (*pfnc_nvnBufferBuilderSetStorage)(NVNbufferBuilder* builder, NVNmemoryPool* pool,
                                               long offset, ulong size);
extern uchar (*pfnc_nvnBufferInitialize)(NVNbuffer* buffer, const NVNbufferBuilder* builder);
extern void (*pfnc_nvnBufferFinalize)(NVNbuffer* buffer);
extern void* (*pfnc_nvnBufferMap)(const NVNbuffer* buffer);
extern ulong (*pfnc_nvnBufferGetAddress)(const NVNbuffer* buffer);

extern void (*pfnc_nvnTextureBuilderSetDevice)(NVNtextureBuilder* builder, NVNdevice* device);
extern void (*pfnc_nvnTextureBuilderSetDefaults)(NVNtextureBuilder* builder);
extern void (*pfnc_nvnTextureBuilderSetFlags)(NVNtextureBuilder* builder, int flags);
extern void (*pfnc_nvnTextureBuilderSetTarget)(NVNtextureBuilder* builder, int target);
extern void (*pfnc_nvnTextureBuilderSetWidth)(NVNtextureBuilder* builder, int width);
extern void (*pfnc_nvnTextureBuilderSetHeight)(NVNtextureBuilder* builder, int height);
extern void (*pfnc_nvnTextureBuilderSetSize2D)(NVNtextureBuilder* builder, int width, int height);
extern void (*pfnc_nvnTextureBuilderSetSize3D)(NVNtextureBuilder* builder, int width, int height,
                                               int depth);
extern void (*pfnc_nvnTextureBuilderSetLevels)(NVNtextureBuilder* builder, int levels);
extern void (*pfnc_nvnTextureBuilderSetFormat)(NVNtextureBuilder* builder, int format);
extern void (*pfnc_nvnTextureBuilderSetSamples)(NVNtextureBuilder* builder, int samples);
extern void (*pfnc_nvnTextureBuilderSetStride)(NVNtextureBuilder* builder, long stride);
extern void (*pfnc_nvnTextureBuilderSetStorage)(NVNtextureBuilder* builder, NVNmemoryPool* pool,
                                                long offset);
extern int (*pfnc_nvnTextureBuilderGetFlags)(const NVNtextureBuilder* builder);
extern ulong (*pfnc_nvnTextureBuilderGetStorageSize)(const NVNtextureBuilder* builder);
extern ulong (*pfnc_nvnTextureBuilderGetStorageAlignment)(const NVNtextureBuilder* builder);
extern int (*pfnc_nvnTextureBuilderGetStorageClass)(const NVNtextureBuilder* builder);
extern long (*pfnc_nvnTextureBuilderGetStride)(const NVNtextureBuilder* builder);
extern void (*pfnc_nvnTextureBuilderGetSparseTileLayout)(const NVNtextureBuilder* builder,
                                                         NVNtextureSparseTileLayout* layout);
extern uchar (*pfnc_nvnTextureInitialize)(NVNtexture* texture, const NVNtextureBuilder* builder);
extern void (*pfnc_nvnTextureFinalize)(NVNtexture* texture);
extern int (*pfnc_nvnTextureGetFlags)(const NVNtexture* texture);
extern int (*pfnc_nvnTextureGetStorageClass)(const NVNtexture* texture);
extern ulong (*pfnc_nvnTextureGetZCullStorageSize)(const NVNtexture* texture);
extern void (*pfnc_nvnTextureWriteTexels)(const NVNtexture* texture, const NVNtextureView* view,
                                          const NVNcopyRegion* region, const void* data);
extern void (*pfnc_nvnTextureWriteTexelsStrided)(const NVNtexture* texture,
                                                 const NVNtextureView* view,
                                                 const NVNcopyRegion* region, const void* data,
                                                 long rowStride, long imageStride);
extern void (*pfnc_nvnTextureReadTexels)(const NVNtexture* texture, const NVNtextureView* view,
                                         const NVNcopyRegion* region, void* data);
extern void (*pfnc_nvnTextureFlushTexels)(const NVNtexture* texture, const NVNtextureView* view,
                                          const NVNcopyRegion* region);
extern void (*pfnc_nvnTextureInvalidateTexels)(const NVNtexture* texture,
                                               const NVNtextureView* view,
                                               const NVNcopyRegion* region);

extern void (*pfnc_nvnTextureViewSetDefaults)(NVNtextureView* view);
extern void (*pfnc_nvnTextureViewSetLevels)(NVNtextureView* view, int first, int count);
extern void (*pfnc_nvnTextureViewSetLayers)(NVNtextureView* view, int first, int count);
extern void (*pfnc_nvnTextureViewSetTarget)(NVNtextureView* view, int target);
extern void (*pfnc_nvnTextureViewSetFormat)(NVNtextureView* view, int format);
extern void (*pfnc_nvnTextureViewSetSwizzle)(NVNtextureView* view, int red, int green, int blue,
                                             int alpha);
extern void (*pfnc_nvnTextureViewSetDepthStencilMode)(NVNtextureView* view, int mode);
// These give 1 when it was set.
extern uchar (*pfnc_nvnTextureViewGetLevels)(const NVNtextureView* view, int* first, int* count);
extern uchar (*pfnc_nvnTextureViewGetLayers)(const NVNtextureView* view, int* first, int* count);
extern uchar (*pfnc_nvnTextureViewGetFormat)(const NVNtextureView* view, int* format);
extern uchar (*pfnc_nvnTextureViewGetSwizzle)(const NVNtextureView* view, int* red, int* green,
                                              int* blue, int* alpha);
extern uchar (*pfnc_nvnTextureViewGetDepthStencilMode)(const NVNtextureView* view, int* mode);
extern uchar (*pfnc_nvnTextureViewGetTarget)(const NVNtextureView* view, int* target);

extern uchar (*pfnc_nvnTexturePoolInitialize)(NVNtexturePool* pool, const NVNmemoryPool* memory,
                                              long offset, int count);
extern void (*pfnc_nvnTexturePoolFinalize)(NVNtexturePool* pool);
extern void (*pfnc_nvnTexturePoolRegisterTexture)(const NVNtexturePool* pool, int id,
                                                  const NVNtexture* texture,
                                                  const NVNtextureView* view);
extern void (*pfnc_nvnTexturePoolRegisterImage)(const NVNtexturePool* pool, int id,
                                                const NVNtexture* texture,
                                                const NVNtextureView* view);
extern uchar (*pfnc_nvnSamplerPoolInitialize)(NVNsamplerPool* pool, const NVNmemoryPool* memory,
                                              long offset, int count);
extern void (*pfnc_nvnSamplerPoolFinalize)(NVNsamplerPool* pool);
extern void (*pfnc_nvnSamplerPoolRegisterSampler)(const NVNsamplerPool* pool, int id,
                                                  const NVNsampler* sampler);

extern void (*pfnc_nvnSamplerBuilderSetDevice)(NVNsamplerBuilder* builder, NVNdevice* device);
extern void (*pfnc_nvnSamplerBuilderSetDefaults)(NVNsamplerBuilder* builder);
extern void (*pfnc_nvnSamplerBuilderSetMinMagFilter)(NVNsamplerBuilder* builder, int min, int mag);
extern void (*pfnc_nvnSamplerBuilderSetWrapMode)(NVNsamplerBuilder* builder, int s, int t, int r);
extern void (*pfnc_nvnSamplerBuilderSetLodClamp)(NVNsamplerBuilder* builder, float min, float max);
extern void (*pfnc_nvnSamplerBuilderSetLodBias)(NVNsamplerBuilder* builder, float bias);
extern void (*pfnc_nvnSamplerBuilderSetCompare)(NVNsamplerBuilder* builder, int mode, int function);
extern void (*pfnc_nvnSamplerBuilderSetBorderColor)(NVNsamplerBuilder* builder, const float* color);
extern void (*pfnc_nvnSamplerBuilderSetMaxAnisotropy)(NVNsamplerBuilder* builder, float anisotropy);
extern uchar (*pfnc_nvnSamplerInitialize)(NVNsampler* sampler, const NVNsamplerBuilder* builder);
extern void (*pfnc_nvnSamplerFinalize)(NVNsampler* sampler);

extern uchar (*pfnc_nvnProgramInitialize)(NVNprogram* program, NVNdevice* device);
extern void (*pfnc_nvnProgramFinalize)(NVNprogram* program);
extern uchar (*pfnc_nvnProgramSetShaders)(NVNprogram* program, int count,
                                          const NVNshaderData* stages);
extern void (*pfnc_nvnProgramSetSampleShading)(NVNprogram* program, int shading);

extern void (*pfnc_nvnWindowBuilderSetDevice)(NVNwindowBuilder* builder, NVNdevice* device);
extern void (*pfnc_nvnWindowBuilderSetDefaults)(NVNwindowBuilder* builder);
extern void (*pfnc_nvnWindowBuilderSetNativeWindow)(NVNwindowBuilder* builder, void* window);
extern void (*pfnc_nvnWindowBuilderSetTextures)(NVNwindowBuilder* builder, int count,
                                                NVNtexture* const* textures);
extern uchar (*pfnc_nvnWindowInitialize)(NVNwindow* window, const NVNwindowBuilder* builder);
extern void (*pfnc_nvnWindowFinalize)(NVNwindow* window);
extern int (*pfnc_nvnWindowAcquireTexture)(NVNwindow* window, NVNsync* sync, int* texture);
extern void (*pfnc_nvnWindowSetCrop)(NVNwindow* window, int x, int y, int width, int height);
extern int (*pfnc_nvnWindowGetPresentInterval)(const NVNwindow* window);
extern void (*pfnc_nvnWindowSetPresentInterval)(NVNwindow* window, int interval);

extern void (*pfnc_nvnBlendStateSetDefaults)(NVNblendState* state);
extern void (*pfnc_nvnBlendStateSetBlendTarget)(NVNblendState* state, int target);
extern void (*pfnc_nvnBlendStateSetBlendFunc)(NVNblendState* state, int source, int destination,
                                              int sourceAlpha, int destinationAlpha);
extern void (*pfnc_nvnBlendStateSetBlendEquation)(NVNblendState* state, int color, int alpha);
extern void (*pfnc_nvnColorStateSetDefaults)(NVNcolorState* state);
extern void (*pfnc_nvnColorStateSetBlendEnable)(NVNcolorState* state, int target, uchar enable);
extern void (*pfnc_nvnColorStateSetLogicOp)(NVNcolorState* state, int op);
extern void (*pfnc_nvnChannelMaskStateSetDefaults)(NVNchannelMaskState* state);
extern void (*pfnc_nvnChannelMaskStateSetChannelMask)(NVNchannelMaskState* state, int target,
                                                      uchar red, uchar green, uchar blue,
                                                      uchar alpha);
extern void (*pfnc_nvnDepthStencilStateSetDefaults)(NVNdepthStencilState* state);
extern void (*pfnc_nvnDepthStencilStateSetDepthTestEnable)(NVNdepthStencilState* state,
                                                           uchar enable);
extern void (*pfnc_nvnDepthStencilStateSetDepthWriteEnable)(NVNdepthStencilState* state,
                                                            uchar enable);
extern void (*pfnc_nvnDepthStencilStateSetDepthFunc)(NVNdepthStencilState* state, int function);
extern void (*pfnc_nvnDepthStencilStateSetStencilTestEnable)(NVNdepthStencilState* state,
                                                             uchar enable);
extern void (*pfnc_nvnDepthStencilStateSetStencilFunc)(NVNdepthStencilState* state, int faces,
                                                       int function);
extern void (*pfnc_nvnDepthStencilStateSetStencilOp)(NVNdepthStencilState* state, int faces,
                                                     int fail, int depthFail, int depthPass);
extern void (*pfnc_nvnPolygonStateSetDefaults)(NVNpolygonState* state);
extern void (*pfnc_nvnPolygonStateSetCullFace)(NVNpolygonState* state, int face);
extern void (*pfnc_nvnPolygonStateSetFrontFace)(NVNpolygonState* state, int face);
extern void (*pfnc_nvnPolygonStateSetPolygonMode)(NVNpolygonState* state, int mode);
extern void (*pfnc_nvnPolygonStateSetPolygonOffsetEnables)(NVNpolygonState* state, int enables);
extern void (*pfnc_nvnMultisampleStateSetDefaults)(NVNmultisampleState* state);
extern void (*pfnc_nvnMultisampleStateSetMultisampleEnable)(NVNmultisampleState* state,
                                                            uchar enable);
extern void (*pfnc_nvnMultisampleStateSetSamples)(NVNmultisampleState* state, int samples);
extern void (*pfnc_nvnMultisampleStateSetAlphaToCoverageEnable)(NVNmultisampleState* state,
                                                                uchar enable);
extern void (*pfnc_nvnMultisampleStateSetSampleLocationsEnable)(NVNmultisampleState* state,
                                                                uchar enable);
extern void (*pfnc_nvnMultisampleStateSetSampleLocationsGridEnable)(NVNmultisampleState* state,
                                                                    uchar enable);
extern void (*pfnc_nvnMultisampleStateSetSampleLocations)(NVNmultisampleState* state, int first,
                                                          int count, const float* locations);
extern void (*pfnc_nvnVertexAttribStateSetDefaults)(NVNvertexAttribState* state);
extern void (*pfnc_nvnVertexAttribStateSetFormat)(NVNvertexAttribState* state, int format,
                                                  long offset);
extern void (*pfnc_nvnVertexAttribStateSetStreamIndex)(NVNvertexAttribState* state, int stream);
extern void (*pfnc_nvnVertexStreamStateSetDefaults)(NVNvertexStreamState* state);
extern void (*pfnc_nvnVertexStreamStateSetStride)(NVNvertexStreamState* state, long stride);
extern void (*pfnc_nvnVertexStreamStateSetDivisor)(NVNvertexStreamState* state, int divisor);

extern uchar (*pfnc_nvnCommandBufferInitialize)(NVNcommandBuffer* commands, NVNdevice* device);
extern void (*pfnc_nvnCommandBufferFinalize)(NVNcommandBuffer* commands);
extern void (*pfnc_nvnCommandBufferSetMemoryCallback)(NVNcommandBuffer* commands,
                                                      NVNcommandBufferMemoryCallback callback);
extern void (*pfnc_nvnCommandBufferSetMemoryCallbackData)(NVNcommandBuffer* commands, void* data);
extern void (*pfnc_nvnCommandBufferAddCommandMemory)(NVNcommandBuffer* commands,
                                                     const NVNmemoryPool* pool, long offset,
                                                     ulong size);
extern void (*pfnc_nvnCommandBufferAddControlMemory)(NVNcommandBuffer* commands, void* memory,
                                                     ulong size);
extern void (*pfnc_nvnCommandBufferBeginRecording)(NVNcommandBuffer* commands);
extern NVNcommandHandle (*pfnc_nvnCommandBufferEndRecording)(NVNcommandBuffer* commands);
extern void (*pfnc_nvnCommandBufferCallCommands)(NVNcommandBuffer* commands, int count,
                                                 const NVNcommandHandle* handles);
extern void (*pfnc_nvnCommandBufferBarrier)(NVNcommandBuffer* commands, int barrier);
extern void (*pfnc_nvnCommandBufferSetTiledCacheAction)(NVNcommandBuffer* commands, int action);

extern void (*pfnc_nvnCommandBufferBindBlendState)(NVNcommandBuffer* commands,
                                                   const NVNblendState* state);
extern void (*pfnc_nvnCommandBufferBindChannelMaskState)(NVNcommandBuffer* commands,
                                                         const NVNchannelMaskState* state);
extern void (*pfnc_nvnCommandBufferBindColorState)(NVNcommandBuffer* commands,
                                                   const NVNcolorState* state);
extern void (*pfnc_nvnCommandBufferBindMultisampleState)(NVNcommandBuffer* commands,
                                                         const NVNmultisampleState* state);
extern void (*pfnc_nvnCommandBufferBindPolygonState)(NVNcommandBuffer* commands,
                                                     const NVNpolygonState* state);
extern void (*pfnc_nvnCommandBufferBindDepthStencilState)(NVNcommandBuffer* commands,
                                                          const NVNdepthStencilState* state);
extern void (*pfnc_nvnCommandBufferBindVertexAttribState)(NVNcommandBuffer* commands, int count,
                                                          const NVNvertexAttribState* states);
extern void (*pfnc_nvnCommandBufferBindVertexStreamState)(NVNcommandBuffer* commands, int count,
                                                          const NVNvertexStreamState* states);
extern void (*pfnc_nvnCommandBufferBindVertexBuffers)(NVNcommandBuffer* commands, int first,
                                                      int count, const NVNbufferRange* buffers);
extern void (*pfnc_nvnCommandBufferBindProgram)(NVNcommandBuffer* commands,
                                                const NVNprogram* program, int stages);
extern void (*pfnc_nvnCommandBufferBindUniformBuffer)(NVNcommandBuffer* commands, int stage,
                                                      int index, ulong address, ulong size);
extern void (*pfnc_nvnCommandBufferBindStorageBuffer)(NVNcommandBuffer* commands, int stage,
                                                      int index, ulong address, ulong size);
extern void (*pfnc_nvnCommandBufferBindTextures)(NVNcommandBuffer* commands, int stage, int first,
                                                 int count, const ulong* handles);
extern void (*pfnc_nvnCommandBufferBindImages)(NVNcommandBuffer* commands, int stage, int first,
                                               int count, const ulong* handles);
extern void (*pfnc_nvnCommandBufferBindTransformFeedbackBuffer)(NVNcommandBuffer* commands,
                                                                int index, ulong address,
                                                                ulong size);
extern void (*pfnc_nvnCommandBufferBeginTransformFeedback)(NVNcommandBuffer* commands,
                                                           ulong address);
extern void (*pfnc_nvnCommandBufferEndTransformFeedback)(NVNcommandBuffer* commands, ulong address);

extern void (*pfnc_nvnCommandBufferSetTexturePool)(NVNcommandBuffer* commands,
                                                   const NVNtexturePool* pool);
extern void (*pfnc_nvnCommandBufferSetSamplerPool)(NVNcommandBuffer* commands,
                                                   const NVNsamplerPool* pool);
extern void (*pfnc_nvnCommandBufferSetShaderScratchMemory)(NVNcommandBuffer* commands,
                                                           const NVNmemoryPool* pool, long offset,
                                                           ulong size);
extern void (*pfnc_nvnCommandBufferSetRenderTargets)(NVNcommandBuffer* commands, int count,
                                                     const NVNtexture* const* colors,
                                                     const NVNtextureView* const* colorViews,
                                                     const NVNtexture* depth,
                                                     const NVNtextureView* depthView);
extern void (*pfnc_nvnCommandBufferSetViewports)(NVNcommandBuffer* commands, int first, int count,
                                                 const float* viewports);
extern void (*pfnc_nvnCommandBufferSetScissors)(NVNcommandBuffer* commands, int first, int count,
                                                const int* scissors);
extern void (*pfnc_nvnCommandBufferSetDepthRanges)(NVNcommandBuffer* commands, int first, int count,
                                                   const float* ranges);
extern void (*pfnc_nvnCommandBufferSetDepthClamp)(NVNcommandBuffer* commands, uchar enable);
extern void (*pfnc_nvnCommandBufferSetBlendColor)(NVNcommandBuffer* commands, const float* color);
extern void (*pfnc_nvnCommandBufferSetLineWidth)(NVNcommandBuffer* commands, float width);
extern void (*pfnc_nvnCommandBufferSetPolygonOffsetClamp)(NVNcommandBuffer* commands, float factor,
                                                          float units, float clamp);
extern void (*pfnc_nvnCommandBufferSetConservativeRasterEnable)(NVNcommandBuffer* commands,
                                                                uchar enable);
extern void (*pfnc_nvnCommandBufferSetRasterizerDiscard)(NVNcommandBuffer* commands, uchar discard);
extern void (*pfnc_nvnCommandBufferSetStencilValueMask)(NVNcommandBuffer* commands, int faces,
                                                        int mask);
extern void (*pfnc_nvnCommandBufferSetStencilMask)(NVNcommandBuffer* commands, int faces, int mask);
extern void (*pfnc_nvnCommandBufferSetStencilRef)(NVNcommandBuffer* commands, int faces, int value);

extern void (*pfnc_nvnCommandBufferDrawArrays)(NVNcommandBuffer* commands, int primitive, int first,
                                               int count);
extern void (*pfnc_nvnCommandBufferDrawArraysIndirect)(NVNcommandBuffer* commands, int primitive,
                                                       ulong address);
extern void (*pfnc_nvnCommandBufferDrawArraysInstanced)(NVNcommandBuffer* commands, int primitive,
                                                        int first, int count, int firstInstance,
                                                        int instanceCount);
extern void (*pfnc_nvnCommandBufferDrawElements)(NVNcommandBuffer* commands, int primitive,
                                                 int indexType, int count, ulong indices);
extern void (*pfnc_nvnCommandBufferDrawElementsBaseVertex)(NVNcommandBuffer* commands,
                                                           int primitive, int indexType, int count,
                                                           ulong indices, int firstVertex);
extern void (*pfnc_nvnCommandBufferDrawElementsIndirect)(NVNcommandBuffer* commands, int primitive,
                                                         int indexType, ulong indices,
                                                         ulong address);
extern void (*pfnc_nvnCommandBufferDrawElementsInstanced)(NVNcommandBuffer* commands, int primitive,
                                                          int indexType, int count, ulong indices,
                                                          int firstVertex, int firstInstance,
                                                          int instanceCount);
extern void (*pfnc_nvnCommandBufferDispatchCompute)(NVNcommandBuffer* commands, int x, int y,
                                                    int z);
extern void (*pfnc_nvnCommandBufferDispatchComputeIndirect)(NVNcommandBuffer* commands,
                                                            ulong address);
extern void (*pfnc_nvnCommandBufferClearColor)(NVNcommandBuffer* commands, int target,
                                               const float* color, int mask);
extern void (*pfnc_nvnCommandBufferClearDepthStencil)(NVNcommandBuffer* commands, float depth,
                                                      uchar clearDepth, int stencil,
                                                      int stencilMask);
extern void (*pfnc_nvnCommandBufferDownsample)(NVNcommandBuffer* commands, const NVNtexture* from,
                                               const NVNtexture* to);

extern void (*pfnc_nvnCommandBufferCopyBufferToBuffer)(NVNcommandBuffer* commands, ulong from,
                                                       ulong to, ulong size, int flags);
extern void (*pfnc_nvnCommandBufferCopyBufferToTexture)(NVNcommandBuffer* commands, ulong from,
                                                        const NVNtexture* to,
                                                        const NVNtextureView* view,
                                                        const NVNcopyRegion* region, int flags);
extern void (*pfnc_nvnCommandBufferCopyTextureToBuffer)(NVNcommandBuffer* commands,
                                                        const NVNtexture* from,
                                                        const NVNtextureView* view,
                                                        const NVNcopyRegion* region, ulong to,
                                                        int flags);
extern void (*pfnc_nvnCommandBufferCopyTextureToTexture)(
    NVNcommandBuffer* commands, const NVNtexture* from, const NVNtextureView* fromView,
    const NVNcopyRegion* fromRegion, const NVNtexture* to, const NVNtextureView* toView,
    const NVNcopyRegion* toRegion, int flags);

extern void (*pfnc_nvnCommandBufferReportCounter)(NVNcommandBuffer* commands, int counter,
                                                  ulong address);
extern void (*pfnc_nvnCommandBufferResetCounter)(NVNcommandBuffer* commands, int counter);
extern void (*pfnc_nvnCommandBufferSaveZCullData)(NVNcommandBuffer* commands, ulong address,
                                                  ulong size);
extern void (*pfnc_nvnCommandBufferRestoreZCullData)(NVNcommandBuffer* commands, ulong address,
                                                     ulong size);

} // extern "C"
