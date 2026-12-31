#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPlayerMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CPlayerMP1GOC);

  CPlayerMP1GOC(SGOComponentInfo& info);
  ~CPlayerMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static void CreateGlobalPlayerGameObject(CStateManager& mgr);

private:
  rstl::optional_object< CPlayerMP1 > mEntity;
};
CHECK_SIZEOF(CPlayerMP1GOC, 0x1840);
