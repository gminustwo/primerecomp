#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTerrainAlignment.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/NCreature.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrMovementContextActionPayload;
class CAnimUserNotify;
class CFSMProperties;
class CQuaternion;
class CFiniteStateMachineInstance;

namespace NCreature {
enum EGrappledState : int;
}

class CAnimationControllerGOC;
class CDynamicActorCollisionGOC;
class CPathFindGOC;
class CPhysicsObject;
class CTransform4f;
class CVector3f;

class CCreatureMovementGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureMovementGOC);

  CCreatureMovementGOC(SGOComponentInfo& info);
  ~CCreatureMovementGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_RequestChangeMovementContext(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrMovementContextActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Teleport(CStateManager& mgr, const CScriptMsg& msg);

  bool IsGravityEnabled(const CStateManager& mgr) const;
  CVector3f GetMovementDirectionVectorWR(const CStateManager& mgr) const;

  void BeforeThink(CStateManager& mgr, float dt);

  void SetGravityEnabled(CStateManager& mgr, bool enabled);
  void SetGravity(CStateManager& mgr, float gravity);
  void ResetGravityAndMovementMode(CStateManager& mgr);
  void SetMovementContext(CStateManager& mgr, NActorMovement::EContext context);
  void Teleport(CStateManager& mgr, const CTransform4f& xf, CPhysicsObject::ERetainPrevious retain);
  void TransferAnimationVelocityToPhysics(CStateManager& mgr, float dt);
  void Stop(CStateManager& mgr);
  CVector3f GetVelocityWR(const CStateManager& mgr) const;
  void SetVelocityWR(CStateManager& mgr, const CVector3f& velocity);
  void MoveToWR(CStateManager& mgr, const CVector3f& position);

  // The game inlines these; the names are guesses.
  inline void SetSteeringDirection(const rstl::optional_object< CVector3f >& direction) {
    mSteeringDirection = direction;
  }
  inline const rstl::optional_object< CVector3f >& GetSteeringDirection() const { return mSteeringDirection; }
  inline NActorMovement::EContext GetMovementContext() const { return mMovementContext; }
  inline int GetRequestedMovementContext() const { return mRequestedMovementContext; }
  inline int GetMovementDirection() const { return mMovementDirection; }
  inline bool UsesWorldUp() const { return xc0_ == 1; }
  inline void SetUsesWorldUp(bool value) { xc0_ = value; }
  enum ERotateDirection { kRD_Toward, kRD_Away }; // the names of the values are guesses

  inline void StopRiding(); // the game inlines it; the name is a guess, as is the next

  inline CPhysicsObject* PhysicsOf(CStateManager& mgr) const;

  typedef TFunctorR< void, CStateManager&, CCreatureMovementGOC&, NActorMovement::EContext >
      TMovementContextChangedCallback;

  typedef TFunctorR< void, CStateManager&, const CVector3f& > TAnimationFacingDirectionChangedCallback;

  typedef TFunctorR< void, CStateManager&, CVector3f& > TConstrainMotionCallback;
  bool CacheRequiredComponentIds();
  void CacheOptionalComponentIds();
  void PhysicsMovementTypeChanged(CStateManager& mgr, CDynamicActorCollisionGOC& physics);
  void SnapToGround(CStateManager& mgr);
  void ConnectCreatureFunctors(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void PostPhysicsUpdate(CStateManager& mgr, CDynamicActorCollisionGOC& physicsComponent, const float dt);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void RequestChangeMovementContext(CStateManager& mgr, const NActorMovement::EContext context);
  void RequestChangeMovementContext(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void RotateOR(CStateManager& mgr, const CQuaternion& rotation);
  void MoveOR(CStateManager& mgr, const CVector3f& move);
  bool IsSideStepping(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsMovementDirectionForwards(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsMovingAwayFromCamera(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsMovingAwayFromCamera(const CStateManager& mgr) const;
  bool IsPhysicsMoving(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsPhysicsMoving(const CStateManager& mgr) const;
  bool IsCurrentMovementContext(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsGravityEnabled(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasRequestedMovementContext(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsMovementDirectionLeft(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsMovementDirectionRight(CStateManager& mgr, const CFSMProperties& properties) const;
  void FlipMovementDirection(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void FlipMovementDirection(CStateManager& mgr);
  void Stop(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void EnableGravity(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void EnableGravity(CStateManager& mgr, const bool enabled);
  void SetMovementContext(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void RotateTowardTarget(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void RotateAwayFromTarget(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void RestoreFlightForFlyers(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void TransferAnimationVelocityToPhysics(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ConnectMovementContextChanged(const TMovementContextChangedCallback& callback);
  void ConnectAnimationFacingDirectionChanged(const TAnimationFacingDirectionChangedCallback& callback);
  void ConnectConstrainMotion(const TConstrainMotionCallback& callback);
  void ConnectCustomMoveContext(const TFunctorR< const NActorMovement::EContext >& callback);
  void SplineMovementDirectionChanged(CStateManager& mgr, const CVector3f& direction);
  void NotifyAnimationFacingDirectionChanged(CStateManager& mgr);
  void NotifyMovementContextChanged(CStateManager& mgr);
  void NotifyLanded(CStateManager& mgr);
  void RotateTargetRelative(CStateManager& mgr, const CFSMProperties& properties, const float dt,
                            const ERotateDirection direction);
  void SetMovementDirectionOR(CStateManager& mgr, const NActorMovement::EDirection direction);
  CVector3f GetDirectionVectorWR(const CStateManager& mgr, const NActorMovement::EDirection direction) const;
  const CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  CVector3f GetHorizontalDirectionVectorWR(const CStateManager& mgr, const NActorMovement::EDirection direction) const;
  void MoveInCurrentDirection(CStateManager& mgr, const float speed, const float dt);
  void MoveWR(CStateManager& mgr, const CVector3f& direction, const float speed, const float dt);
  void MoveWR(CStateManager& mgr, const CVector3f& move);
  void MoveHorizontallyInCurrentDirection(CStateManager& mgr, const float speed, const float dt);
  void ConstrainedMoveWR(CStateManager& mgr, const CVector3f& move);
  float GetGravity(CStateManager& mgr) const;
  NActorMovement::EContext DetectMovementContext() const;
  CVector3f GetVelocityOR(const CStateManager& mgr) const;
  CVector3f FindGroundPosition(CStateManager& mgr, const CVector3f& position);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  CVector3f GetAnimationFacingDirectionWR(const CStateManager& mgr) const;
  void CreateTerrainAlignment();
  void FindPlatformToRide(CStateManager& mgr);
  void OnGrappleStateChanged(CStateManager& mgr, const NCreature::EGrappledState state);
  void OnGrappleReleased(CStateManager& mgr, const TUniqueId& id);
  const CPathFindGOC* GetPathFindGOC(const CStateManager& mgr) const;
  void HandleLanding(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleTakeoff(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleFlipMovementDirection(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleStop(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleGravity(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleRidePlatform(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleSetMovementContextToRequested(CStateManager& mgr, const CAnimUserNotify& notify);

private:
  TFrameSignal::slot mBeforeThinkSlot;
  rstl::single_ptr< ISlot > mPostUpdateConnection;
  TUniqueId mPhysicsId;
  TUniqueId mAnimationControllerId;
  TUniqueId mPathFindId;
  NActorMovement::EContext mMovementContext;
  TFunctorR< const NActorMovement::EContext > mCustomMoveContext;
  int mRequestedMovementContext;
  int mMovementDirection;
  int xc0_;
  rstl::optional_object< CVector3f > mSteeringDirection;
  rstl::single_ptr< ISlot > mMovementTypeConnection;
  rstl::vector< TMovementContextChangedCallback > mMovementContextChanged;
  rstl::vector< TAnimationFacingDirectionChangedCallback > mFacingDirectionChanged;
  rstl::vector< TConstrainMotionCallback > mConstrainMotion;
  CTransform4f mInitialTransform;
  rstl::single_ptr< CTerrainAlignment > mTerrainAlignment;
  rstl::rc_ptr< ICollisionFilter > mGroundFilter;
  TPhysicsObjectId mPlatformId;
  bool mShouldRidePlatform;
  bool mRidesPlatform;
  char x15e_[0x22];
};
CHECK_SIZEOF(CCreatureMovementGOC, 0x180);
