#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Weapons/CTargetableProjectileMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDamageInfoMP1;
class CGenDescription;
class CWeaponDescription;

class CTargetableProjectileMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CTargetableProjectileMP1GOC);

  CTargetableProjectileMP1GOC(SGOComponentInfo& info);
  ~CTargetableProjectileMP1GOC() override;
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

  static TUniqueId CreateTargetableProjectileGameObject(bool a, CStateManager& mgr, TAreaId area, const TToken< CWeaponDescription >& d, EWeaponType e, const CTransform4f& xf, EMaterialTypesMP1 g, const CDamageInfoMP1& damage, const CDamageInfoMP1& i_, TUniqueId id, const TToken< CWeaponDescription >& k, TUniqueId l_, uint m, const rstl::optional_object< TLockedToken< CGenDescription > >& n, CObjectId o, bool p);

private:
  rstl::optional_object< CTargetableProjectileMP1 > mEntity;
};
CHECK_SIZEOF(CTargetableProjectileMP1GOC, 0x6c0);
