#pragma once

#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CDamageVulnerability.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDamageInfo;
class CAnimUserNotify;
class CAnimationControllerGOC;
class CContactResult;
class CCreatureHealthGOC;
class CCreatureRulesGOC;
class CDamageDescriptor;
class CFSMProperties;
class CFiniteStateMachineInstance;

namespace NResetObject {
class SResetContext;
}

class CDamageResult;

class CCreatureArmorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureArmorGOC);

  CCreatureArmorGOC(SGOComponentInfo& info);
  ~CCreatureArmorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_RestoreArmor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DestroyArmorNoReaction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DestroyArmor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  inline float GetArmor() const { return mArmor; } // name is a guess

  inline float GetHealthDamagePrevented() const { return mHealthDamagePrevented; } // likewise

  // The game inlines it; the name is a guess.
  inline int GetHitSeverity() const { return mHitSeverity; }
  inline void HideArmor(CStateManager& mgr); // the game inlines it, the name is a guess

  typedef TFunctorR< void, CStateManager&, const rstl::array< float, 5 >&, const float, const TUniqueId,
                     const CDamageInfo&, const TUniqueId >
      TArmorDamagedCallback;
  void DestroyArmor(CStateManager& mgr);
  void SetArmorVisibility(CStateManager& mgr, bool visible);
  void RestoreArmor(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  const bool IsHurtBy(const CDamageDescriptor& damage) const;
  CDamageResult GetDamageResult(const CStateManager& mgr, const CDamageInfo& damage) const;
  const CCreatureHealthGOC* GetCreatureHealthComponent(const CStateManager& mgr) const;
  void OnDamageResult(CStateManager& mgr, const TUniqueId attacker, const CDamageInfo& damage,
                      const CDamageResult& result);
  void ApplyContactDamage(CStateManager& mgr, const CContactResult& contact);
  bool DamageWillDestroyArmor(const CDamageInfo& damage) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ArmorExists(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldReactToArmorDamage(CStateManager& mgr, const CFSMProperties& properties) const;
  void DisableArmorReaction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  bool CacheRequiredComponents();
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void ConnectArmorDamaged(const TArmorDamagedCallback& callback);
  void HandleDestroyArmor(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleRestoreArmor(CStateManager& mgr, const CAnimUserNotify& notify);
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  const CCreatureRulesGOC* GetCreatureRulesComponent(const CStateManager& mgr) const;

private:
  CDamageVulnerability mDamageVulnerability;
  float mArmor;
  rstl::vector< TArmorDamagedCallback > mArmorDamagedCallbacks;
  TUniqueId mAnimationControllerId;
  TUniqueId mCreatureRulesId;
  TUniqueId mCreatureHealthId;
  int mHitSeverity;
  float mHealthDamagePrevented;
  bool mReactToArmorDamage;
  char x2ad_[0x13];
};
CHECK_SIZEOF(CCreatureArmorGOC, 0x2c0);
