#pragma once

#include "MetroidPrime/CDamageVulnerability.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CDamageDescriptor;
class CDamageInfo;
class CDamageResult;
class CPhaseDriverUtil;
struct SLdrDataEnumValueActionPayload;

// How much an object can take. Hooks into the object's CTakeDamageGOC, which gets the damage.
class CHealthGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHealthGOC);

  CHealthGOC(SGOComponentInfo& info);
  ~CHealthGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_DisableInvulnerability(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableInvulnerability(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestoreDefaultDamageVulnerability(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);

  int GetMaxHP(const CStateManager& mgr) const;
  int GetRemainingHP(const CStateManager& mgr) const;
  void OnAction_UseAlternateDamageVulnerability(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrDataEnumValueActionPayload& payload);
  void UseAlternateDamageVulnerability(const CDataEnumValue& name);
  void RebuildPhaseUtil(CStateManager& mgr);
  void UpdatePhaseResponders(CStateManager& mgr);
  float GetPhase() const;
  void ResetToMaxHP(CStateManager& mgr);
  void SetCurrentHealth(CStateManager& mgr, float health);
  void Heal(CStateManager& mgr, float amount);
  bool IsAtMaxHP() const;
  bool IsAlive(const CStateManager& mgr) const;
  bool IsHurtBy(const CDamageDescriptor& damage) const;
  bool CanReflect(const CDamageDescriptor& damage) const;
  void DeflectDamage(CStateManager& mgr, const CDamageInfo& damage);
  void ProcessAndNotifyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                              const CDamageInfo& damage, CDamageResult& result);

private:
  // The names of the fields are guesses.
  float mHealth;
  CDamageVulnerability mVulnerability;
  rstl::strong_ptr< CTakeDamageGOC::ITakeDamageHook > mDamageHook;
  rstl::single_ptr< CPhaseDriverUtil > mPhaseUtil; // for what shows the health
  bool mInvulnerable;
};
CHECK_SIZEOF(CHealthGOC, 0x2c0);
