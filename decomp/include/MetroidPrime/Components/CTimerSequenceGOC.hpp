#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CTimerSequenceGOC : public ITimerGOC {
public:
  COMPONENT_CASTS(CTimerSequenceGOC);

  CTimerSequenceGOC(SGOComponentInfo& info);
  ~CTimerSequenceGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  float GetTime() const override;
  float GetTimePercentage() const override;
  float GetTimeRange() const override;
  void SetTime(float time, CStateManager& mgr) override;

  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetTimeScale(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  inline void SetTimeScale(float scale) { mTimeScale = scale; } // the game inlines it; the name is a guess

  void OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetTimeScale(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void UpdateThinkHandle();
  void NewTime(CStateManager& mgr, float time);
  void ReceiveExternalTime(CStateManager& mgr, float time);
  void SendEventsForTimeRange(CStateManager& mgr, float from, float to);

private:
  inline void Start(const CScriptMsg& msg);

  TFrameSignal::slot mThinkSlot;
  CScriptMsg mStartMsg; // whoever started it is the originator of what it sends
  float mTime;
  float mTimeScale;
  bool mRunning;
};
CHECK_SIZEOF(CTimerSequenceGOC, 0x100);
