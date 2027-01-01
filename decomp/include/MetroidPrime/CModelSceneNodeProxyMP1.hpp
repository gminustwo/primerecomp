#pragma once

#include "Kyoto/Graphics/CModelSceneNodeProxy.hpp"
#include "types.h"

class CColor4f;
class CGameRenderCommandState;
class CMatrix4f;
class CModelFlagsMPT;
struct SModelGroundConformingParams;
struct SModelThermalParams;

namespace NCustomRender {
enum EAshType : uchar;
} // namespace NCustomRender

namespace NRenderSilhouette {
enum ESilhouetteType : uchar;
} // namespace NRenderSilhouette

// A model of Prime 1's in a scene.
class CModelSceneNodeProxyMP1 : public CModelSceneNodeProxy {
public:
  static CModelSceneNodeProxyMP1* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const CModelSceneNodeCreateData& data,
                                        const CTransform4f& xf, bool active);
  CModelSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                          const CModelSceneNodeCreateData& createData, const rstl::ncrc_ptr< CModelSceneNodeData >& data,
                          const CTransform4f& xf, TToken< CRenderModel >&& model, bool active,
                          bool hasTransparentParts);
  ~CModelSceneNodeProxyMP1() override;

  void QueueRenderDefault_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags);
  void QueueRenderDecal_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags);
  void QueueRenderDecal_Sorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags);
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
  void QueueRenderThermal(CGameRenderCommandState& state, const SModelThermalParams& params,
                          const CModelFlagsMPT& flags);
  void UpdateGroundConformingParams(const SModelGroundConformingParams& params);
  void BuildAnimUvCommands();
  void ClearAnimUvCommands();
  void RequestPreRenderIfFirstCommand(CGameRenderCommandState& state);
  void SetAnimUvRate(float rate);
  void SetAnimUvTime(float time);

  // The names are guesses.
  inline bool HasTransparentParts() const { return mHasTransparentParts; }
  inline bool HasAnimUv() const { return mHasAnimUv; }

private:
  uint mFrame; // the last one with a command
  bool mHasTransparentParts;
  bool mHasAnimUv;
  rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand > mAnimUvRate;
  rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvTimeCommand > mAnimUvTime;
  TDataSourceDirtyFlags mAnimUvRateFlag;
  TDataSourceDirtyFlags mAnimUvTimeFlag;
};
CHECK_SIZEOF(CModelSceneNodeProxyMP1, 0x158);
