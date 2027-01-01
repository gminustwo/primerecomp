#pragma once

#include "Kyoto/Graphics/CFogVolumeSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrFogVolume;

// Fog that fills a model. Its color can change with the time.
class CFogVolumeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFogVolumeGOC);

  CFogVolumeGOC(SGOComponentInfo& info);
  ~CFogVolumeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TogglePlaybackDirection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayBackward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayForward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);
  void SetPhase(CStateManager& mgr, float phase);

  void SetShowFog(CStateManager& mgr, bool show);

  static void Interpolate(CFogVolumeGOC& out, const CFogVolumeGOC& from, const CFogVolumeGOC& to, float t);

  static void Interpolate_Position(CFogVolumeGOC& out, const CFogVolumeGOC& from, const CFogVolumeGOC& to, float t);

private:
  void ResetTimeMgr(const SLdrFogVolume& properties);
  void RebuildRenderNode(CStateManager& mgr, bool active);
  void UpdateExclusiveActivation(CStateManager& mgr, bool active);
  void UpdateColor(CFogVolumeSceneNodeProxy& node);
  inline void SendTimeEvents(CStateManager& mgr, CTimePlaybackManager::EResult result);

  TRenderStateSignal::slot mUpdateRenderStateSlot;
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CFogVolumeSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
  CTimePlaybackManager mTime;
  bool mShowFog;
};
CHECK_SIZEOF(CFogVolumeGOC, 0x100);
