#pragma once

#include "Kyoto/Graphics/CDynamicResolutionControl.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CRenderPass_Deferred.hpp"
#include "Kyoto/Graphics/CRenderPass_FXAA.hpp"
#include "Kyoto/Graphics/CRenderPass_LightGather.hpp"
#include "Kyoto/Graphics/CRenderPass_LightShafts.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/NHardwareOcclusion.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CRenderPass_PostFX.hpp"
#include "MetroidPrime/CStagingBufferPool.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CCameraSceneNode;
class CGameRenderCommandState;
class CGraphicsTransformCache;
class CGuiRenderCommandState;
class CMaterialInstanceData;
class CSceneRenderContext;
class CSceneRenderQuery;
class CTonemapContextSceneNode;
class ISceneHandle;
struct SBloomData;
struct SLightingCaptureParams;
struct SReflectionProbeCaptureParams;
struct CScreenShotCaptureParams;

namespace NVariableRateShading {
struct SData;
}

// Which part of the depth buffer each group of the scene is drawn into. The names of the fields are guesses.
struct SGameRenderDepthRanges {
  struct SRange {
    float mMin;
    float mMax;
    float mSize;
  };

  SRange mWorld;
  SRange mGui;
};
CHECK_SIZEOF(SGameRenderDepthRanges, 0x18);

// Draws a scene of the game: its world, a group of its own or the interface. The names of the fields are guesses.
class CGameRenderJob : public IRenderJob {
public:
  enum ERenderGroupPass { kRGP_Game, kRGP_SpecialGroup, kRGP_HUD }; // the names are guesses
  enum EFlag { kF_NoDepthPrepass, kF_Count };                       // these too
  enum EPostFxFlag { kPFF_NoColorGrade, kPFF_NoColorBlindLut, kPFF_Count = 32 }; // and these
  typedef rstl::enum_bit_field< EClearTarget, uchar, EClearTarget(3) > TClearFlags;
  typedef rstl::enum_bit_field< EFlag, uchar, kF_Count > TFlags;
  typedef rstl::enum_bit_field< EPostFxFlag, int, kPFF_Count > TPostFxFlags;
  typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;

  // Draws the depth buffer in another way.
  class IRenderZPassCustom {
  public:
    virtual ~IRenderZPassCustom() {}
    virtual void RenderZPass(const CScene& scene, CGraphicsDeviceContext& context,
                             CSceneRenderContext& renderContext) = 0;
  };

  explicit CGameRenderJob(const SGameRenderDepthRanges* depthRanges = nullptr);
  ~CGameRenderJob() override;
  void Execute(CRenderManager& manager, CScene* scene) override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;

  static CRenderJobMsg MakeChangeRenderGroupPassMsg(ERenderGroupPass pass);
  static CRenderJobMsg MakeChangeClearColorMsg(const CColor4f& color);
  static CRenderJobMsg MakeChangeDefaultClearFlagsMsg(TClearFlags flags);
  static CRenderJobMsg MakeChangeFlagsMsg(TFlags flags, bool on);
  static CRenderJobMsg MakeChangeScissorStateMsg(const SScissorTestState& scissor);
  static CRenderJobMsg MakeRenderFxaaMsg();
  // Nothing is captured in the finished game: these are messages that no job knows.
  static CRenderJobMsg MakeCaptureColorContentMsg(const CScreenShotCaptureParams& params);
  static CRenderJobMsg MakeCaptureDepthContentMsg(const CScreenShotCaptureParams& params);
  static CRenderJobMsg MakeCaptureReflectionProbeMsg(SReflectionProbeCaptureParams&& params);
  static CRenderJobMsg MakeCaptureLightingMsg(SLightingCaptureParams&& params);
  static CRenderJobMsg MakeSetFxaaParamsMsg(NFXAA::EQuality quality);
  static CRenderJobMsg MakeCopyFrameBufferMsg();
  static CRenderJobMsg MakeDrawFrameBufferCopyMsg(const CColor4f& color);
  static CRenderJobMsg MakeCurrentGroupIdMsg(uchar zone, uchar room);

