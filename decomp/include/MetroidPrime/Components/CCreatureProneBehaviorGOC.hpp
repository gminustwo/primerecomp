#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CDamageInfo;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureProneBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureProneBehaviorGOC);

  CCreatureProneBehaviorGOC(SGOComponentInfo& info);
  inline ~CCreatureProneBehaviorGOC() override {}
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool CacheRequiredComponentIds();
  void ConnectCreatureFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void Prone(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  bool FinishedProne(CStateManager& mgr, const CFSMProperties& properties) const;
  void HandleArmorDamaged(CStateManager& mgr, const NDamageType::TDamageAmount& damage, float armor, TUniqueId attacker,
                          const CDamageInfo& info, TUniqueId originator);
  void SetDuration(float duration);
  void HandleDamaged(CStateManager& mgr, const NDamageType::TDamageAmount& damage, float health, TUniqueId attacker,
                     const CDamageInfo& info, TUniqueId originator);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool HasProne(CStateManager& mgr, const CFSMProperties& properties) const;

private:
  TUniqueId mAnimationControllerId;
  rstl::optional_object< float > mDuration;
  float mTime;
};
CHECK_SIZEOF(CCreatureProneBehaviorGOC, 0x80);
