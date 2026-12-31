#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptAreaAttributesMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAreaAttributesMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CAreaAttributesMP1GOC);

  CAreaAttributesMP1GOC(SGOComponentInfo& info);
  ~CAreaAttributesMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  rstl::optional_object< CScriptAreaAttributesMP1 > mEntity;
};
CHECK_SIZEOF(CAreaAttributesMP1GOC, 0x180);