  static float GetLastFrameTimeMS();

  static const TClearFlags skDefaultClearFlags;

protected:
  virtual void RenderPrimaryPass(CScene& scene, CGraphicsDeviceContext& context, const TFrameBuffer& hdr,
                                 const TFrameBuffer& content, TClearFlags clearFlags);
  virtual void RenderHUD(CScene& scene, CGraphicsDeviceContext& context, const TFrameBuffer& content,
                         TClearFlags clearFlags);

  void RenderGamePass(CScene& scene, CGraphicsDeviceContext& context, TClearFlags clearFlags, CRenderManager& manager);
  void RenderSpecialGroupPass(CScene& scene, CGraphicsDeviceContext& context, TClearFlags clearFlags, ushort list);
  void RenderHUDPass(CScene& scene, CGraphicsDeviceContext& context, TClearFlags clearFlags);
  void RenderFXAA(CGraphicsDeviceContext& context, NFXAA::EQuality quality);
  void CopyFrameBuffer();
  void DrawFrameBufferCopy(const CColor4f& color);
  TFrameBuffer ResolveContentFrameBuffer(const rstl::ncrc_ptr< CGraphicsTextureToken >& depth, ETextureFormat format);
  bool UseBloom(const CScene& scene) const;
  const SBloomData* GetBloomData(const CScene& scene) const;
  ETextureFormat GetHDRTextureFormat() const;
  void BindCameraTransforms(CGraphicsTransformCache& cache, const CCameraSceneNode& camera) const;
  void BindDefaultGraphicsState(CGraphicsDeviceContext& context) const;
  CSceneTonemapParams SetupTonemapParams(CGraphicsDeviceContext& context, const CScene& scene) const;
  CSceneTonemapParams SetupTonemapParams(CGraphicsDeviceContext& context, const CTonemapContextSceneNode* node) const;
  bool EnableDelayedSorting(const CScene& scene) const;
  TClearFlags GetMainRenderClearFlags(const CScene& scene) const;
  float GetMinGuiDepthRange() const;
  float GetMaxGuiDepthRange() const;
  float GetMinWorldDepthRange() const;
  float GetMaxWorldDepthRange() const;
  bool InitDepthBuffer(CScene& scene, CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                       TClearFlags clearFlags, CSceneRenderContext& renderContext, CSceneRenderQuery& query,
                       const CCameraSceneNode& camera, IRenderZPassCustom* custom);
  void RenderZPass(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);
  void RenderOcclusionQueries(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                              const CCameraSceneNode& camera);
  void RenderUnsorted(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);
  void RenderPostUnsorted(CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                          const CCameraSceneNode& camera, const CAABox2i& viewport);
  void CopyOpaqueDepthBuffer(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                             const TFrameBuffer& target, NVariableRateShading::SData* shading,
                             NRenderUtil::CScopedFrameBufferCopyOverride* override);
  void RenderOpaqueDepthFx(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);
  void RenderPostDepthFx(CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                         const CCameraSceneNode& camera, const CAABox2i& viewport);
  void CopyOpaqueColorBuffer(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                             const TFrameBuffer& target, NVariableRateShading::SData* shading,
                             rstl::single_ptr< NRenderUtil::IOpaqueColorCopy >& copy,
                             NRenderUtil::CScopedFrameBufferCopyOverride* override,
                             NRenderUtil::TOpaqueColorBufferCopyFlags flags);
  // Draws the clouds of fog in a smaller picture, which everything transparent reads then.
  void PrepareTransparentDepthFx(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);
  void BindDepthFxToContext(CSceneRenderContext& renderContext);
  void RenderSorted(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                    CGraphicsFrameBufferToken& target);
  void RenderScreenSpaceLightShafts(CGraphicsDeviceContext& context, const CScene& scene,
                                    const CCameraSceneNode& camera, const TFrameBuffer& target);
  void RenderUberPost(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                      const TFrameBuffer& source, const TFrameBuffer& target, TPostFxFlags flags);
  void SetupUberPost(SPostFXData& data, const CScene& scene, const CSceneRenderContext& renderContext,
                     TPostFxFlags flags);
  void RenderDelayedSorted(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);
  void FeedLastFrameAverageRadianceBackToGame(CGraphicsDeviceContext& context, CScene& scene);

