#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "Kyoto/Graphics/CWaterSceneNodeProxy.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "types.h"

class CWaterMP1GOC;

class CWaterTransitionMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CWaterTransitionMP1GOC);

  CWaterTransitionMP1GOC(SGOComponentInfo& info);
  ~CWaterTransitionMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void CheckOnLoad(const CStateManager& mgr);
  void Start(const CStateManager& mgr);
  void Stop();
  void Reset();
  void UpdateThinkState();
  const CWaterMP1GOC* GetTarget(const CStateManager& mgr) const;
  CWaterMP1GOC* Target(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  CTimePlaybackManager mPlayback;
  SWaterTransitionState mFrom;
  SWaterTransitionState mTo;
  char xe0_[0x20];
};
CHECK_SIZEOF(CWaterTransitionMP1GOC, 0x100);
