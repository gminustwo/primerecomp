#include "MetroidPrime/Components/CCreatureWanderBehaviorGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CWanderPointGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreatureObstruction.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureWanderBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWanderPoint.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

static inline const CEntityGOC* FindEntity(const CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}
static const NScriptMsg::EScriptLink skSL_WanderPoint = {0x9bde613f}; // guess
static const float skTimeToForgetUnreachable = 60.f;
static const float skTimeToRebuildList = 5.f;

template < typename T >
static inline rstl::ncrc_ptr< T > Shared(rstl::auto_ptr< T > made) {
  return rstl::ncrc_ptr< T >(made.owns() ? made.release() : nullptr);
}

COMPONENT_CASTS_SOURCE(CCreatureWanderBehaviorGOC, 0x24eb1a32)

COMPONENT_TYPE_SOURCE(CCreatureWanderBehaviorGOC, 0x24eb1a32)

void CCreatureWanderBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CCreatureWanderBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureWanderBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAIPostChangedConnection.reset(nullptr);
}

CCreatureWanderBehaviorGOC::CCreatureWanderBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mNavigateBehaviorId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mTurnBehaviorId(kInvalidUniqueId)
, mAIPostOwnerId(kInvalidUniqueId)
, mCreatureBaseId(kInvalidUniqueId)
, mPointTimer(0.f)
, mRebuildTimer(0.f)
, mUnreachableTimer(0.f)
, mEnabled(Properties< SLdrCreatureWanderBehavior >().x40_)
, mListRebuilt(false)
, mReachedPoint(false)
, mWandering(false) {
  const SLdrCreatureWanderBehavior& properties = Properties< SLdrCreatureWanderBehavior >();
  mScoringCriteria.reserve(properties.x8_.size());
  for (const rstl::rc_ptr< SLdrIAIPostScoringCriterion >& criterion : properties.x8_) {
    mScoringCriteria.push_back(Shared(IAIPostScoringCriterion::BuildFromScriptData(criterion)));
  }
}

CCreatureWanderBehaviorGOC::~CCreatureWanderBehaviorGOC() {}

void CCreatureWanderBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CacheRequiredComponents()) {
    ConnectFunctors(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  for (const rstl::ncrc_ptr< IAIPostScoringCriterion >& criterion : mScoringCriteria) {
    if (criterion.get() != nullptr) {
      criterion->Configure(mgr, *EntityGOC());
    }
  }
}

bool CCreatureWanderBehaviorGOC::CacheRequiredComponents() {
  mNavigateBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mTurnBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTurnBehavior));
  mAIPostOwnerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AIPostOwner));
  mCreatureBaseId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureBase));
  return mNavigateBehaviorId != kInvalidUniqueId && mTargetingId != kInvalidUniqueId &&
         mTurnBehaviorId != kInvalidUniqueId && mAIPostOwnerId != kInvalidUniqueId &&
         mCreatureBaseId != kInvalidUniqueId;
}

void CCreatureWanderBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureWanderBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureWanderBehaviorGOC::Reset});
  }
  const_cast< CCreatureTargetingGOC* >(GetCreatureTargetingGOC(mgr))
      ->ConnectOnTargetChanged({this, &CCreatureWanderBehaviorGOC::HandleOnPointChanged});
  mAIPostChangedConnection = const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerGOC(mgr))
                                 ->ConnectAIPostChanged({this, &CCreatureWanderBehaviorGOC::HandleOnPointChanged});
}

