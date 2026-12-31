#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CEnergyProjectileMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CEnergyProjectileMP1GOC);

  CEnergyProjectileMP1GOC(SGOComponentInfo& info);
  ~CEnergyProjectileMP1GOC() override;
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

  // A new entity with a projectile in the current room.
  static TUniqueId CreateEnergyProjectileGameObject(
      bool active, CStateManager& mgr, const TToken< CWeaponDescription >& desc, EWeaponType type,
      const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage,
      TUniqueId owner, TAreaId area, TUniqueId homingTarget, uint attribs, bool underwater,
      const CVector3f& scale,
      const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
      const rstl::optional_object< TLockedToken< CParticleElectric2Description > >& visorElectric,
      CObjectId visorSfx, bool sendCollideMsg, float thermalHeat);

private:
  rstl::optional_object< CEnergyProjectileMP1 > mEntity;
};
CHECK_SIZEOF(CEnergyProjectileMP1GOC, 0x680);
