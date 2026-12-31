#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CCreatureHealthGOC;
class CDamageInfo;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CTakeDamageGOC;

class CCreatureFireDamageGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureFireDamageGOC);

  CCreatureFireDamageGOC(SGOComponentInfo& info);
  ~CCreatureFireDamageGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool CacheRequiredComponents();
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ShouldHitReact(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsOnFire(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldStartBurning(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldStopBurning(CStateManager& mgr, const CFSMProperties& properties) const;
  void StartBurning(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void StopBurning(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CatchFire(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void HandleDamaged(CStateManager& mgr, const NDamageType::TDamageAmount& damage, float health, TUniqueId attacker,
                     const CDamageInfo& info, TUniqueId originator);
  void SetOnFire(const CStateManager& mgr);
  const CCreatureHealthGOC* GetHealthGOC(const CStateManager& mgr) const;
  void DouseFire(const CStateManager& mgr);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CTakeDamageGOC* GetTakeDamageGOC(const CStateManager& mgr) const;
  void ConnectFunctors(CStateManager& mgr);
  inline void Clear();

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mAnimationControllerId;
  TUniqueId mTakeDamageId;
  TUniqueId mCreatureHealthId;
  float mFireAmount;
  float mTime; // since it caught fire
  bool mOnFire;
  bool mShouldHitReact;
  bool mShouldStartBurning;
  bool mShouldStopBurning;
  int mAnimation;
  int mEffect;
  char xa0_[0x20];
};
CHECK_SIZEOF(CCreatureFireDamageGOC, 0xc0);
