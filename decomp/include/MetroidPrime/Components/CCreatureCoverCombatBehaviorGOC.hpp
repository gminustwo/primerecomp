#pragma once

#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCover.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;

namespace NResetObject {
class SResetContext;
}

namespace NCover {
struct SScoredCoverPoint;
}

enum ELdrCoverType : int;
class CAIPostOwnerGOC;
class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CCoverPointGOC;
class CCreatureChangePostureBehaviorGOC;
class CCreatureDeployActionBehaviorGOC;
class CCreatureMovementGOC;
class CCreatureNavigateBehaviorGOC;
class CCreatureTargetingGOC;
class CCreatureTurnBehaviorGOC;
class CDynamicActorCollisionGOC;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CLineOfSightGOC;
class CPathFindGOC;
class CSteeringGOC;
class CVector3f;

class CCreatureCoverCombatBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureCoverCombatBehaviorGOC);

  CCreatureCoverCombatBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureCoverCombatBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DisableCoverCombatBehavior(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableCoverCombatBehavior(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  struct SEntryMethod {
    int mMethod;
    float mDistance;
  }; // 2 walks in from the side, 3 dives in from where it stands

  inline CSteeringGOC& Steering(const CStateManager& mgr) const {
    return *const_cast< CSteeringGOC* >(GetSteeringComponent(mgr));
  }

  inline CAIPostOwnerGOC& PostOwner(const CStateManager& mgr) const {
    return *const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr));
  }

  inline CCreatureNavigateBehaviorGOC& NavigateBehavior(const CStateManager& mgr) const {
    return *const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
  }

  inline CCreatureTurnBehaviorGOC& TurnBehavior(const CStateManager& mgr) const {
    return *const_cast< CCreatureTurnBehaviorGOC* >(GetTurnBehavior(mgr));
  }

  inline CCreatureMovementGOC& Movement(const CStateManager& mgr) const {
    return *const_cast< CCreatureMovementGOC* >(GetMovementComponent(mgr));
  }

  inline CCreatureTargetingGOC& Targeting(const CStateManager& mgr) const {
    return *const_cast< CCreatureTargetingGOC* >(GetTargetingComponent(mgr));
  }

  inline CCreatureChangePostureBehaviorGOC& PostureBehavior(const CStateManager& mgr) const {
    return *const_cast< CCreatureChangePostureBehaviorGOC* >(GetPostureBehavior(mgr));
  }

  inline CAnimationControllerProxy& AnimationProxy(const CStateManager& mgr) const {
    return *const_cast< CAnimationControllerProxy* >(GetAnimationControllerProxy(mgr));
  }

  inline CVector3f GetEntryPosition(const CCoverPointGOC& point, const CVector3f& direction) const;
  void Think(CStateManager& mgr, float dt);
  bool SetupRequiredComponents();
  void ConnectCreatureFunctors(CStateManager& mgr);
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  void ReleaseCoverPoint(CStateManager& mgr);
  void ReleaseCoverPoint(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CancelCoverSearchRequest(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void HandleDead(CStateManager& mgr);
  void HandleAssignedAIPostChanged(CStateManager& mgr, const TUniqueId id);
  bool IsEnabled(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldSpawnInCover(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasCoverPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasCoverPoint(const CStateManager& mgr) const;
  bool IsOnCoverPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsOnCoverPoint(const CStateManager& mgr) const;
  bool IsOnEntryMethodPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsOnEntryMethodPoint(CStateManager& mgr) const;
  bool ShouldSearchForNewCoverPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldAbandonCoverPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  void SpawnInCover(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SearchForCoverPoint(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInitialNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void TrySelectAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void RequestExit(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetupCoverEntry(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void EnterCover(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void ExitCover(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void CoverIdle(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void CoverCombat(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void OnCoverPoint(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  const CCoverPointGOC* GetCoverPoint(const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetNavigateBehavior(const CStateManager& mgr) const;
  CCoverPointGOC* DetermineBestCoverPoint(CStateManager& mgr);
  void ForceSelectCoverPoint(CStateManager& mgr, CCoverPointGOC& point);
  void DetermineCoverEntryMethod(CStateManager& mgr);
  bool IsCoverPointValidForAnyTarget(const CStateManager& mgr, const CCoverPointGOC& point,
                                     const NActorTargeting::TPossibleTargets& targets) const;
  CTransform4f GetFiringTransform(const CCoverPointGOC& point) const;
  CTransform4f GetFiringTransform(const CStateManager& mgr) const;
  void PrioritizeCoverPoint(const CStateManager& mgr, NCover::SScoredCoverPoint& point) const;
  const CPathFindGOC* GetPathfindingComponent(const CStateManager& mgr) const;
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  CTransform4f GetSelfFiringFromTransform_LoS(const CCoverPointGOC& point, const CVector3f& target) const;
  CTransform4f GetSelfFiringFromTransform_LoS(const CStateManager& mgr, const CVector3f& target) const;
  const CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  const CCreatureChangePostureBehaviorGOC* GetPostureBehavior(const CStateManager& mgr) const;
  ELdrCoverType GetCoverType(const CStateManager& mgr) const;
  const TUniqueId GetCoverPointId(const CStateManager& mgr) const;
  bool IsCoverPointValidForCurrentTarget(const CStateManager& mgr, const CCoverPointGOC& point,
                                         float minDistance) const;
  const bool CalculateHasLoSToTarget(const CStateManager& mgr, const TUniqueId id) const;
  const CLineOfSightGOC* GetLineOfSightGOC(const CStateManager& mgr) const;
  const rstl::optional_object< CVector3f > GetDesiredFaceDir(const CStateManager& mgr, const float dt) const;
  const CRelAngle GetTurnThreshold(const CStateManager& mgr) const;
  const CAIPostOwnerGOC* GetAIPostOwnerComponent(const CStateManager& mgr) const;
  int GetCoverEntryMethod() const;
  int GetCoverTypeAnimParam(const CStateManager& mgr) const;
  bool IsCoverPointValidForTarget(const CStateManager& mgr, const CCoverPointGOC& point, const CEntityGOC& target,
                                  float minDistance) const;
  const CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  const CCreatureDeployActionBehaviorGOC* GetDeployActionBehavior(const CStateManager& mgr) const;
  const CCreatureTurnBehaviorGOC* GetTurnBehavior(const CStateManager& mgr) const;
  const CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetMovementComponent(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< ISlot > mAIPostChangedConnection;
  TUniqueId mAnimationControllerId;
  TUniqueId mTargetingId;
  TUniqueId mDeployActionBehaviorId;
  TUniqueId mTurnBehaviorId;
  TUniqueId mNavigateBehaviorId;
  TUniqueId mSteeringId;
  TUniqueId mMovementId;
  TUniqueId mPathFindId;
  TUniqueId mPhysicsId;
  TUniqueId mAIPostOwnerId;
  TUniqueId mPostureBehaviorId;
  TUniqueId mLineOfSightId;
  rstl::auto_ptr< ICreatureActionSelector > mActionSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mActions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mCoverPointConditions;
  CIncludeExcludeCollisionFilter mLineOfSightFilter;
  rstl::optional_object< CAITaskRequest > mSearchRequest;
  float mTimeWithoutLineOfSight;
  float mTimeWithoutCover;
  rstl::vector< SEntryMethod > mEntryMethods;
  const SEntryMethod* mEntryMethod;
  CVector2f mEntryGridParameters;
  float mForcedTime;
  bool mEnabled;
  bool mInCoverCombat;
  bool mMoveToCoverPoint;
  bool mExitRequested;
};
CHECK_SIZEOF(CCreatureCoverCombatBehaviorGOC, 0x180);
