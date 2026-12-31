#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDamageableTriggerMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDamageableTriggerMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CDamageableTriggerMP1GOC);

  CDamageableTriggerMP1GOC(SGOComponentInfo& info);
  ~CDamageableTriggerMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);

  void NotifyDamageEvent(CStateManager& mgr, const TUniqueId& id, const CVector3f& position);

private:
  rstl::optional_object< CScriptDamageableTriggerMP1 > mEntity;
};
CHECK_SIZEOF(CDamageableTriggerMP1GOC, 0x540);