NGeneration::EResetResult CCreatureWanderBehaviorGOC::ResetForGeneration(CStateManager& mgr,
                                                                         const NGeneration::SGenerateOptions& options) {
  if (CacheRequiredComponents()) {
    for (const rstl::ncrc_ptr< IAIPostScoringCriterion >& criterion : mScoringCriteria) {
      if (criterion.get() != nullptr) {
        criterion->Configure(mgr, *EntityGOC());
      }
    }
    Reset(mgr, NResetObject::SResetContext(0));
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

void CCreatureWanderBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mPointTimer = 0.f;
  mRebuildTimer = 0.f;
  mUnreachableTimer = 0.f;
  mUnreachablePoints.clear();
  mEnabled = Properties< SLdrCreatureWanderBehavior >().x40_;
  mReachedPoint = false;
  mWandering = false;
}

void CCreatureWanderBehaviorGOC::Wander(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                        float dt) {
  switch (msg) {
  case kFSM_Activate: {
    mWandering = true;
    CCreatureTurnBehaviorGOC* const turn = const_cast< CCreatureTurnBehaviorGOC* >(GetCreatureTurnBehaviorGOC(mgr));
    turn->PushGetDesiredFaceDirOverrideFunctor({this, &CCreatureWanderBehaviorGOC::GetDesiredFaceDir});
    turn->PushGetTurnThresholdOverrideFunctor({this, &CCreatureWanderBehaviorGOC::GetTurnThreshold});
    CCreatureNavigateBehaviorGOC* const navigation =
        const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr));
    navigation->SetDesiredDistance(Properties< SLdrCreatureWanderBehavior >().x38_);
    navigation->OverrideMaxSpeed(
        mgr, NCreaturePasDefs::ELocomotionAnimation(Properties< SLdrCreatureWanderBehavior >().mLocomotionAnimation));
    break;
  }
  case kFSM_Update:
    if (GetAIPostOwnerGOC(mgr)->OwnsPost()) {
      bool done = true;
      if (GetCreatureNavigateBehaviorGOC(mgr)->GetTargetPosition().valid()) {
        done = false;
        if (ReachedPoint(mgr)) {
          if (!mReachedPoint) {
            NotifyReachedPoint(mgr);
            mReachedPoint = true;
            InitializePointTimer(mgr);
          }
          UpdatePointTimer(dt);
          done = !IsBusyAtPoint();
        }
      }
      if (done) {
        ReleasePost(mgr);
      }
    }
    if (!mUnreachablePoints.empty()) {
      mUnreachableTimer += dt;
      if (mUnreachableTimer >= skTimeToForgetUnreachable) {
        mUnreachablePoints.clear();
        mUnreachableTimer = 0.f;
      }
    }
    break;
  case kFSM_Deactivate: {
    ReleasePost(mgr);
    mWandering = false;
    CCreatureTurnBehaviorGOC* const turn = const_cast< CCreatureTurnBehaviorGOC* >(GetCreatureTurnBehaviorGOC(mgr));
    turn->PopGetDesiredFaceDirOverrideFunctor({this, &CCreatureWanderBehaviorGOC::GetDesiredFaceDir});
    turn->PopGetTurnThresholdOverrideFunctor({this, &CCreatureWanderBehaviorGOC::GetTurnThreshold});
    CCreatureNavigateBehaviorGOC* const navigation =
        const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr));
    navigation->SetDesiredDistance(0.f);
    navigation->RestoreDefaultMaxSpeed(mgr);
    break;
  }
  }
}

const rstl::optional_object< CVector3f > CCreatureWanderBehaviorGOC::GetDesiredFaceDir(const CStateManager& mgr,
                                                                                       const float dt) const {
  const TUniqueId id = GetAIPostOwnerGOC(mgr)->GetOwnedAIPostId();
  if (id != kInvalidUniqueId) {
    if (const CEntityGOC* const point = FindEntity(mgr, id)) {
      const CTransform4f& xf = point->Placement().mTransform;
      return CVector3f(xf.Get(0, 2), 0.f, xf.Get(2, 2)).AsNormalizedOrZero();
    }
  }
  return rstl::optional_object< CVector3f >();
}

const CRelAngle CCreatureWanderBehaviorGOC::GetTurnThreshold(const CStateManager& mgr) const {
  return CRelAngle::FromDegrees(Properties< SLdrCreatureWanderBehavior >().x3c_);
}

const CAIPostOwnerGOC* CCreatureWanderBehaviorGOC::GetAIPostOwnerGOC(const CStateManager& mgr) const {
  return CAIPostOwnerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAIPostOwnerId));
}

const CCreatureNavigateBehaviorGOC*
CCreatureWanderBehaviorGOC::GetCreatureNavigateBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

