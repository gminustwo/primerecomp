#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Weapons/CElectricBeamProjectileMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CElectricBeamProjectileMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CElectricBeamProjectileMP1RuntimeGOC);

  CElectricBeamProjectileMP1RuntimeGOC(SGOComponentInfo& info);
  ~CElectricBeamProjectileMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  static TUniqueId CreateElectricBeamProjectileGameObject(
      CStateManager& mgr, const TToken< CWeaponDescription >& desc, EWeaponType type, const CElectricBeamInfoMP1& beam,
      const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner,
      TAreaId areaId, uint attribs);

private:
  rstl::optional_object< CElectricBeamProjectileMP1 > mEntity;
};
CHECK_SIZEOF(CElectricBeamProjectileMP1RuntimeGOC, 0x740);
