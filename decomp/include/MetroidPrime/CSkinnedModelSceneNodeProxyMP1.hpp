#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"
#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CColor4f;
class CGameRenderCommandState;
class CSkinnedModelSceneNodeDataMP1;
class CMatrix4f;
class CModelFlagsMPT;
class ISkinnedModelSurfaceDataMPT;
struct SGunRenderParams;
struct SModelThermalParams;

namespace NCustomRender {
enum EAshType : uchar;
} // namespace NCustomRender

namespace NRenderSilhouette {
enum ESilhouetteType : uchar;
} // namespace NRenderSilhouette

namespace NModelSurfaceDataMPT {
enum EGenerationState : int;
} // namespace NModelSurfaceDataMPT

// An animated model of Prime 1's in a scene.
class CSkinnedModelSceneNodeProxyMP1 : public CSkinnedModelSceneNodeProxy {
public:
  static CSkinnedModelSceneNodeProxyMP1* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                               const CModelSceneNodeCreateData& data, const CTransform4f& xf,
                                               bool active, ESkinningType skinning,
                                               NSkinnedModelSceneNode::ERenderBoundsSpace boundsSpace);
  CSkinnedModelSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                 const CModelSceneNodeCreateData& createData,
                                 const rstl::ncrc_ptr< CSkinnedModelSceneNodeDataMP1 >& data, const CTransform4f& xf,
                                 TToken< CRenderSkinnedModel >&& model, bool active, ESkinningType skinning,
                                 bool hasTransparentParts, const CObjectId& modelId,
                                 NSkinnedModelSceneNode::ERenderBoundsSpace boundsSpace);
  ~CSkinnedModelSceneNodeProxyMP1() override;
  void PushTransferData() override;

  void QueueRenderDefault_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags);
  void QueueRenderThermal(CGameRenderCommandState& state, const SModelThermalParams& params,
                          const CModelFlagsMPT& flags);
  void QueueRenderDefault_Sorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags);
  void QueueRenderDefault_UnsortedWithProj(CGameRenderCommandState& state, const CMatrix4f& projection,
                                           const CVector3f& a, const CVector3f& b, const CModelFlagsMPT& flags);
  void QueueRenderDefault_SortedWithProj(CGameRenderCommandState& state, const CMatrix4f& projection,
                                         const CVector3f& a, const CVector3f& b, const CModelFlagsMPT& flags);
  void QueueCamera(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& a,
                   const CVector3f& b);
  void QueueRenderXRay(CGameRenderCommandState& state, const CColor4f& color);
  void QueueRenderAshy(CGameRenderCommandState& state, const CColor4f& color, float a, const CVector3f& b, bool c,
                       NCustomRender::EAshType type);
  void QueueRenderIcy(CGameRenderCommandState& state, const CVector3f& a, float b, float c);
  void QueueRenderSolid(CGameRenderCommandState& state, const CModelFlagsMPT& flags, bool a);
  void QueueRenderPauseScreenModel(CGameRenderCommandState& state, const CModelFlagsMPT& a, const CModelFlagsMPT& b);
  void QueueRenderSilhouette(CGameRenderCommandState& state, NRenderSilhouette::ESilhouetteType type,
                             const CModelFlagsMPT& flags);
  void QueueRenderSilhouette(CGameRenderCommandState& state, NRenderSilhouette::ESilhouetteType type,
                             const CModelFlagsMPT& flags, float a);
  void QueueRenderGun(CGameRenderCommandState& state, const SGunRenderParams& params, const CModelFlagsMPT& flags);
  void QueueRenderGunThermal(CGameRenderCommandState& state, const SGunRenderParams& params,
                             const CModelFlagsMPT& flags);
  void QueueRenderHUD_FaceReflection(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& a,
                                     const CVector3f& b, const CModelFlagsMPT& flags);
  void RequestPreRenderIfFirstCommand(CGameRenderCommandState& state);
  void SetLightProbeEvaluationWorldPosition(const rstl::optional_object< CVector3f >& pos);
  void RequestSurfaceData(NModelSurfaceDataMPT::EGenerationState state);
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT >& SurfaceData();

  inline bool HasTransparentParts() const { return mHasTransparentParts; } // guess

private:
  bool x131_;
  bool mHasTransparentParts;
  uint mFrame; // the last one with a command
  CObjectId mModelId;
  rstl::optional_object< CVector3f > mProbePosition;
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > mSurfaceData;
  signed char mSurfaceState;
};
CHECK_SIZEOF(CSkinnedModelSceneNodeProxyMP1, 0x170);
