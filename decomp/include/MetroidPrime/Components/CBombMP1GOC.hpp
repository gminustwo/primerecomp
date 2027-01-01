#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Weapons/CBombMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CBombMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CBombMP1GOC);

  CBombMP1GOC(SGOComponentInfo& info);
  ~CBombMP1GOC() override;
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
  static TUniqueId CreateBombGameObject(bool active, CStateManager& mgr, TToken< CGenDescription > a,
                                        TToken< CGenDescription > b, TToken< CGenDescription > c, TUniqueId owner,
                                        TAreaId areaId, float fuse, const CTransform4f& xf,
                                        const CDamageInfoMP1& damage, uint attribs);

private:
  rstl::optional_object< CBombMP1 > mEntity;
};
CHECK_SIZEOF(CBombMP1GOC, 0x500);
