#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CCreatureMovementGOC;
class CDynamicActorCollisionGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureHurlBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureHurlBehaviorGOC);

  CCreatureHurlBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureHurlBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool CacheRequiredComponents();
  void ConnectFunctors(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool IsOnGround(CStateManager& mgr, const CFSMProperties& properties) const;
  void Hurl(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetCreatureMovementGOC(const CStateManager& mgr) const;
  const CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;

  inline bool IsHurling() const { return mHurling; } // the name is a guess

private:
  TUniqueId mAnimationControllerId;
  TUniqueId mCreatureMovementId;
  TUniqueId mDynamicActorCollisionId;
  bool mHurling;
};
CHECK_SIZEOF(CCreatureHurlBehaviorGOC, 0x80);
