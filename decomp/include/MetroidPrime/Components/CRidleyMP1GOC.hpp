#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CRidleyMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CRidleyMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CRidleyMP1GOC);

  CRidleyMP1GOC(SGOComponentInfo& info);
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableShadow(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableShadow(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartWingBurnCinematic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);

private:
  rstl::optional_object< CRidleyMP1 > mEntity;
};
CHECK_SIZEOF(CRidleyMP1GOC, 0x16c0);
