#pragma once

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsBufferToken;
class CGraphicsConstantBufferToken;
class CGraphicsDescriptorTable_NVN;
class CGraphicsDevice;
class CGraphicsDeviceContext;
class CGraphicsDevice_NVN;
class CGraphicsFrameBufferToken;
class CGraphicsIndexBufferToken;
class CGraphicsStorageBufferToken;
class CGraphicsTextureBufferToken;
class CGraphicsTextureSampler;
class CGraphicsVertexBufferToken;
class CShader;
class CShaderCore;
class IGraphicsContext;
namespace NVNManaged {
class CQueue;
}
struct SBuildBufferParams;
struct SBuildFrameBufferParams;
struct SBuildIndexBufferParams;
struct SBuildStorageBufferParams;
struct SBuildTextureBufferParams;
struct SBuildTextureParams;
struct SBuildTextureSamplerParams;
struct SBuildVertexBufferParams;
struct SVertexDataComponent;
enum ETextureSelection : signed char;
enum TVertexInputMappingID : uint;

// The names of the values of these are guesses.
enum EGraphicsAPI : int { kGA_OGL, kGA_DX, kGA_GX2, kGA_NVN };
enum EGraphicsCapability : uint { kGC_0, kGC_1, kGC_2 };

static const NHardwareContext::EMode kGHM_Handheld = NHardwareContext::kM_Handheld;

// Makes what the graphics card uses, and runs the frames.
class CGraphicsServerDevice {
public:
  static bool Initialize(IGraphicsContext& context);
  static bool Shutdown();

  static bool InitializeFrame();
  static void FinalizeFrame();
  static void BeginTargetFrame();
  static void EndTargetFrame();
  static void PresentTargetFrame();
  static bool HandleReleaseToBackground();
  static void HandlePostProcessLoadQueueEvents();
  // When nothing is drawn, as while loading.
  static void TickMainThreadMaintenance();

  static EGraphicsAPI GetGraphicsAPI();
  static int GetGPUEndian();
  static bool CheckCapability(EGraphicsCapability capability);
  static int GetViewportBoundsRangeMin();
  static int GetViewportBoundsRangeMax();
  static uint GetRenderTargetsLostId();

  static CGraphicsDevice& DefaultDevice();
  static CGraphicsDeviceContext& DefaultContext();
  // For another thread. Null when it can't.
  static rstl::ncrc_ptr< CGraphicsDeviceContext > BuildDeferredContext();

  // The console's: in the hands or in the dock.
  static void SetHardwareMode(NHardwareContext::EMode mode,
                              const NHardwareContext::SClockRates& clockRates);
  static NHardwareContext::EMode GetHardwareMode();
  static const NHardwareContext::SClockRates& GetHardwareClockRates();

  static void SetEnableVerticalSync(bool enable);
  static float GetRenderFrameIntervalTime();

  static uint GetContextCount();
  static bool CreateContext(IGraphicsContext& context);
  static bool UseContext(IGraphicsContext& context);
  static void DeleteContext(IGraphicsContext& context);
  static bool ResizeContext(IGraphicsContext& context, const CAABox2i& bounds);
  static void SetContextStatus(IGraphicsContext& context, uint status);
  static CAABox2i GetCurrentContextBounds();
  static rstl::ncrc_ptr< CGraphicsFrameBufferToken > GetCurrentContextFrameBuffer();

  static rstl::rc_ptr< CGraphicsTextureSampler >
  BuildTextureSampler(const SBuildTextureSamplerParams& params);
  // The texture's own sampler with some of it changed.
  static rstl::rc_ptr< CGraphicsTextureSampler >
  BuildTextureSamplerOverride(const SBuildTextureSamplerParams& overrides,
                              const CGraphicsTextureToken& texture);

  // False when it can't.
  static bool BuildTextureResource(CGraphicsTextureToken& texture, const SBuildTextureParams& params);
  static bool BuildTextureBufferResource(CGraphicsTextureBufferToken& buffer,
                                         const SBuildTextureBufferParams& params);
  static bool BuildBufferResource(CGraphicsBufferToken& buffer, SBuildBufferParams& params);
  static bool BuildVertexBufferResource(CGraphicsVertexBufferToken& buffer,
                                        SBuildVertexBufferParams& params);
  static bool BuildIndexBufferResource(CGraphicsIndexBufferToken& buffer,
                                       const SBuildIndexBufferParams& params);
  static bool BuildFrameBufferResource(CGraphicsFrameBufferToken& buffer,
                                       const SBuildFrameBufferParams& params);
  static bool BuildShaderStorageBufferResource(CGraphicsStorageBufferToken& buffer,
                                               const SBuildStorageBufferParams& params);
  static bool CreateConstantBuffer(rstl::ncrc_ptr< CGraphicsConstantBufferToken >& buffer,
                                   uint size);

  static rstl::single_ptr< CShaderCore > CreateShaderCore();
  static void DestroyShaderCore(CShader& shader, CShaderCore& core);

  // Part of a texture, as a texture.
  static rstl::ncrc_ptr< CGraphicsTextureToken >
  BuildTextureView(const CGraphicsTextureToken& texture, ETextureType type,
                   const STextureViewDepthRange& depth, const STextureViewMipLevelRange& mipLevels);
  static rstl::ncrc_ptr< CGraphicsTextureToken >
  BuildTextureViewFromMipLevel(const CGraphicsTextureToken& texture, uchar mipLevel);
  static rstl::ncrc_ptr< CGraphicsTextureToken >
  BuildTextureViewFromArraySlice(const CGraphicsTextureToken& texture, uint slice);
  // Null when either isn't of a cube.
  static rstl::ncrc_ptr< CGraphicsTextureToken >
  BuildTextureViewFromCubeFace(const CGraphicsTextureToken& texture, ETextureSelection face);
  static rstl::ncrc_ptr< CGraphicsTextureToken >
  BuildTextureViewFromCubeFace(const CGraphicsTextureToken& texture, ETextureSelection face,
                               uchar mipLevel);

  static TVertexInputMappingID GetVertexInputMappingID(const SVertexDataComponent* components,
                                                       uint count);
  static ulong GetBindlessTextureHandle(const CGraphicsTextureToken& texture,
                                        const CGraphicsTextureSampler& sampler);

  // Only this console's.
  static CGraphicsDevice_NVN* NVN_Device();
  static NVNManaged::CQueue* NVN_NVNQueue();
  static CGraphicsDescriptorTable_NVN* NVN_DescriptorTable();
  // Sends what the default context recorded, and has it record on.
  static void NVN_FlushQueueCommandBuffer();
  static void NVN_FlushQueueCommandBufferAndStall();
  static void NVN_FlushUnusedGpuAllocations();
  static void NVN_EnsureScratchMemRequirementsMet(uint size);
};
