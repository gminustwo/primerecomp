#pragma once

#include "Kyoto/CSortedFunctor.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCommonFunctors.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CAnimUserNotify;
class CTransform4f;

namespace NCreature {
enum EPreferredVelocityPriority : int;
} // namespace NCreature

namespace NResetObject {
class SResetContext;
} // namespace NResetObject

class CAnimationControllerGOC;
class CCreatureMovementGOC;
class CDynamicActorCollisionGOC;
class CPathFindGOC;
class CTerrainAlignmentGOC;

class CSteeringGOC : public CGameObjectComponent {
public:
  // The names of the values and of these types are guesses.
  enum EFaceTargetMode { kFTM_None, kFTM_Rotate, kFTM_Snap, kFTM_TargetsFacing };
  typedef TFunctorR< const TUniqueId, const CStateManager& > TFaceTargetIdFunctor;
  typedef TFunctorR< const NCommonFunctors::EUpdateResult, CStateManager&, const float > TProcessSteeringHandler;
  typedef TFunctorR< const bool, const CStateManager& > TAllowTurnFunctor;
  typedef TFunctorR< const rstl::optional_object< CVector3f >, const CStateManager& > TPreferredVelocityFunctor;
  typedef TFunctorR< void, CStateManager&, const CVector3f&, const float > TSteeringFinishedFunctor;
  typedef TFunctorR< void, CStateManager&, const rstl::optional_object< float >& > TMaxSpeedChangedFunctor;
  typedef TFunctorR< void, const CStateManager&, const CEntityGOC&, float&, float& > TSeparationFunctor;

  COMPONENT_CASTS(CSteeringGOC);

  CSteeringGOC(SGOComponentInfo& info);
  ~CSteeringGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetTargetOffsetAngle(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterThink(CStateManager& mgr, float dt);

  void SetupRequiredComponents(const CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void UpdateSteering(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void SetFunctorsActive(CStateManager& mgr, bool active);
  void UpdateSteering(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetTurnSpeed(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void RestoreDefaultTurnSpeed(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void EnableRotateToFaceTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DisableRotateToFaceTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ClearSteeringCommands();
  void ClearMaxSpeed(CStateManager& mgr);
  void UpdateSteering(CStateManager& mgr, float dt);
  bool AllowTurnToFaceTarget(const CStateManager& mgr) const;
  void TurnToFaceTarget(const CStateManager& mgr);
  void TurnToFaceTargetsFacing(const CStateManager& mgr);
  void SnapToFaceTarget(CStateManager& mgr);
  void BlendSteeringCommands();
  CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  void AddSteeringCommand(const CVector3f& steering, const CVector3f& faceDirection, float weight);
  void AddSeparationSteeringCommand(const CVector3f& separation);
  inline const CVector3f& GetSteering() const { return mSteering; } // the name is a guess
  inline bool IsSteeringEnabled() const { return mSteeringEnabled; } // the same
  inline const CVector3f& GetSeparation() const { return mSeparation; } // the name is a guess
  void AvoidActors(const CStateManager& mgr, float weight, float range, float maxSpeed, TSeparationFunctor functor);
  CVector3f CalculateSeparationMovement(const CStateManager& mgr, float weight, float range, TSeparationFunctor functor);
  CVector3f CalculateSeparationMovement(const CStateManager& mgr, float weight, float range, const CEntityGOC& other,
                                        const CTransform4f& xf, float radius, TSeparationFunctor functor);
  CPathFindGOC* GetPathfindingComponent(const CStateManager& mgr) const;
  void SetFaceTargetMode(EFaceTargetMode mode);
  inline EFaceTargetMode GetFaceTargetMode() const { return mFaceTargetMode; } // the name is a guess
  TUniqueId GetFaceTargetId(const CStateManager& mgr) const;
  bool HasFaceTargetEntity(const CStateManager& mgr) const;
  void ConnectFaceTargetId(const TFaceTargetIdFunctor& functor);
  void ConnectOverrideFaceTargetId(const TFaceTargetIdFunctor& functor);
  void SetMaxSpeed(CStateManager& mgr, float speed);
  void ConnectMaxSpeedChanged(const TMaxSpeedChangedFunctor& functor);
  void ConnectAllowTurnToFaceTarget(const TAllowTurnFunctor& functor);
  void ConnectCollisionAvoidancePreferredVelocity(const TPreferredVelocityFunctor& functor,
                                                  NCreature::EPreferredVelocityPriority priority);
  rstl::optional_object< CVector3f > GetPreferredVelocity(const CStateManager& mgr) const;
  CTerrainAlignmentGOC* GetTerrainAlignmentComponent(const CStateManager& mgr) const;
  void SnapToFaceDirection(CStateManager& mgr, const CVector3f& direction);
  CDynamicActorCollisionGOC* GetPhysicsGOC(const CStateManager& mgr) const;
  CCreatureMovementGOC* GetMovementGOC(const CStateManager& mgr) const;
  void HandleRotateToFaceTarget(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleSnapToFaceTarget(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableSteering(CStateManager& mgr, const CAnimUserNotify& notify);
  void ConnectProcessSteeringHandler(const TProcessSteeringHandler& handler);
  void DisconnectProcessSteeringHandler(const TProcessSteeringHandler& handler);
  void ConnectSteeringFinished(const TSteeringFinishedFunctor& functor);

private:
  inline void ConnectPreUpdate(CStateManager& mgr);

  TFrameSignal::slot mAfterThinkSlot;
  rstl::single_ptr< ISlot > mPreUpdateConnection; // to the animation controller
  TUniqueId mPhysicsId;
  TUniqueId mAnimationControllerId;
  TUniqueId mMovementId;
  TUniqueId mPathFindId;
  TUniqueId mTerrainAlignmentId;
  rstl::optional_object< CVector3f > mUp;
  CVector3f mSteering;
  CVector3f mSeparation;
  CVector3f mFaceDirection;
  CRelAngle mTargetOffsetAngle;
  rstl::optional_object< float > mMaxSpeed;
  rstl::optional_object< float > mMinSpeed; // a guess
  float mTotalWeight;
  EFaceTargetMode mFaceTargetMode;
  bool mHasCommands;
  bool mSteeringEnabled;
  int mLastFrame;
  int xf4_;
  TFaceTargetIdFunctor mFaceTargetId;
  TFaceTargetIdFunctor mOverrideFaceTargetId;
  rstl::vector< TProcessSteeringHandler > mProcessSteeringHandlers;
  rstl::vector< TAllowTurnFunctor > mAllowTurnToFaceTarget;
  rstl::vector< CSortedFunctor< TPreferredVelocityFunctor > > mPreferredVelocities;
  rstl::vector< TSteeringFinishedFunctor > mSteeringFinished;
  rstl::vector< TMaxSpeedChangedFunctor > mMaxSpeedChanged;
};
CHECK_SIZEOF(CSteeringGOC, 0x1c0);
