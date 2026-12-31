#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrRealActionPayload;
class CRealValueRelayGOC;

class CRealNumberDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRealNumberDriverGOC);

  CRealNumberDriverGOC(SGOComponentInfo& info);
  ~CRealNumberDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);

  void Think(CStateManager& mgr, float dt);
  float GetMinTime() const;

  float GetMaxTime() const;

  float GetTimeRange() const;

  float GetTimePercentage() const;

  const CRealValueRelayGOC* GetRealValueRelayGOC(const CStateManager& mgr) const;

private:
  // What to do with the time; the names are guesses.
  enum { kTC_Stop = 1, kTC_Start = 2, kTC_Reset = 4 };

  void SetupTimer(CStateManager& mgr, uint change);
  void SetTime(float time, CStateManager& mgr);

  TFrameSignal::slot mThinkSlot;
  TUniqueId mRelay;
  float mTime;
  bool mRunning;
};
CHECK_SIZEOF(CRealNumberDriverGOC, 0xc0);
