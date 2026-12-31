#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/CAnimCtrlState_Locomotion.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/NCommonFunctors.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/PathFinding/CPathFindPointSearch.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureNavigationLogic/ICreatureNavigationLogic.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CFSMProperties;
class CCreatureMovementGOC;
class CCreatureTurnBehaviorGOC;
class CDynamicActorCollisionGOC;
class CPathFindGOC;
class CSteeringGOC;
struct SLdrDataEnumValueActionPayload;
struct SLdrLocomotionAnimationPayload;
struct SLdrRealActionPayload;
class CAnimPlaybackParms;
class CDataEnumValue;
class CFiniteStateMachineInstance;
class CPathPoint;
class CVector3f;
class ICreatureNavigationLogic;

class CCreatureNavigateBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureNavigateBehaviorGOC);

  CCreatureNavigateBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureNavigateBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_UseNavigationLogic(CStateManager& mgr, const CScriptMsg& msg,
                                   const SLdrDataEnumValueActionPayload& payload);
  void OnAction_OverrideMaxSpeed(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_OverrideMaxSpeedAnim(CStateManager& mgr, const CScriptMsg& msg,
                                     const SLdrLocomotionAnimationPayload& payload);
  void OnAction_RestoreDefaultMaxSpeed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  bool SupportsForwardLocomotion(const CStateManager& mgr) const;
  bool IsWithinDesiredDistance() const;
  bool IsPathOver(const CStateManager& mgr) const;
  bool IsPathOver(CStateManager& mgr, const CFSMProperties& properties) const;
  float CalculateTimeToMoveDistance(const CStateManager& mgr, CPathFindNavigation::ELocomotionMode mode,
                                    float distance) const;
  void SetPinDestinationToTargetEntityId(CStateManager& mgr, const TUniqueId& id);
  void SetLocomotionMode(CStateManager& mgr, CPathFindNavigation::ELocomotionMode mode);
  void SetOrientationTarget(const TUniqueId& id);
  void SetTargetPosition(const CVector3f& position);
  void OverrideMaxSpeed(CStateManager& mgr, NCreaturePasDefs::ELocomotionAnimation speed);
  void OverrideMaxSpeed(CStateManager& mgr, float speed);
  void SetActive(CStateManager& mgr, bool active);
  void RestoreDefaultMaxSpeed(CStateManager& mgr);
  void RequestUpdatedPath(CStateManager& mgr);
  void CancelPathFindRequest(CStateManager& mgr);
  void UpdatePathFind(CStateManager& mgr, EFSMStateMsg msg, float dt);
  void SetMovementConstraintFlagsIfNeeded(CStateManager& mgr, uint flags);
  typedef TFunctorR< const CAnimCtrlState_Locomotion::ELocoState, const CStateManager&, const float >
      TOverrideLocomotionCallback;
  void ConnectOverrideLocomotionFunctor(const TOverrideLocomotionCallback& callback);
  void UpdateLocomotionStateOverrideFunctor(CStateManager& mgr);
  float GetSeparationMaxSpeedMultiplier() const;
  bool HasCustomSteeringUpdate() const;

  CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  CPathFindGOC* GetPathfindingComponent(const CStateManager& mgr) const;
  CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  CCreatureTurnBehaviorGOC* GetTurnBehavior(const CStateManager& mgr) const;
  CCreatureMovementGOC* GetMovementComponent(const CStateManager& mgr) const;
  void TryOverrideFinalPointPosition(CStateManager& mgr, const CVector3f& position);

  // The game inlines these; the names are guesses.
  inline const CVector3f& GetSteeringDirection() const { return mNavigation.GetMoveDirection(); }
  inline const CVector3f& GetFacingDirection() const { return mNavigation.GetFaceDirection(); }
  inline int GetDesiredMovementContext() const { return mNavigation.GetMovementContext(); }
  inline float GetMaxSpeedLimit() const { return mNavigation.GetMoveSpeedLimit(); }
  inline CPathFindNavigation::ELocomotionMode GetLocomotionMode() const { return mNavigation.GetLocomotionMode(); }
  inline bool IsWaiting() const { return mNavigation.IsWaiting(); }
  inline const rstl::optional_object< CVector3f >& GetTargetPosition() const { return mTargetPosition; }
  inline const rstl::optional_object< float >& GetMaxSpeedOverride() const { return mMaxSpeedOverride; }
  inline const rstl::optional_object< NCreaturePasDefs::ELocomotionAnimation >& GetMaxSpeedAnimationOverride() const {
    return mMaxSpeedAnimationOverride;
  }
  inline bool IsActive() const { return mActive; }
  inline const rstl::optional_object< CVector3f >& GetLandTarget() const { return mNavigation.GetLandTarget(); }
  inline void SetMovement(const CVector3f& direction, float speed) {
    mMoveDirection = direction;
    mMoveSpeed = speed;
  }
  inline const CVector3f& GetMoveDirection() const { return mMoveDirection; }
  inline void SetMoveDirection(const CVector3f& direction) { mMoveDirection = direction; }
  inline const CVector3f& GetMoveFacing() const { return mMoveFacing; }
  inline void SetMoveFacing(const CVector3f& direction) { mMoveFacing = direction; }
  inline float GetMoveSpeed() const { return mMoveSpeed; }
  inline void SetMoveSpeed(float speed) { mMoveSpeed = speed; }
  inline void KeepMoveSpeed() { mLastMoveSpeed = mMoveSpeed; }
  inline void RestoreMoveSpeed() { mMoveSpeed = mLastMoveSpeed; }
  inline const CVector3f& GetTurnDirection() const { return mTurnDirection; }
  inline void SetTurnDirection(const CVector3f& direction) { mTurnDirection = direction; }
  inline float GetSlowDownTime() const { return mSlowDownTime; }
  inline float GetSlowDownDistance() const { return mSlowDownDistance; }
  inline bool Getx2f4() const { return x2f4_; }
  inline bool Getx2f5() const { return x2f5_; }
  inline bool Getx2f7() const { return x2f7_; }

  // The game inlines these; the names are guesses.
  inline bool SupportsDirectionalLocomotion() const { return mSupportsDirectionalLocomotion; }
  inline void SetDirectionalLocoTurnToFaceTargetThreshold(const CRelAngle& angle) {
    mDirectionalLocoTurnToFaceTargetThreshold = angle;
  }

  // The game inlines it; the name is a guess.
  inline float GetDesiredDistance() const { return mDesiredDistance; }
  inline void SetDesiredDistance(float distance) { mDesiredDistance = distance; }
  inline const rstl::optional_object< CVector3f >& GetFacePosition() const { return mFacePosition; }
  inline void SetFacePosition(const CVector3f& position) { mFacePosition = position; }
  inline void ClearFacePosition() { mFacePosition.clear(); }
  typedef TFunctorR< void, CStateManager&, const CVector3f&, const float, const rstl::optional_object< CVector3f >&,
                     const rstl::optional_object< CVector3f >&, const rstl::optional_object< CVector3f >&, const float >
      TCustomSteeringUpdate;

  inline ICreatureNavigationLogic& Logic() const {
    return *mLogics[mLogic];
  } // the game inlines it; the name is a guess, as are the next two

  inline bool MovesByAnimation(const CStateManager& mgr) const; // whether its animations may not move it

  inline void ReleaseRequest(CStateManager& mgr, rstl::optional_object< CAITaskRequest >& request);

  inline void UpdateSteeringMaxSpeed(CStateManager& mgr);

  inline bool LoadLogics(CStateManager& mgr); // whether all of them could be loaded

  typedef TFunctorR< const bool, CStateManager& > TTargetAreaCheckCallback;
  bool SetupRequiredComponents();
  void SetupOptionalComponents();
  void ConnectEntityFunctors(CStateManager& mgr);
  void IssueJumpRequest(CStateManager& mgr, const CVector3f& target);
  void IssueClearObstructionRequest(CStateManager& mgr, const CPathPoint& point);
  void EntityLoaded_SharedWithGenerationReset(CStateManager& mgr);
  void AreaEntitiesLoaded_SharedWithGenerationReset(CStateManager& mgr);
  void AdjustPath(void* const data);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  const NCommonFunctors::EUpdateResult ProcessSteeringHandler(CStateManager& mgr, const float dt);
  const rstl::optional_object< CVector3f > GetPreferredVelocity(const CStateManager& mgr) const;
  void OnSteeringFinished(CStateManager& mgr, const CVector3f& direction, const float dt);
  void MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement,
                              const NActorMovement::EContext context);
  void StartedTurn(CStateManager& mgr);
  const bool AllowTurn(const CStateManager& mgr) const;
  void HandlePathFindComponentDeleting(CStateManager& mgr);
  const bool AllowCollisionAvoidance(const CStateManager& mgr) const;
  bool IsWithinDesiredDistance(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasPath(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasNoSearch(CStateManager& mgr, const CFSMProperties& properties) const;
  bool FSMPathSearchSucceeded(CStateManager& mgr, const CFSMProperties& properties) const;
  bool FSMPathSearchSucceeded() const;
  bool FSMPathSearchFailed(CStateManager& mgr, const CFSMProperties& properties) const;
  bool FSMPathSearchFailed() const;
  bool ShouldJump(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldJump(const CStateManager& mgr) const;
  bool ShouldUsePathFind(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldUsePathFind() const;
  bool ShouldUsePointSearch(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldUsePointSearch() const;
  bool ShouldWait(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldWait(const CStateManager& mgr) const;
  bool ShouldClearObstruction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldClearObstruction(const CStateManager& mgr) const;
  bool ShouldChangeMovementContext(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldChangeMovementContext(const CStateManager& mgr) const;
  bool MovingAtMaxSpeed(CStateManager& mgr, const CFSMProperties& properties) const;
  bool MovingAtMaxSpeed(const CStateManager& mgr) const;
  bool IsUsingLocomotionMode(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldLedgeAssist(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldLedgeAssist() const;
  bool IsBehaviorActive(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsSteppingUp(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsFloating(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsMoving(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsUsingNavLogic(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsUsingNavLogic(const CDataEnumValue& name) const;
  bool HasNavLogic(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasNavLogic(const CDataEnumValue& name) const;
  bool AllowActiveTurns(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldActiveTurn(CStateManager& mgr, const CFSMProperties& properties) const;
  bool AllowSkidTurns(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldSkidTurn(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsApproachingDestination(CStateManager& mgr, const CFSMProperties& properties) const;
  void SetTargetingModuleTargetAsNavTarget(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void TryPathSearch(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void SetDesiredDistance(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void SetShouldAdjustPath(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void CheckForLedgeAssist(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void CheckForLedgeAssist(const CStateManager& mgr, const float dt);
  void CheckForLedgeAssistAlongPath(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void RestoreDefaultDesiredDistance(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void OverrideMaxSpeed(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void RestoreDefaultMaxSpeed(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void UseNavLogic(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void UseNavLogic(CStateManager& mgr, const CDataEnumValue& name);
  void CalculateSkidTurn(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void CalculateSkidTurn(CStateManager& mgr);
  void ForwardLocomotion(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void DirectionalLocomotion(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                             const float dt);
  void JumpToNextPathPoint(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                           const float dt);
  void ClearObstruction(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void LedgeAssist(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void LoopingForward(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void LoopingDirectional(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void SlowToStop(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void ActiveTurn(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void SkidTurn(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void ForwardLocomotionApproach(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                 const float dt);
  void DirectionalLocomotionInto(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                 const float dt);
  void DirectionalLocomotionOutOf(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                  const float dt);
  void NavigateToTarget(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void RestoreDefaultDirectionalLocoTurnToFaceTargetTreshold();
  ICreatureNavigationLogic* CurrentNavLogic() const;
  EPathSearchResult TryPathSearchInternal(CStateManager& mgr, const EAITaskScheduling scheduling,
                                          const EAITaskType type, rstl::optional_object< CAITaskRequest >& request);
  CPathFindPointSearch::EResult RunPointPathSearch(CStateManager& mgr);
  void OverrideAdjustPathFunctor(CStateManager& mgr, const TFunctorR< void, void* const >& callback);
  void RestoreAdjustPathFunctor(CStateManager& mgr);
  float CalculateTurnAnimScaling(const CStateManager& mgr, const int anim,
                                 const NCreaturePasDefs::EAnimationState state) const;
  float CalculateAnimSpeedScaling(const CStateManager& mgr, const int anim) const;
  void CalculateApproachAnimScaling(const CStateManager& mgr, const int anim, float& scale, float& rotationScale) const;
  void ForwardLocomotion_External(const EFSMStateMsg msg);
  void DirectionalLocomotion_Internal(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                      const float dt);
  void UpdateDirectionalLocomotionAnimationPlaybackParms(CStateManager& mgr, CAnimPlaybackParms& parms);
  const rstl::optional_object< CVector3f > GetDesiredFaceDir(const CStateManager& mgr, const float dt) const;
  const CRelAngle GetTurnThreshold(const CStateManager& mgr) const;
  TUniqueId GetOrientationTarget(const CStateManager& mgr) const;
  float GetDistanceToTargetPositionSquared() const;
  void OverrideFinalPointPosition(CStateManager& mgr, const CVector3f& position);
  void TryPathSearchFromFSM(CStateManager& mgr);
  void SetExternalPathOver(CStateManager& mgr, const bool over);
  EPathSearchResult RunPathSearch(CStateManager& mgr);
  float GetMaxSpeed(const CStateManager& mgr) const;
  bool TargetAreaCheck(CStateManager& mgr) const;
  void UpdateLocomotionStateOverrideFunctor(CStateManager& mgr, const EFSMStateMsg msg);
  CAnimCtrlState_Locomotion::ELocoState CallLocomotionStateOverrideFunctor(const CStateManager& mgr) const;
  int GetLedgeAssistStepUpHeight() const;
  void ConnectCustomSteeringUpdate(const TCustomSteeringUpdate& callback);
  void ConnectTargetAreaCheck(const TTargetAreaCheckCallback& callback);
  bool ShouldSkidReverse(CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< ISlot > mPathFindDeletingConnection;
  TUniqueId mAnimationControllerId;
  TUniqueId x8c_;
  TUniqueId mSteeringId;
  TUniqueId mPathFindId;
  TUniqueId mPhysicsId;
  TUniqueId mTurnBehaviorId;
  rstl::vector< rstl::rc_ptr< ICreatureNavigationLogic > > mLogics;
  int mLogic;
  rstl::vector< TFunctorR< const bool, CStateManager& > > mTargetAreaChecks;
  CPathFindNavigation mNavigation;
  rstl::optional_object< CVector3f > mTargetPosition;
  rstl::optional_object< CVector3f > mFacePosition;
  TUniqueId mDestinationEntityId;
  CRelAngle mDirectionalLocoTurnToFaceTargetThreshold;
  CVector3f mMoveDirection;
  CVector3f mMoveFacing;
  float mMoveSpeed;
  float mLastMoveSpeed;
  rstl::optional_object< float > mMaxSpeedOverride;
  rstl::optional_object< NCreaturePasDefs::ELocomotionAnimation > mMaxSpeedAnimationOverride;
  float mDesiredDistance;
  float mDirectionalAnimationTime;
  CVector3f mTurnDirection;
  int mLastActiveFrame;
  float mTimeSinceDirectionalLocomotion;
  float mSkidTurnDistance;
  float mSlowDownTime;
  float mSlowDownDistance;
  int mLastPathFindFrame;
  int mPathSearchResult;
  int mPointSearchResult;
  rstl::optional_object< CAITaskRequest > mPathRequest;
  rstl::optional_object< CAITaskRequest > mScriptedPathRequest;
  int x2ec_;
  bool mHasGroundAnimations;
  bool mHasAirAnimations;
  bool mSupportsDirectionalLocomotion;
  bool mActive;
  bool x2f4_;
  bool x2f5_;
  bool mSlowingToStop;
  bool x2f7_;
  bool mSearched;
  bool mDeactivateSoon;
  bool mShouldAdjustPath;
  bool mExternalPathOver;
  TCustomSteeringUpdate mCustomSteeringUpdate;
  TOverrideLocomotionCallback mOverrideLocomotion;
};
CHECK_SIZEOF(CCreatureNavigateBehaviorGOC, 0x340);
