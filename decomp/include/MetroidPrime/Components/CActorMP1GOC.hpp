#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrObjectIdActionPayload;

struct SLdrActorMP1;

class CActorMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CActorMP1GOC);

  CActorMP1GOC(SGOComponentInfo& info);
  ~CActorMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void* TypesMatch(int type) const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ShipS_SetAsHostileTarget(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ShipS_SetSkinnedModel(CStateManager& mgr, const CScriptMsg& msg, const SLdrObjectIdActionPayload& payload);

private:
  static CObjectId GetPreferredModelAssetId(const SLdrActorMP1* properties);

  rstl::optional_object< CScriptActorMP1 > mEntity;
};
CHECK_SIZEOF(CActorMP1GOC, 0x5c0);
