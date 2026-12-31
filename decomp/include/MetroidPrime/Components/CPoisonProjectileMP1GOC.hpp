#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CPoisonProjectileMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPoisonProjectileMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CPoisonProjectileMP1GOC);

  CPoisonProjectileMP1GOC(SGOComponentInfo& info);
  ~CPoisonProjectileMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreatePoisonProjectileGameObject(
      bool active, CStateManager& mgr, TAreaId area, const TToken< CWeaponDescription >& weapon, EWeaponType type,
      const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner,
      const CPoisonInfoMP1& poison, TUniqueId homingTarget, uint flags, const CVector3f& scale,
      const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle, CObjectId visorSfx, bool b);

private:
  rstl::optional_object< CPoisonProjectileMP1 > mEntity;
};
CHECK_SIZEOF(CPoisonProjectileMP1GOC, 0x740);
