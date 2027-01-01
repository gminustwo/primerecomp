#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Weapons/CWaveBusterMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDamageInfoMP1;
class CTransform4f;
class CWeaponDescription;

class CWaveBusterMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CWaveBusterMP1GOC);

  CWaveBusterMP1GOC(SGOComponentInfo& info);
  ~CWaveBusterMP1GOC() override;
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

  static TUniqueId CreateWaveBusterGameObject(bool active, CStateManager& mgr,
                                              const TToken< CWeaponDescription >& desc, EWeaponType type,
                                              const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                                              const CDamageInfoMP1& damage, TUniqueId owner, TAreaId areaId,
                                              TUniqueId homingTarget, uint attribs);

private:
  rstl::optional_object< CWaveBusterMP1 > mEntity;
};
CHECK_SIZEOF(CWaveBusterMP1GOC, 0x6c0);
