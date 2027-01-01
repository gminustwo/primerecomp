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

struct SLdrRealActionPayload;

class CTimerGOC : public ITimerGOC {
public:
  COMPONENT_CASTS(CTimerGOC);

  CTimerGOC(SGOComponentInfo& info);
  ~CTimerGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  float GetTime() const override;
  float GetTimePercentage() const override;
  float GetTimeRange() const override;
  void SetTime(float time, CStateManager& mgr) override;

  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetTime(CStateManager& mgr, const CScriptMsg& msg);

  void OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);

  void Think(CStateManager& mgr, float dt);
  void SetupTimer(uint flags, CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void RebuildPhaseUtil(CStateManager& mgr);

private:
  // What SetupTimer is to do; the names are guesses.
  enum ESetup { kS_Stop = 1, kS_Start = 2, kS_Reset = 4 };

  inline float GetPhase() const { return (mRange - mTime) / mRange; }
  inline void SetTimeLeft(float time, CStateManager& mgr);
  inline void Start(const NScriptMsg::SOriginator& originator);
  inline void UpdateThinkSlot();

  TFrameSignal::slot mThinkSlot;
  float mTime; // left
  float mRange;
  NScriptMsg::SOriginator mOriginator; // whoever started it
  bool mRunning;
  rstl::single_ptr< CPhaseDriverUtil > mPhaseUtil; // only if it is linked to something
};
CHECK_SIZEOF(CTimerGOC, 0x100);
