#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPointOfInterestMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrObjectIdActionPayload;

class CPointOfInterestMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CPointOfInterestMP1GOC);

  CPointOfInterestMP1GOC(SGOComponentInfo& info);
  ~CPointOfInterestMP1GOC() override;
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
  void OnAction_SetDebugScanObject(CStateManager& mgr, const CScriptMsg& msg, const SLdrObjectIdActionPayload& payload);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);

private:
  rstl::optional_object< CScriptPointOfInterestMP1 > mEntity;
};
CHECK_SIZEOF(CPointOfInterestMP1GOC, 0x340);
