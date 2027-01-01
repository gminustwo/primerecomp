#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/COmegaPirateMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class COmegaPirateMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(COmegaPirateMP1GOC);

  COmegaPirateMP1GOC(SGOComponentInfo& info);
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleOpen(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Open(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptEvent GetShockWaveAttackScriptEvent();

private:
  rstl::optional_object< COmegaPirateMP1 > mEntity;
};
CHECK_SIZEOF(COmegaPirateMP1GOC, 0x1180);
