#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CFlaahgraProjectileMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CFlaahgraProjectileMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CFlaahgraProjectileMP1RuntimeGOC);

  CFlaahgraProjectileMP1RuntimeGOC(SGOComponentInfo& info);
  ~CFlaahgraProjectileMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  static TUniqueId CreateFlaahgraProjectileMP1GameObject(bool active, CStateManager& mgr, bool projectileActive,
                                                         const TToken< CWeaponDescription >& desc,
                                                         const CTransform4f& xf, const CDamageInfoMP1& damage,
                                                         TUniqueId owner, TAreaId areaId);

private:
  rstl::optional_object< CFlaahgraProjectileMP1 > mEntity;
};
CHECK_SIZEOF(CFlaahgraProjectileMP1RuntimeGOC, 0x680);
