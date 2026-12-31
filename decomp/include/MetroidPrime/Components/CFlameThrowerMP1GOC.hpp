#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/Entities/CFlameThrowerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CFlameThrowerMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CFlameThrowerMP1GOC);

  CFlameThrowerMP1GOC(SGOComponentInfo& info);
  ~CFlameThrowerMP1GOC() override;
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
  static TUniqueId CreateFlameThrowerGameObject(CStateManager& mgr, const TToken< CWeaponDescription >& desc,
                                                const rstl::string& name, EWeaponType type, const CFlameInfoMP1& flame,
                                                const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                                                const CDamageInfoMP1& damage, TUniqueId owner, TAreaId areaId,
                                                uint attribs, SPlayerFrozenStateDataShip1 frozen, float thermalHeat);

private:
  rstl::optional_object< CFlameThrowerMP1 > mEntity;
};
CHECK_SIZEOF(CFlameThrowerMP1GOC, 0x700);