  // The fog that the picture at hand was drawn with.
  struct SFogParamCache {
    SFogParamCache();

    short mWidth;
    short mHeight;
    rstl::reserved_vector< CRenderSceneNode::TNodeId, 16 > mNodes; // which clouds of fog, by their numbers
  };
  CHECK_SIZEOF(SFogParamCache, 0x48);

  bool FogSourcesEqual(const SFogParamCache& cache, const CSceneRenderContext& renderContext) const;
  bool FogParametersNeedRedraw(const CSceneRenderContext& renderContext, const TFrameBuffer& target) const;
  void CacheFogParams(const CSceneRenderContext& renderContext, const TFrameBuffer& target);

  static float sLastGameRenderTimeMS;

  CScalableRenderTargetTexture mContentColor;
  TFrameBuffer mContentFrameBuffer;
  TFrameBuffer mDepthOnlyFrameBuffer;
  ERenderGroupPass mPass;
  rstl::single_ptr< CRenderPass_PostFX > mPostFX;
  rstl::single_ptr< CRenderPass_FXAA > mFXAA; // made when first needed
  NFXAA::EQuality mFxaaQuality;
  CScalableRenderTargetTexture mDepthCopy;
  rstl::single_ptr< NRenderUtil::IOpaqueColorCopy > mColorCopy;
  rstl::single_ptr< NRenderUtil::IOpaqueColorCopy > x540_;
  CStagingBufferPool mRadianceBuffers;
  rstl::single_ptr< CRenderPass_LightGather > mLightGather;
  rstl::single_ptr< CRenderPass_Deferred > mDeferred;
  rstl::single_ptr< CRenderPass_LightShafts > mLightShafts;
  rstl::ncrc_ptr< CMaterialInstanceData > mDepthFxMaterial;
  SFogParamCache mFogCache;
  CScalableRenderTargetTexture x668_;
  CScalableRenderTargetTexture x8e0_;
  TFrameBuffer xb58_;
  NHardwareOcclusion::CQueryStore mOcclusionQueries;
  CDynamicResolutionControl mDynamicResolution;
  SGameRenderDepthRanges mDepthRanges;
  CColor4f mClearColor;
  TClearFlags mClearFlags;
  SScissorTestState mScissor;
  TFlags mFlags;
  rstl::optional_object< uchar, true > mZone;
  rstl::optional_object< uchar, true > mRoom;
  rstl::ncrc_ptr< CGraphicsTextureToken > mFrameCopy;
  rstl::ncrc_ptr< CMaterialInstanceData > mFrameCopyMaterial;
  EMaterialTechnique mTechnique;

  friend struct SGameRenderJobLayout;
};
CHECK_SIZEOF(CGameRenderJob, 0xc88);

struct SGameRenderJobLayout {
  CHECK_OFFSETOF(CGameRenderJob, mContentFrameBuffer, 0x280);
  CHECK_OFFSETOF(CGameRenderJob, mPass, 0x2a0);
  CHECK_OFFSETOF(CGameRenderJob, mDepthCopy, 0x2c0);
  CHECK_OFFSETOF(CGameRenderJob, mRadianceBuffers, 0x548);
  CHECK_OFFSETOF(CGameRenderJob, mLightGather, 0x5f8);
  CHECK_OFFSETOF(CGameRenderJob, mFogCache, 0x620);
  CHECK_OFFSETOF(CGameRenderJob, xb58_, 0xb58);
  CHECK_OFFSETOF(CGameRenderJob, mDynamicResolution, 0xbb0);
  CHECK_OFFSETOF(CGameRenderJob, mClearColor, 0xbfc);
  CHECK_OFFSETOF(CGameRenderJob, mFlags, 0xc54);
  CHECK_OFFSETOF(CGameRenderJob, mFrameCopy, 0xc60);
};
