#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraWaypointMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CCameraWaypointMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CCameraWaypointMP1GOC);

  CCameraWaypointMP1GOC(SGOComponentInfo& info);
  ~CCameraWaypointMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Arrived(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Next(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  rstl::optional_object< CScriptCameraWaypointMP1 > mEntity;
};
CHECK_SIZEOF(CCameraWaypointMP1GOC, 0x340);
