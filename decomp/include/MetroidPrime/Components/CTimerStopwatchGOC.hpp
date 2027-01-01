#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrSetTimeWithOffsetPayload;

class CTimerStopwatchGOC final : public ITimerGOC {
public:
  COMPONENT_CASTS(CTimerStopwatchGOC);

  CTimerStopwatchGOC(SGOComponentInfo& info);
  ~CTimerStopwatchGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  float GetTime() const override;
  float GetTimePercentage() const override;
  float GetTimeRange() const override;
  void SetTime(float time, CStateManager& mgr) override;

  void OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToInitialTime(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void OnAction_SetToTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrSetTimeWithOffsetPayload& payload);
  void SetupTimer(uint flags, CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void RebuildPhaseUtil(CStateManager& mgr);

private:
  // What SetupTimer is to do; the names are guesses.
  enum ESetup { kS_Stop = 1, kS_Start = 2, kS_Reset = 4 };

  inline float GetPhase() const;
  inline void Start(const NScriptMsg::SOriginator& originator);
  inline void UpdateThinkSlot();

  TFrameSignal::slot mThinkSlot;
  float mTime;
  NScriptMsg::SOriginator mOriginator; // whoever started it
  rstl::single_ptr< CPhaseDriverUtil > mPhaseUtil; // only if it is linked to something
  bool mRunning;
};
CHECK_SIZEOF(CTimerStopwatchGOC, 0x100);
