#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCreature.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrIntActionPayload;
class CStateManagerObject;
class CAnimationControllerGOC;
class CCreatureMovementGOC;
class CDynamicActorCollisionGOC;
class CFSMControllerGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureSpawnBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureSpawnBehaviorGOC);

  CCreatureSpawnBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureSpawnBehaviorGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_BreakSpawnIdle(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetSpawnAnimationType(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  bool HasSpawnJumpWaypoint(const CStateManagerObject& objects) const;

  inline bool IsInSpawn() const { return mSpawning != 0; } // the name is a guess
  inline bool CanUseSpawnJumpWaypoint() const;             // the name is a guess
  inline void SetSpawnJumpWaypoint(TUniqueId id) { mSpawnJumpWaypoint = id; }
  typedef TFunctorR< void, CStateManager& > TBreakSpawnIdleCallback;

  typedef TFunctorR< void, CStateManager& > TOnSpawnStatusChangeCallback;
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ShouldPlaySpawnAnimation(CStateManager& mgr, const CFSMProperties& properties) const;
  bool SpawnHasInitialDelay(CStateManager& mgr, const CFSMProperties& properties) const;
  bool SpawnShouldFacePlayer(CStateManager& mgr, const CFSMProperties& properties) const;
  bool SpawnUsesExternalEvent(CStateManager& mgr, const CFSMProperties& properties) const;
  bool SpawnExternalEventFired(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldSpawnJump(CStateManager& mgr, const CFSMProperties& properties) const;
  void SpawnSetInitialDelay(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SpawnFacePlayer(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SpawnStarted(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SpawnEnded(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void PrepareSpawnJump(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Spawn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void SetFSMDelay(CStateManager& mgr, float delay);
  CCreatureMovementGOC* MovementGOC(CStateManager& mgr) const;
  bool CacheRequiredComponentIds(CStateManager& mgr);
  void CacheOptionalComponentIds(CStateManager& mgr);
  CFSMControllerGOC* FsmControllerGOC(CStateManager& mgr) const;
  void ConnectBreakSpawnIdle(const TBreakSpawnIdleCallback& callback);
  void BreakSpawnIdle(CStateManager& mgr);
  void HandleOtherCreatureAction(CStateManager& mgr, const TUniqueId id, const NCreature::EBroadcastAction action);
  CDynamicActorCollisionGOC* PhysicsGOC(CStateManager& mgr) const;
  CAnimationControllerGOC* AnimControllerGOC(CStateManager& mgr) const;
  void ConnectOnSpawnStatusChange(const TOnSpawnStatusChangeCallback& callback);
  void NotifySpawnStatusChange(CStateManager& mgr);
  void SetAnimationType(int arg);
  void NotifyBreakSpawnIdle(CStateManager& mgr);

  inline int GetAnimationType() const { return mAnimationType; } // the name is a guess

private:
  rstl::vector< TFunctorR< void, CStateManager& > > mSpawnStatusChanged;
  rstl::vector< TFunctorR< void, CStateManager& > > mBreakSpawnIdle;
  TUniqueId mAnimationControllerId;
  TUniqueId mPhysicsId;
  TUniqueId mFSMControllerId;
  TUniqueId mMovementId;
  TUniqueId mSpawnJumpWaypoint;
  int x74_;
  int mAnimationType;
  bool mSpawning;
  bool mPlayAnimation;
  bool mIdleBroken;
  bool mSpawned;
};
CHECK_SIZEOF(CCreatureSpawnBehaviorGOC, 0x80);
