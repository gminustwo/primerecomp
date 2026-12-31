#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Remembers a number for the scripts of its area.
class CRelayMemoryGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayMemoryGOC);

  CRelayMemoryGOC(SGOComponentInfo& info);
  ~CRelayMemoryGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetToCondition2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition6(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition9(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition5(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToMin(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition4(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition0(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition8(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToDefault(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition7(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToCondition3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg);

  int GetValue(const CStateManager& mgr) const;
  void SetValue(CStateManager& mgr, int value, const NScriptMsg::SOriginator& originator);
  void SetValueToCondition(CStateManager& mgr, int condition, const NScriptMsg::SOriginator& originator);
  void SendScriptMsgsForValueQuery(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  static NScriptMsg::EScriptAction GetSetToMaxAction();

private:
  int mValue; // the area keeps it as an environment variable; the name is a guess
};
CHECK_SIZEOF(CRelayMemoryGOC, 0x80);
