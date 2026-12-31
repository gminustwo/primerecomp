#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Weapons/CNewFlameThrowerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CNewFlameThrowerMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CNewFlameThrowerMP1GOC);

  CNewFlameThrowerMP1GOC(SGOComponentInfo& info);
  ~CNewFlameThrowerMP1GOC() override;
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

  static TUniqueId CreateNewFlameThrowerGameObject(CStateManager& mgr, const TToken< CWeaponDescription >& weapon,
                                                   const rstl::string& name, EWeaponType type,
                                                   const CWeaponAssetInfoMP1& assetInfo, const CTransform4f& xf,
                                                   EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage,
                                                   TUniqueId owner, TAreaId area, uint flags);

private:
  rstl::optional_object< CNewFlameThrowerMP1 > mEntity;
};
CHECK_SIZEOF(CNewFlameThrowerMP1GOC, 0x740);
