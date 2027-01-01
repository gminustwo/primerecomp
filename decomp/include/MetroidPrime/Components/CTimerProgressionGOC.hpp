#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrRealActionPayload;
class CPhaseRelayGOC;

class CTimerProgressionGOC final : public ITimerGOC {
public:
  enum EMovementState { kMS_Backward, kMS_Paused, kMS_Forward }; // the names are guesses

  COMPONENT_CASTS(CTimerProgressionGOC);

  CTimerProgressionGOC(SGOComponentInfo& info);
  ~CTimerProgressionGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  float GetTime() const override;
  float GetTimePercentage() const override;
  float GetTimeRange() const override;
  void SetTime(float time, CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartBackward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartForward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void UpdateThinkHandle(const CStateManager& mgr);
  void SetMovementState(const CStateManager& mgr, EMovementState state);
  void CheckSendEvents(CStateManager& mgr);
  CPhaseRelayGOC* GetPhaseRelayGOC(const CStateManager& mgr) const;

private:
  inline float GetPhase() const;
  inline bool IsDone() const;

  TFrameSignal::slot mThinkSlot;
  TUniqueId mPhaseRelayId;
  float mTime;
  float mLastTime;
  EMovementState mMovementState;
};
CHECK_SIZEOF(CTimerProgressionGOC, 0xc0);
