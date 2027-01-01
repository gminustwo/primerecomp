#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Weapons/CPowerBombMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPowerBombMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CPowerBombMP1GOC);

  CPowerBombMP1GOC(SGOComponentInfo& info);
  ~CPowerBombMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreatePowerBombGameObject(bool active, CStateManager& mgr, const TToken< CGenDescription >& particle,
                                             const TToken< CGenDescription >& secondary, const CColor4f& color,
                                             const CObjectId& id, TUniqueId owner, TAreaId area, const CTransform4f& xf,
                                             const CDamageInfoMP1& damage);

private:
  rstl::optional_object< CPowerBombMP1 > mEntity;
};
CHECK_SIZEOF(CPowerBombMP1GOC, 0x500);
