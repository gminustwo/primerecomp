#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraFilterKeyframeMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CCameraFilterKeyframeMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CCameraFilterKeyframeMP1GOC);

  CCameraFilterKeyframeMP1GOC(SGOComponentInfo& info);
  ~CCameraFilterKeyframeMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);

  const NScriptMsg::EScriptEvent& GetInterpolateInCompleteEvent() const;

  const NScriptMsg::EScriptEvent& GetInterpolateOutCompleteEvent() const;

private:
  rstl::optional_object< CScriptCameraFilterKeyframeMP1 > mEntity;
};
CHECK_SIZEOF(CCameraFilterKeyframeMP1GOC, 0x180);
