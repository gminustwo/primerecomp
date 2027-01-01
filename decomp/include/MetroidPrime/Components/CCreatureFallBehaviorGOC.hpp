#pragma once

#include "Kyoto/CSortedFunctor.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimCtrlState_Jump.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/NCommonFunctors.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCreatureMovementGOC;
class CAnimationControllerGOC;
class CCreatureHealthGOC;
class CCreatureScriptedJumpBehaviorGOC;
class CDynamicActorCollisionGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CLiquidInhabitantGOC;

class CCreatureFallBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureFallBehaviorGOC);

  CCreatureFallBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureFallBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);
  bool IsJumping(const CStateManager& mgr) const;

  // The game inlines it; the name is a guess.
  inline int GetLandLocomotionState() const { return int(mLandLocomotionState); }
  enum ECalculateLandLocomotionStatePriority : int;

  typedef TFunctorR< const NCommonFunctors::EUpdateResult, CStateManager&, NCreaturePasDefs::ELandLocomotionState& >
      TCalculateLandLocomotionStateCallback;
  bool CacheRequiredComponents();
  void CacheOptionalComponents();
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement,
                              const NActorMovement::EContext context);
  const CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetCreatureMovementGOC(const CStateManager& mgr) const;
  const CCreatureHealthGOC* GetCreatureHealthGOC(const CStateManager& mgr) const;
  const CLiquidInhabitantGOC* GetLiquidInhabitantGOC(const CStateManager& mgr) const;
  const CCreatureScriptedJumpBehaviorGOC* GetScriptedJumpGOC(const CStateManager& mgr) const;
  bool IsJumping(CStateManager& mgr, const CFSMProperties& properties) const;
  void Fall(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void MasterSlaveFall(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void SetInitialJumpState(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CheckFallDeath(CStateManager& mgr);
  void CalculateLandLocomotionState(CStateManager& mgr);
  void EnableAnimationMovement(CStateManager& mgr);
  void ProcessFallState(CStateManager& mgr, EFSMStateMsg msg);
  void DisableAnimationMovement(CStateManager& mgr);
  void IssueFallRequest(CStateManager& mgr);
  void ConnectCalculateLandLocomotionStateFunctor(const TCalculateLandLocomotionStateCallback& callback,
                                                  ECalculateLandLocomotionStatePriority priority);

private:
  TFrameSignal::slot mBeforeThinkSlot;
  TUniqueId mPhysicsId;
  TUniqueId mAnimationControllerId;
  TUniqueId mMovementId;
  TUniqueId mHealthId;
  TUniqueId mLiquidInhabitantId;
  TUniqueId mScriptedJumpId;
  rstl::vector< CSortedFunctor< TCalculateLandLocomotionStateCallback > > mCalculateLandLocomotionState;
  CVector3f mFallStart;
  bool mCheckingFall;
  CAnimCtrlState_Jump::EJumpState mInitialJumpState;
  NCreaturePasDefs::ELandLocomotionState mLandLocomotionState;
  bool mFalling;
  bool mHasLandLocomotion;
};
CHECK_SIZEOF(CCreatureFallBehaviorGOC, 0x100);