bool CCreatureWanderBehaviorGOC::ReachedPoint(const CStateManager& mgr) const {
  const rstl::optional_object< CVector3f >& target = GetCreatureNavigateBehaviorGOC(mgr)->GetTargetPosition();
  if (!target.valid()) {
    return false;
  }
  const SLdrCreatureWanderBehavior& properties = Properties< SLdrCreatureWanderBehavior >();
  CVector3f delta = *target - EntityGOC()->Placement().mTranslation;
  if (properties.x41_) {
    // Only the distance along the ground counts.
    const CTransform4f& xf = EntityGOC()->Placement().mTransform;
    const CVector3f up(xf.Get(0, 1), xf.Get(1, 1), xf.Get(2, 1));
    delta = delta - up * CVector3f::Dot(delta, up);
  }
  return delta.MagSquared() <= properties.x38_ * properties.x38_;
}

void CCreatureWanderBehaviorGOC::NotifyReachedPoint(CStateManager& mgr) {
  const CGameObjectComponent* const post =
      mgr.GetObjectManager().GetComponentById(GetAIPostOwnerGOC(mgr)->GetOwnedAIPostId());
  const TUniqueId id = post != nullptr ? post->GetEntityUniqueId() : kInvalidUniqueId;
  for (const TFunctorR< void, CStateManager&, const TUniqueId& >& callback : mArrivedAtWanderLocation) {
    callback(mgr, id);
  }
}

void CCreatureWanderBehaviorGOC::InitializePointTimer(CStateManager& mgr) {
  if (const CWanderPointGOC* const point = CWanderPointGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(GetAIPostOwnerGOC(mgr)->GetOwnedAIPostId()))) {
    mPointTimer = point->RecalculateUsageTime(mgr);
  }
}

void CCreatureWanderBehaviorGOC::UpdatePointTimer(float dt) {
  if (mPointTimer > 0.f) {
    mPointTimer -= dt;
  }
}

bool CCreatureWanderBehaviorGOC::IsBusyAtPoint() const {
  return mPointTimer > 0.f;
}

void CCreatureWanderBehaviorGOC::ReleasePost(CStateManager& mgr) {
  const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerGOC(mgr))->ReleasePost(mgr);
  const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr))->ClearFacePosition();
}

void CCreatureWanderBehaviorGOC::RebuildPotentialWanderPointsList(CStateManager& mgr) {
  mPotentialPoints.clear();
  TGameObjectIterator< TWanderPointList > it(
      mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_WanderPoints));
  while (CWanderPointGOC* const point = it.Next()) {
    if (!point->IsReallyActive() || point->GetUniqueId() == GetAIPostOwnerGOC(mgr)->GetPreviousOwnedAIPostId() ||
        PointIsUnreachable(point->GetUniqueId())) {
      continue;
    }
    const float range = Properties< SLdrCreatureWanderBehavior >().x30_;
    if ((point->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation).MagSquared() >
        range * range) {
      continue;
    }
    if (point->GetProperties()->mFactionFlags.mFactions.AnyMatchingSetBits(
            NFaction::GetFactions(mgr.GetObjectManager(), *EntityGOC()))) {
      mPotentialPoints.push_back(SScoredWanderPoint(*point));
    }
  }
  FindLinkedActiveWanderPoints(mgr.GetObjectManager(), mLinkedWanderPoints);
  for (SScoredWanderPoint& point : mPotentialPoints) {
    ScorePotentialPoint(mgr, point);
  }
  rstl::sort(mPotentialPoints.begin(), mPotentialPoints.end());
}

bool CCreatureWanderBehaviorGOC::PointIsUnreachable(const TUniqueId id) const {
  for (const TUniqueId unreachable : mUnreachablePoints) {
    if (unreachable == id) {
      return true;
    }
  }
  return false;
}

void CCreatureWanderBehaviorGOC::FindLinkedActiveWanderPoints(const CStateManagerObject& objects,
                                                              rstl::vector< TUniqueId >& points) const {
  FindLinkedComponents_if(objects, skSL_WanderPoint, EComponentInterfaceType(0xe5f0b0fd),
                          NEntityUtils::CIsActiveEntityPredicate(), points);
}

