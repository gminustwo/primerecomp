#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CCreatureNavigateBehaviorGOC;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureWaitAtPositionBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureWaitAtPositionBehaviorGOC);

  CCreatureWaitAtPositionBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureWaitAtPositionBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_StopWaiting(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestWaitAtOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ShouldTakePosition(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasAssignedPost(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsOnAssignedPost(CStateManager& mgr, const CFSMProperties& properties) const;
  void UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateNavigationSpeed(CStateManager& mgr, const CFSMProperties& fsmProperties, float dt);
  void NotifyReachedPost(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void WaitAtPosition(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void RequestWaitAtOriginator(TUniqueId id);
  void StopWaiting();
  const CCreatureNavigateBehaviorGOC* GetNavigateBehavior(const CStateManager& mgr) const;
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  inline const CEntityGOC* GetPost(const CStateManager& mgr) const;
  bool IsOnAssignedPost(CStateManager& mgr) const;

private:
  TUniqueId mAnimationControllerId;
  TUniqueId mCreatureNavigateBehaviorId;
  TUniqueId mPostId;
  bool mWaiting;
};
CHECK_SIZEOF(CCreatureWaitAtPositionBehaviorGOC, 0x80);
