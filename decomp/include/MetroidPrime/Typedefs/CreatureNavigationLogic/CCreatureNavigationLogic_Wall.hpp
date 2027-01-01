#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureNavigationLogic_Wall.hpp"
#include "MetroidPrime/Typedefs/CreatureNavigationLogic/ICreatureNavigationLogic.hpp"
#include "rstl/optional_object.hpp"

class CAnimUserNotify;
class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CCollisionMaterial;
class CCreatureMovementGOC;
class CCreaturePatrolBehaviorGOC;
class CCreatureTurnBehaviorGOC;
class CDynamicActorCollisionGOC;
class CEntityGOC;
class CPathFindGOC;
class CSteeringGOC;
class CTerrainAlignment;
class CTerrainAlignmentGOC;

// Walks on walls and ceilings.
class CCreatureNavigationLogic_Wall final : public ICreatureNavigationLogic {
public:
  CCreatureNavigationLogic_Wall(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureNavigationLogic_Wall() override;

  TYPEDEF_CLASS(CreatureNavigationLogic_Wall);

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

  bool CacheRequiredComponents(const CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void HandleSurfaceAttachment(CStateManager& mgr, const CAnimUserNotify& notify);
  const rstl::optional_object< CVector3f > GetDesiredFaceDir(const CStateManager& mgr, float dt) const;
  const CRelAngle GetTurnThreshold(const CStateManager& mgr) const;

  bool IsAttachedToSurface(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanAttachToSurface(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanDetachFromSurface(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldNavigateSurface(CStateManager& mgr, const CFSMProperties& properties) const;
  void AttachToSurface(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DetachFromSurface(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateSurfaceAlignment(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void StartNavigatingSurface(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void StopNavigatingSurface(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void UpdateLocomotionVars(CStateManager& mgr, float dt, CVector3f& direction, float& speed) const;
  void UpdateSurfaceAlignment(CStateManager& mgr, float dt, float turnSpeed, float weight);
  void UpdateCharacterTypes(CStateManager& mgr, const CCollisionMaterial& material);
  void UpdatePointPathInfo(CStateManager& mgr);
  void RotateToDirection(CStateManager& mgr, CVector3f from, CVector3f to, float speed, float dt);
  void SnapToPlane(CStateManager& mgr, const CPlane& plane, const CVector3f& point, float weight);
  void SnapToSurface(CStateManager& mgr, const CTerrainAlignment& alignment, const CVector3f& point, float weight);
  void SnapToSurfaceAlignment(CStateManager& mgr, float dt);
  bool HasSurface(const CStateManager& mgr) const;
  bool IsAttachedToSurface(const CStateManager& mgr) const;
  bool IsOrientedToSurface(const CStateManager& mgr) const;
  bool IsPointNearPlane(const CVector3f& point, const CPlane& plane) const;
  rstl::optional_object< CPlane > GetSurface(const CStateManager& mgr) const;
  CVector3f GetSurfacePoint(const CStateManager& mgr) const;
  CVector3f GetDesiredMoveDirection(const CStateManager& mgr) const;
  float GetDistanceToTargetPositionSquared(const CStateManager& mgr) const;

  const CEntityGOC* GetEntityGOC(const CStateManager& mgr) const;
  CEntityGOC* EntityGOC(CStateManager& mgr);
  CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  CPathFindGOC* GetPathFindGOC(const CStateManager& mgr) const;
  CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  CCreatureMovementGOC* GetMovementComponent(const CStateManager& mgr) const;
  CCreatureTurnBehaviorGOC* GetTurnBehavior(const CStateManager& mgr) const;
  const CCreaturePatrolBehaviorGOC* GetPatrolBehavior(const CStateManager& mgr) const;
  CTerrainAlignmentGOC* GetTerrainAlignmentGOC(const CStateManager& mgr) const;

private:
  inline CTerrainAlignmentGOC* UpdateTerrainAlignment(CStateManager& mgr); // the name is a guess

  // The names are guesses.
  enum EAttachment { kA_None, kA_Attaching, kA_Attached };

  inline const SLdrCreatureNavigationLogic_Wall& Data() const {
    return static_cast< const SLdrCreatureNavigationLogic_Wall& >(*mProperties);
  }

  TUniqueId mOwnerId;
  TUniqueId mTerrainAlignmentId;
  TUniqueId mPatrolBehaviorId;
  CVector3f mPreferredVelocity;
  float x30_;
  CVector3f mFaceDirection;
  bool mNavigateSurface;
  rstl::optional_object< CPlane > mSurface;
  float mSurfaceTime; // until it forgets the last surface
  EAttachment mAttachment;
  float mSurfaceOffset;
  float mAttachCosine;
  float x68_; // a cosine
  bool x6c_; // the surface faces up more than x68_ says
  bool mLostSurface;
  int mWayPoint;
  bool mUsePointSearch;
};
CHECK_SIZEOF(CCreatureNavigationLogic_Wall, 0x78);