void CCreatureWanderBehaviorGOC::ScorePotentialPoint(CStateManager& mgr, SScoredWanderPoint& point) {
  for (const rstl::ncrc_ptr< IAIPostScoringCriterion >& criterion : mScoringCriteria) {
    if (criterion.get() != nullptr) {
      point.mScore += criterion->CalculateScore(mgr, *point.mPoint);
    }
  }
}

bool CCreatureWanderBehaviorGOC::TryToClaimWanderPoint(CStateManager& mgr, CWanderPointGOC& point) {
  if (PathToPointIsObstructed(mgr, point.GetUniqueId())) {
    return false;
  }
  return const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerGOC(mgr))->TryReservePost(mgr, point);
}

bool CCreatureWanderBehaviorGOC::PathToPointIsObstructed(const CStateManager& mgr, const TUniqueId id) const {
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  const float radius = GetCreatureBaseGOC(mgr)->GetCollisionRadius();
  if (const CEntityGOC* const point = FindEntity(mgr, id)) {
    NCreatureObstruction::SObstructedPathQueryOptions options(position, point->Placement().mTranslation, radius);
    options.mFactions = NFaction::AllFactions(mgr);
    options.mIgnored.push_back(EntityGOC()->GetUniqueId());
    return NCreatureObstruction::IsPathObstructed(mgr, options);
  }
  return false;
}

void CCreatureWanderBehaviorGOC::ConnectArrivedAtWanderLocation(const TArrivedAtWanderLocationCallback& callback) {
  rstl::reserve_more(mArrivedAtWanderLocation, 1);
  mArrivedAtWanderLocation.push_back(callback);
}

void CCreatureWanderBehaviorGOC::ConnectDepartedWanderLocation(const TDepartedWanderLocationCallback& callback) {
  rstl::reserve_more(mDepartedWanderLocation, 1);
  mDepartedWanderLocation.push_back(callback);
}

const CCreatureTargetingGOC* CCreatureWanderBehaviorGOC::GetCreatureTargetingGOC(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

const CCreatureTurnBehaviorGOC* CCreatureWanderBehaviorGOC::GetCreatureTurnBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureTurnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTurnBehaviorId));
}

const CCreatureBaseGOC* CCreatureWanderBehaviorGOC::GetCreatureBaseGOC(const CStateManager& mgr) const {
  return CCreatureBaseGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureBaseId));
}

void CCreatureWanderBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Wander_HasPoint"), {this, &CCreatureWanderBehaviorGOC::HasWanderPoint}},
      {FSM_NAME("Wander_CanSeekPoint"), {this, &CCreatureWanderBehaviorGOC::CanSeekWanderPoint}},
      {FSM_NAME("Wander_IsEnabled"), {this, &CCreatureWanderBehaviorGOC::IsEnabled}},
      {FSM_NAME("Wander_CanWander"), {this, &CCreatureWanderBehaviorGOC::CanWander}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Wander_SelectPoint"), {this, &CCreatureWanderBehaviorGOC::SelectPoint}},
      {FSM_NAME("Wander_SetPointForNavigation"), {this, &CCreatureWanderBehaviorGOC::SetPointForNavigation}},
      {FSM_NAME("Wander_ReleaseLostPoint"), {this, &CCreatureWanderBehaviorGOC::ReleaseLostPoint}},
      {FSM_NAME("Wander_UpdateCanWander"), {this, &CCreatureWanderBehaviorGOC::UpdateCanWander}},
      {FSM_NAME("Wander_NotifyHeadingForNextPoint"), {this, &CCreatureWanderBehaviorGOC::NotifyHeadingForNextPoint}},
      {FSM_NAME("Wander_MarkAsUnreachable"), {this, &CCreatureWanderBehaviorGOC::MarkAsUnreachable}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("Wander"), {this, &CCreatureWanderBehaviorGOC::Wander}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureWanderBehaviorGOC::HandleOnPointChanged(CStateManager& mgr, const TUniqueId id) {
  if (mWandering) {
    if (Properties< SLdrCreatureWanderBehavior >().x42_) {
      CCreatureNavigateBehaviorGOC* const navigation =
          const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr));
      navigation->SetLocomotionMode(mgr, CPathFindNavigation::ELocomotionMode(1));
      navigation->SetOrientationTarget(id);
    }
    mPointTimer = 0.f;
    mReachedPoint = false;
  }
}

