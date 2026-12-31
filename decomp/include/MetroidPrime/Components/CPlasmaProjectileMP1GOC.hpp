#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Weapons/CPlasmaProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPlasmaProjectileMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CPlasmaProjectileMP1GOC);

  CPlasmaProjectileMP1GOC(SGOComponentInfo& info);
  ~CPlasmaProjectileMP1GOC() override;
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

  static TUniqueId CreatePlasmaProjectileGameObject(CStateManager& mgr, const TToken< CWeaponDescription >& weapon,
                                                    const rstl::string& name, EWeaponType type,
                                                    const CBeamInfoMP1& beamInfo, const CTransform4f& xf,
                                                    EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage,
                                                    TUniqueId owner, TAreaId area, const CWeaponAssetInfoMP1& assetInfo,
                                                    const CObjectId& id, const CGuid& guid, bool b, uint flags,
                                                    NPlasmaProjectileMP1::ERenderMotionBlurWithBeamOverride motionBlur);

private:
  rstl::optional_object< CPlasmaProjectileMP1 > mEntity;
};
CHECK_SIZEOF(CPlasmaProjectileMP1GOC, 0x940);
