#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureNavigationLogic_Ground.hpp"
#include "MetroidPrime/PathFinding/CPathPoint.hpp"
#include "MetroidPrime/Typedefs/CreatureNavigationLogic/ICreatureNavigationLogic.hpp"
#include "rstl/optional_object.hpp"

class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CCreatureCollisionAvoidanceGOC;
class CCreatureTurnBehaviorGOC;
class CDynamicActorCollisionGOC;
class CEntityGOC;
class CPathFindGOC;
class CSteeringGOC;

// Walks, runs, jumps and climbs small ledges.
class CCreatureNavigationLogic_Ground final : public ICreatureNavigationLogic {
public:
  CCreatureNavigationLogic_Ground(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureNavigationLogic_Ground() override;

  TYPEDEF_CLASS(CreatureNavigationLogic_Ground);

  bool EntityLoaded(CStateManager& mgr, TUniqueId owner) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void Activate(CStateManager& mgr) override;
  void Deactivate(CStateManager& mgr) override;
  void ConnectFunctors(CStateManager& mgr) override;
  void DisconnectFunctors(CStateManager& mgr) override;
  void Reset(CStateManager& mgr) override;
  void Think(CStateManager& mgr, float dt) override;
  void ConnectFSM(CFiniteStateMachineInstance& fsm) override;
  float GetMaxSpeed(const CStateManager& mgr) const override;
  void AdjustPath(CStateManager& mgr) override;
  bool ShouldUsePathFind() const override;
  bool ShouldUsePointSearch() const override;
  bool ShouldWait(const CStateManager& mgr) const override;
  bool AllowCollisionAvoidance(const CStateManager& mgr) const override;
  CVector3f GetPreferredVelocity(const CStateManager& mgr) const override;
  void IssueJumpRequest(CStateManager& mgr, const CVector3f& target) override;
  bool ShouldJump(const CStateManager& mgr) const override;
  bool IsJumping() const override;
  void IssueClearObstructionRequest(CStateManager& mgr, const CPathPoint& point) override;
  bool ShouldClearObstruction(const CStateManager& mgr) const override;
  bool ShouldChangeMovementContext(const CStateManager& mgr) const override;
  void CheckForLedgeAssist(const CStateManager& mgr, float dt) override;
  bool ShouldLedgeAssist() const override;
  void ResetLedgeAssist() override;
  bool IsSteppingUp() const override;
  int GetLedgeAssistStepUpHeight() const override;
  bool AllowActiveTurns() const override;
  bool AllowSkidTurns() const override;
  NCommonFunctors::EUpdateResult ProcessSteeringHandler(CStateManager& mgr, float dt) override;
  void OnSteeringFinished(CStateManager& mgr, const CVector3f& direction, float dt) override;
  void ForwardLocomotion(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void DirectionalLocomotion(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void LoopingForward(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void LoopingDirectional(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void JumpToNextPathPoint(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void ClearObstruction(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void LedgeAssist(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void SlowToStop(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void ActiveTurn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void SkidTurn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) override;
  void ForwardLocomotionApproach(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                 float dt) override;
  const SLdrCommonNavigationData& GetCommonData() const override;
  const CCreatureNavigateBehaviorGOC* GetOwner(const CStateManager& mgr) const override;
  CCreatureNavigateBehaviorGOC* Owner(const CStateManager& mgr) const override;

  const CEntityGOC* GetEntityGOC(const CStateManager& mgr) const;
  CEntityGOC* EntityGOC(CStateManager& mgr);
  void EndSlowToStop();
  inline void UpdateSteeringMaxSpeed(CStateManager& mgr); // the names are guesses
  inline void StartAnimationAtMoveSpeed(CStateManager& mgr);
  rstl::optional_object< float > GetMaxSpeedFromAnimation(const CStateManager& mgr) const;
  void GetDesiredLocomotion(const CStateManager& mgr, CVector3f& direction, float& speed, CVector3f& facing) const;
  void CalculateLocomotionVars(const CStateManager& mgr, float dt, CVector3f& direction, float& speed,
                               CVector3f& facing) const;
  rstl::optional_object< CVector3f > CalculateCollisionAvoidanceVelocity(const CStateManager& mgr,
                                                                         const CVector3f& velocity,
                                                                         float maxSpeed) const;
  void UpdateSlowToStop(CStateManager& mgr);
  void ProcessJumpMove(CStateManager& mgr);
  void AdjustPathHeightsForAir(CStateManager& mgr);
  CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  CPathFindGOC* GetPathfindingComponent(const CStateManager& mgr) const;
  CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  CCreatureTurnBehaviorGOC* GetTurnBehavior(const CStateManager& mgr) const;
  const CCreatureCollisionAvoidanceGOC* GetCreatureCollisionAvoidanceGOC(const CStateManager& mgr) const;

private:
  inline const SLdrCreatureNavigationLogic_Ground& Data() const {
    return static_cast< const SLdrCreatureNavigationLogic_Ground& >(*mProperties);
  }

  TUniqueId mOwnerId;
  TUniqueId mCollisionAvoidanceId;
  rstl::optional_object< CVector3f > mJumpTarget;
  rstl::optional_object< CPathPoint > mObstruction;
  int mStepUpHeight; // -1 is none
  int mJumpState; // an EJumpState, of the last frame
  float x94_;
  float mDeceleration; // less than zero, to stop at the target
  rstl::optional_object< CVector3f > mStopPosition;
  bool mJumping;
  bool mSteppingUp;
  bool mAllowCollisionAvoidance;
  bool mSlowingToStop;
};
CHECK_SIZEOF(CCreatureNavigationLogic_Ground, 0xb0);