bool CCreatureWanderBehaviorGOC::HasWanderPoint(CStateManager& mgr, const CFSMProperties& properties) const {
  return GetAIPostOwnerGOC(mgr)->OwnsPost();
}

bool CCreatureWanderBehaviorGOC::CanSeekWanderPoint(CStateManager& mgr, const CFSMProperties& properties) const {
  return !GetAIPostOwnerGOC(mgr)->OwnsPost() || !IsBusyAtPoint();
}

bool CCreatureWanderBehaviorGOC::IsEnabled(CStateManager& mgr, const CFSMProperties& properties) const {
  return mEnabled;
}

bool CCreatureWanderBehaviorGOC::CanWander(CStateManager& mgr, const CFSMProperties& properties) const {
  return !mPotentialPoints.empty();
}

void CCreatureWanderBehaviorGOC::SelectPoint(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (!mListRebuilt) {
    RebuildPotentialWanderPointsList(mgr);
  }
  mListRebuilt = false;
  for (SScoredWanderPoint& point : mPotentialPoints) {
    if (TryToClaimWanderPoint(mgr, *point.mPoint)) {
      const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr))
          ->SetFacePosition(point.mPoint->EntityGOC()->Placement().mTranslation);
      return;
    }
  }
  const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr))->ClearFacePosition();
  mPotentialPoints.clear();
}

void CCreatureWanderBehaviorGOC::SetPointForNavigation(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  CVector3f position(0.f, 0.f, 0.f);
  if (GetAIPostOwnerGOC(mgr)->OwnsPost()) {
    if (const CEntityGOC* const point = FindEntity(mgr, GetAIPostOwnerGOC(mgr)->GetOwnedAIPostId())) {
      position = point->Placement().mTranslation;
    }
    const SLdrCreatureWanderBehavior& data = Properties< SLdrCreatureWanderBehavior >();
    CCreatureNavigateBehaviorGOC* const navigation =
        const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr));
    navigation->SetTargetPosition(position);
    navigation->SetDesiredDistance(data.x38_);
    navigation->OverrideMaxSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(data.mLocomotionAnimation));
    if (data.x42_) {
      navigation->SetLocomotionMode(mgr, CPathFindNavigation::ELocomotionMode(1));
      navigation->SetOrientationTarget(GetCreatureTargetingGOC(mgr)->GetTargetId());
    }
  }
}

void CCreatureWanderBehaviorGOC::ReleaseLostPoint(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const IAIPostGOC* const post = GetAIPostOwnerGOC(mgr)->GetOwnedAIPost(mgr)) {
    if (!post->IsReservedBy(GetEntityUniqueId()) || !post->IsReallyActive()) {
      ReleasePost(mgr);
    }
  }
}

void CCreatureWanderBehaviorGOC::UpdateCanWander(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mRebuildTimer = CMath::NeonMax(mRebuildTimer - dt, 0.f);
  if (!(mRebuildTimer > 0.f)) {
    RebuildPotentialWanderPointsList(mgr);
    mListRebuilt = true;
    mRebuildTimer = skTimeToRebuildList;
  }
}

void CCreatureWanderBehaviorGOC::NotifyHeadingForNextPoint(CStateManager& mgr, const CFSMProperties& properties,
                                                           float dt) {
  if (GetAIPostOwnerGOC(mgr)->GetPreviousOwnedAIPostId() != kInvalidUniqueId) {
    for (const TFunctorR< void, CStateManager& >& callback : mDepartedWanderLocation) {
      callback(mgr);
    }
  }
}

void CCreatureWanderBehaviorGOC::MarkAsUnreachable(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const TUniqueId id = GetAIPostOwnerGOC(mgr)->GetOwnedAIPostId();
  if (id != kInvalidUniqueId) {
    mUnreachablePoints.push_back(id);
    ReleasePost(mgr);
  }
}

COMPONENT_CONSTRUCT(CCreatureWanderBehaviorGOC)
COMPONENT_SIZE(CCreatureWanderBehaviorGOC)
