#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrPhaseLooperActionPayload;

class CPhaseLooperGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPhaseLooperGOC);

  CPhaseLooperGOC(SGOComponentInfo& info);
  ~CPhaseLooperGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DEPRECATEDStartOneShot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg, const SLdrPhaseLooperActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DEPRECATEDStartLooping(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_HardStop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FinishLooping(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void StartDrivingPhase(CStateManager& mgr);

  void StopDrivingPhase(CStateManager& mgr);

  void CachePhaseDrivenObjects(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  bool mRunning;
  bool mLooping;
  CPhaseDriverUtil mDriver;
  float mPhase;
  rstl::optional_object< float > mSpeed;
  NScriptMsg::SOriginator mOriginator;
  float mLoopStart;
  float mLoopEnd;
  float mRate;
  int mIndex;
};
CHECK_SIZEOF(CPhaseLooperGOC, 0x140);
