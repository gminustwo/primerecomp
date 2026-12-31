#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Weapons/CIceAttackProjectileMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CIceAttackProjectileMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CIceAttackProjectileMP1GOC);

  CIceAttackProjectileMP1GOC(SGOComponentInfo& info);
  ~CIceAttackProjectileMP1GOC() override;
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

  static TUniqueId
  CreateIceAttackProjectileGameObject(CStateManager& mgr, TAreaId area, const rstl::string& name,
                                      TToken< CGenDescription > particle1, TToken< CGenDescription > particle2,
                                      TToken< CGenDescription > particle3, TUniqueId owner, const CTransform4f& xf,
                                      const CDamageInfoMP1& damage, const CAABox& box, float f1, float f2,
                                      const SPlayerFrozenStateDataShip1& frozenData, CObjectId id1, CObjectId id2);

private:
  rstl::optional_object< CIceAttackProjectileMP1 > mEntity;
};
CHECK_SIZEOF(CIceAttackProjectileMP1GOC, 0x4c0);
