#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NVertAnimUtil.hpp"
#include "MetroidPrime/NGameVertexAnimation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodBase.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

class CRenderVertexAnimatedModel final : public CRenderMethodBase {
public:
  CRenderVertexAnimatedModel(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderVertexAnimatedModel() override;

  TYPEDEF_CLASS(RenderVertexAnimatedModel);

  void Create(CStateManager& mgr, CGameObjectComponent& component, const SLdrModelLightingData& lighting,
              const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                    const SLdrModelLightingData& lighting) override;
  void UpdateRenderState(const CStateManager& mgr) override;
  void SetColorEffect(EColorEffect effect, const CColor4f& color) override;
  bool SetAnimUvPhase(float phase) override;
  bool SetAnimUvRate(float rate) override;
  float GetCachedAnimUvPhase() const override;
  float GetCachedAnimUvRate() const override;
  const TSLdrVector< SLdrMaterialDataOverride >& GetMaterialDataOverride() const override;
  CRenderVertexAnimatedModel* AsRenderVertexAnimatedModel() override;
  const CRenderVertexAnimatedModel* GetAsRenderVertexAnimatedModel() const override;

  void ClearDataSourceUpdates();
  void BuildDataSourceUpdates(const CGameObjectComponent& component);
  void PlayDefaultAnim(CStateManager& mgr);
  void SetVertAnimCoord(float coord);
  float GetCachedVertAnimCoord() const;
  void AnimationThink(CStateManager& mgr, float dt);
  void EmitVertAnimUserEvent(CStateManager& mgr, const NVertAnimUtil::CVertAnimUserNotify& notify);

  // Clips start at a time in seconds.
  void PlayVertAnim(uint clip, uint playlistIndex, NGameVertexAnimation::EPlayDirection direction,
                    NGameVertexAnimation::EPlayWrapMode wrap, float playRate, float time);
  void PlayVertAnimByName(const rstl::string& name, bool onlyStart, NGameVertexAnimation::EPlayDirection direction,
                          NGameVertexAnimation::EPlayWrapMode wrap, float playRate, float time);
  void QueueVertAnim(uint clip, uint playlistIndex, NGameVertexAnimation::EPlayDirection direction,
                     NGameVertexAnimation::EPlayWrapMode wrap, float playRate, float time);
  void QueueVertAnimByName(const rstl::string& name, uint playlistIndex, bool onlyStart,
                           NGameVertexAnimation::EPlayDirection direction, NGameVertexAnimation::EPlayWrapMode wrap,
                           float playRate, float time);
  // The clip whose name it is, or starts with it.
  rstl::optional_object< uint > FindVertAnimClipIndexByName(const rstl::string& name, bool onlyStart) const;
  void SetDynamicPlayRate(float playRate);
  void SetVertAnimPhase(uint clip, NGameVertexAnimation::EPlayDirection direction,
                        NGameVertexAnimation::EPlayWrapMode wrap, float phase);
  void SetVertAnimPhaseByName(const rstl::string& name, bool onlyStart, NGameVertexAnimation::EPlayDirection direction,
                              NGameVertexAnimation::EPlayWrapMode wrap, float phase);
  void SetVertAnimTime(uint clip, NGameVertexAnimation::EPlayDirection direction,
                       NGameVertexAnimation::EPlayWrapMode wrap, float time);
  void SetVertAnimTimeByName(const rstl::string& name, bool onlyStart, NGameVertexAnimation::EPlayDirection direction,
                             NGameVertexAnimation::EPlayWrapMode wrap, float time);
  void StopVertAnim();
  bool IsVertAnimStopped() const;
  virtual rstl::single_ptr< ISlot > ConnectVertAnimUserEvent(
      const TFunctorR< void, CStateManager&, const NVertAnimUtil::CVertAnimUserNotify&, const TUniqueId >& callback);

private:
  const SLdrRenderVertexAnimatedModel& GetData() const {
    return static_cast< const SLdrRenderVertexAnimatedModel& >(*mProperties);
  }

  inline void ClearAnimUvCommands();
  inline NVertAnimUtil::CVertAnimUserNotify BuildNotify(NVertAnimUtil::EVertAnimUserNotifyType type) const;

  rstl::ncrc_ptr< CModelSceneNodeProxy > mNode;
  rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand > mAnimUvRate;
  rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand > mAnimUvPhase;
  CModelSceneNodeProxy::TDataSourceDirtyFlags mAnimUvRateFlag;
  CModelSceneNodeProxy::TDataSourceDirtyFlags mAnimUvPhaseFlag;
  rstl::vector< NVertAnimUtil::SClipRange > mClipRanges;
  NVertAnimUtil::CClipSimulationQueue mClips;
  rstl::weak_ptr< NVertAnimModelDataSourceInstanceCommands::CSetCoordCommand > mCoord;
  CModelSceneNodeProxy::TDataSourceDirtyFlags mCoordFlag;
  TSignalR< void, CStateManager&, const NVertAnimUtil::CVertAnimUserNotify&, const TUniqueId > mVertAnimSignal;
};
CHECK_SIZEOF(CRenderVertexAnimatedModel, 0x1d8);
