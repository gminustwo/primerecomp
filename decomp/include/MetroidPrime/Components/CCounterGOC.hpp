#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CPhaseDriverUtil;
struct SLdrIntActionPayload;

// Counts what happens, tells when it comes to nothing or to its highest value, and moves what it is linked to along with it.
class CCounterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCounterGOC);

  CCounterGOC(SGOComponentInfo& info);
  ~CCounterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToInitial(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_IncrementAndQueryValue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DecrementAndQueryValue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleDebugState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);

  enum EQueryValueOnChange { kQVOC_No, kQVOC_Yes }; // the values' names are guesses
  void SetCount(CStateManager& mgr, int count, const NScriptMsg::SOriginator& originator, EQueryValueOnChange query);
  void SetCountFromPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                         EQueryValueOnChange query);

  // The game inlines it; the name is a guess.
  inline int GetValue() const { return mValue; }
  void OnAction_SetCountToValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);

  void OnAction_AddCountToValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void RebuildPhaseUtil(CStateManager& mgr);
  void SetToValueIfActiveAndSendQueriedEvents(int value, CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void SetToValueIfActive(int value, CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void SetValue(CStateManager& mgr, int value, const NScriptMsg::SOriginator& originator);
  void SendQueriedScriptMsgs(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  int EnforceBounds(int value);
  void SendBoundsScriptMsgs(CStateManager& mgr, const NScriptMsg::SOriginator& originator);

private:
  inline float GetPhase() const;

  int mValue;
  rstl::single_ptr< CPhaseDriverUtil > mPhaseUtil; // for what is linked to it
};
CHECK_SIZEOF(CCounterGOC, 0x80);
