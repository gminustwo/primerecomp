#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CAiTargetGOC.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureActionBroadcasterGOC.hpp"
#include "MetroidPrime/Components/CCreatureHeadTrackingGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CCreatureSecondaryAnimationGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"
#include "MetroidPrime/Components/CPlayerDeathFallGOC.hpp"
#include "MetroidPrime/Components/CProjectileGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/FSM/CAutoVarFSM.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithVar.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorUtils.hpp"
#include "MetroidPrime/NCreatureUtils.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureTargeting.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"
#include "float.h"
#include "rstl/reserve_more.hpp"

const TContactTypes CCreatureTargetingGOC::skAlertingContactTypes(0x21080320ul);

static const NScriptMsg::EScriptEvent skSE_TargetAcquired = {0x78b214f1};
static const NScriptMsg::EScriptEvent skSE_TargetLost = {0xcbf31838};
static const NScriptMsg::EScriptEvent skSE_PlayerTargetAcquired = {0x3dcc9336};
static const NScriptMsg::EScriptEvent skSE_PlayerTargetLost = {0x68420100};
static const NScriptMsg::EScriptLink skSL_Target = {0xbc454fd5};
static const EComponentInterfaceType skProjectileInterface = EComponentInterfaceType(0x49ad3e69);
static const EComponentInterfaceType skOrbitTargetInterface = EComponentInterfaceType(0xceafd99c);
static const float skTargetDistance = 10000.f;
static const float skRespawnDistanceSquared = 10.f * 10.f;
static const float skLongestTimeWithoutTarget = 9999.f;
static const float skLongestTaskDelay = 0.15f;
static const int skMostRemembered = 5;
static const uint skFramesObstructed = 120;
static const float skCombatEndsAfter = 2.f; // without a target

static inline const CEntityGOC* EntityOf(const CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

// Who shot it, when it is a projectile.
static inline const CEntityGOC* ShooterOf(const CStateManager& mgr, const CEntityGOC& entity) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const TUniqueId id = entity.GetFirstComponentByInterfaceType(objects, skProjectileInterface);
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  const IProjectileGOC* const projectile =
      static_cast< const IProjectileGOC* >(const_cast< CStateManagerObject& >(objects).ComponentById(id));
  return projectile != nullptr ? EntityOf(mgr, projectile->GetOriginatorEntityId()) : nullptr;
}

template < typename T >
static inline rstl::ncrc_ptr< T > Shared(rstl::auto_ptr< T > made) {
  return rstl::ncrc_ptr< T >(made.owns() ? made.release() : nullptr);
}

static inline void AddPossibleTarget(NActorTargeting::TPossibleTargets& targets, TUniqueId id) {
  const rstl::vector< TUniqueId >::iterator at =
      rstl::lower_bound(targets.keys().begin(), targets.keys().end(), id, rstl::less< TUniqueId >());
  if (at == targets.keys().end() || id < *at) {
    const NActorTargeting::SPossibleTarget target = {id, 0.f};
    targets.insert_sorted(id, target);
  }
}

COMPONENT_CASTS_SOURCE(CCreatureTargetingGOC, 0x2095a979)

COMPONENT_TYPE_SOURCE(CCreatureTargetingGOC, 0x2095a979)

void CCreatureTargetingGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7153aca9:
    OnAction_EnableTargeting(mgr, msg);
    break;
  case 0x1ebe2de5:
    OnAction_DisableTargeting(mgr, msg);
    break;
  case 0x2dcf47a9:
    OnAction_EnableTargetingPlayer(mgr, msg);
    break;
  case 0xf2133eb4:
    OnAction_DisableTargetingPlayer(mgr, msg);
    break;
  case 0xdff1ed7c:
    OnAction_EnableTargetingEnemyAI(mgr, msg);
    break;
  case 0x5daaa121:
    OnAction_DisableTargetingEnemyAI(mgr, msg);
    break;
  case 0x7a79b4b1:
    OnAction_EnableTargetingType(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x48d8f4eb:
    OnAction_DisableTargetingType(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x1a457de6:
    OnAction_ForceTargetPlayer(mgr, msg);
    break;
  case 0x543d3e97:
    OnAction_UseAlternateTargetPrioritizationCriteria(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x1111fbca:
    OnAction_RestoreDefaultTargetPrioritizationCriteria(mgr, msg);
    break;
  }
}

void CCreatureTargetingGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mPlayerRespawnConnection.reset(nullptr);
}

void CCreatureTargetingGOC::OnAction_EnableTargeting(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetTargetingEnabled(mgr, true);
  }
}

void CCreatureTargetingGOC::OnAction_DisableTargeting(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetTargetingEnabled(mgr, false);
  }
}

void CCreatureTargetingGOC::OnAction_EnableTargetingPlayer(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetCanTargetPlayer(mgr, true);
  }
}

void CCreatureTargetingGOC::OnAction_DisableTargetingPlayer(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetCanTargetPlayer(mgr, false);
  }
}

void CCreatureTargetingGOC::OnAction_EnableTargetingEnemyAI(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mCanTargetAI = true;
  }
}

void CCreatureTargetingGOC::OnAction_DisableTargetingEnemyAI(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mCanTargetAI = false;
  }
}

void CCreatureTargetingGOC::OnAction_EnableTargetingType(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrDataEnumValueActionPayload& payload) {
  if (mTargetTypes.TrySetBitValue(payload.mValue, true)) {
    UpdateCanTargetFlags(mgr);
  }
}

void CCreatureTargetingGOC::OnAction_DisableTargetingType(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrDataEnumValueActionPayload& payload) {
  if (mTargetTypes.TrySetBitValue(payload.mValue, false)) {
    UpdateCanTargetFlags(mgr);
  }
}

void CCreatureTargetingGOC::OnAction_ForceTargetPlayer(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ForceTargetPlayer(mgr);
  }
}

void CCreatureTargetingGOC::OnAction_UseAlternateTargetPrioritizationCriteria(CStateManager& mgr, const CScriptMsg& msg,
                                                                              const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    UseAlternateTargetPrioritizationCriteria(mgr, payload.x8_);
  }
}

void CCreatureTargetingGOC::OnAction_RestoreDefaultTargetPrioritizationCriteria(CStateManager& mgr,
                                                                                const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RestoreDefaultTargetPrioritizationCriteria(mgr);
  }
}

CCreatureTargetingGOC::CCreatureTargetingGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureTargetingGOC::Think)
, mLineOfSightId(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mTargetId(kInvalidUniqueId)
, mLockOnTargetId(kInvalidUniqueId)
, mLastAttackerId(kInvalidUniqueId)
, mObstructedTargets(TObstructedAllocator(mObstructedMemory))
, mRecentTargets(TRecentAllocator(mRecentMemory))
, mTargetTypes(Properties< SLdrCreatureTargeting >().mAiTargetType.mTypes)
, mFactions(Properties< SLdrCreatureTargeting >().mFactionFlags.mFactions)
, mTargetLostEvent(NScriptMsg::skNoEvent)
, mLockTimer(0.f)
, mForgetTimer(0.f)
, mTimeWithoutTarget(skLongestTimeWithoutTarget)
, mTimeSinceDamaged(FLT_MAX)
, mTimeSinceAttacked(FLT_MAX)
, mTimeInCombat(0.f)
, mEnabled(Properties< SLdrCreatureTargeting >().x15c_)
, mHasTarget(false)
, mTargetIsTargetable(false)
, mAcquiredTarget(false)
, mLostTarget(false)
, mTargetIsHostile(false)
, mCanTargetPlayer(false)
, mCanTargetAI(false)
, mCanTargetProjectiles(false) {
  const SLdrCreatureTargeting& properties = Properties< SLdrCreatureTargeting >();
  mSelectors.reserve(properties.xd8_.size());
  for (const rstl::rc_ptr< SLdrITargetSelector >& selector : properties.xd8_) {
    mSelectors.push_back(Shared(ITargetSelector::BuildFromScriptData(selector)));
  }
  mDefaultCriteria.reserve(properties.x100_.size());
  for (const rstl::rc_ptr< SLdrITargetPriorityCriterion >& criterion : properties.x100_) {
    mDefaultCriteria.push_back(Shared(ITargetPriorityCriterion::BuildFromScriptData(criterion)));
  }
  mAlternateCriteria.reserve(properties.x128_.size());
  for (const SLdrTargetPriorityCriteria& alternate : properties.x128_) {
    mAlternateCriteria.push_back(TCriteria());
    TCriteria& criteria = mAlternateCriteria.back();
    criteria.reserve(properties.x100_.size());
    for (const rstl::rc_ptr< SLdrITargetPriorityCriterion >& criterion : alternate.x0_) {
      criteria.push_back(Shared(ITargetPriorityCriterion::BuildFromScriptData(criterion)));
    }
  }
  mCriteria = &mDefaultCriteria;
  mPossibleTargets.reserve(32);
}

void CCreatureTargetingGOC::Think(CStateManager& mgr, float dt) {
  ResetFrameVariables();
  UpdateScriptedOverrides(mgr);
  mTimeSinceDamaged += dt;
  mTimeSinceAttacked += dt;
  if (NActorUtils::should_freeze_for_cinematic(*EntityGOC(), mgr) || !mEnabled) {
    CancelFindBestTargetRequest(mgr);
    CancelUpdateTargetIsTargetableRequest(mgr);
    mBroadcasts.clear();
    return;
  }

  bool lost = mTargetId != kInvalidUniqueId;
  bool select = true;
  if (mLockOnTargetId != kInvalidUniqueId) {
    const CEntityGOC* const locked = EntityOf(mgr, mLockOnTargetId);
    if (locked == nullptr || !NActorTargeting::IsAlive(mgr, *locked)) {
      mLockOnTargetId = kInvalidUniqueId;
    }
  }
  if (const CEntityGOC* const target = GetTargetEntityGOC(mgr)) {
    if (IsInValidState(mgr, *target)) {
      if (!mUpdateRequest.valid() || mUpdateRequest->IsExpired(mgr)) {
        mUpdateRequest = mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(
            GetEntityUniqueId(), mgr, kAITT_UpdateTargetIsTargetable, 0.f, skLongestTaskDelay);
      }
      if (mUpdateRequest.valid() && mUpdateRequest->TryExecute(mgr)) {
        mUpdateRequest.clear();
        mTargetIsTargetable = IsTargetable(mgr, *target);
      }
      UpdateForgetTimer(mgr, mTargetIsTargetable, dt);
      UpdateLockTimer(dt);
      select = mLockTimer <= 0.f || mForgetTimer <= 0.f;
      lost = false;
    }
    if (target->IsPlayer()) {
      const TUniqueId id = GetTargetIdForPlayerTarget(mgr, *target);
      if (id != mTargetId) {
        SetTarget(mgr, id);
      }
    }
  }

  for (TObstructedTargets::iterator it = mObstructedTargets.begin(); it != mObstructedTargets.end();) {
    const TObstructedTargets::iterator at = it;
    ++it;
    if (uint(mgr.GetFrameCount()) - at->second > skFramesObstructed) {
      mObstructedTargets.erase(at);
    }
  }
  for (TRecentTargets::iterator it = mRecentTargets.begin(); it != mRecentTargets.end();) {
    const TRecentTargets::iterator at = it;
    ++it;
    at->second.mTime += dt;
    if (at->second.mTime > Properties< SLdrCreatureTargeting >().x158_) {
      mRecentTargets.erase(at);
    }
  }

  if (!mFindRequest.valid() || mFindRequest->IsExpired(mgr)) {
    mFindRequest = mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(
        GetEntityUniqueId(), mgr, kAITT_FindBestTarget, 0.f, skLongestTaskDelay);
  }
  if (!CanSelectNewTarget(mgr)) {
    select = false;
  }
  if (lost && !select) {
    const TUniqueId none = kInvalidUniqueId;
    SetTarget(mgr, none);
  } else if (select && (lost || (mFindRequest.valid() && mFindRequest->TryExecute(mgr)))) {
    const TUniqueId best = FindBestTarget(mgr);
    if (best != kInvalidUniqueId || lost || mForgetTimer <= 0.f) {
      SetTarget(mgr, best);
    }
    mBroadcasts.clear();
  }
  if (select && mTargetId == kInvalidUniqueId) {
    mTimeWithoutTarget = CMath::FastMin(skLongestTimeWithoutTarget, mTimeWithoutTarget + dt);
  }
  if (mTimeWithoutTarget > skCombatEndsAfter) {
    mTimeInCombat = 0.f;
  } else if (mTargetIsHostile) {
    mTimeInCombat += dt;
  }
}

CCreatureTargetingGOC::~CCreatureTargetingGOC() {}

void CCreatureTargetingGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CacheOptionalComponents(mgr);
  ConnectCreatureFunctors(mgr);
  FindLinkedTargetObjects(mgr.GetObjectManager(), mLinkedTargets);
  for (const rstl::ncrc_ptr< ITargetSelector >& selector : mSelectors) {
    if (selector) {
      selector->Configure(mgr, *this, *EntityGOC());
    }
  }
}

void CCreatureTargetingGOC::CacheOptionalComponents(const CStateManager& mgr) {
  mLineOfSightId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_LineOfSight));
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
}

void CCreatureTargetingGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, 0x7db10f4c)) {
    reset->ConnectReset({this, &CCreatureTargetingGOC::Reset});
  }
  if (CFSMControllerGOC* const machine = FindComponent< CFSMControllerGOC >(mgr, entity, 0x8f6c4769)) {
    machine->ConnectConnectFSM({this, &CCreatureTargetingGOC::ConnectFSM}, CFSMControllerGOC::kCFP_Normal);
  }
  if (CCreatureSecondaryAnimationGOC* const secondary =
          FindComponent< CCreatureSecondaryAnimationGOC >(mgr, entity, 0x16169aea)) {
    secondary->ConnectConnectSecondaryFSM({this, &CCreatureTargetingGOC::ConnectFSM});
  }
  if (CCreatureActionBroadcasterGOC* const broadcaster =
          FindComponent< CCreatureActionBroadcasterGOC >(mgr, entity, 0xa3fe9467)) {
    broadcaster->ConnectCreatureActionListen({this, &CCreatureTargetingGOC::HandleOtherCreatureAction});
  }
  if (CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, entity, 0x81519976)) {
    health->ConnectDamaged({this, &CCreatureTargetingGOC::HandleDamaged});
    health->ConnectNotDamagedByContact({this, &CCreatureTargetingGOC::HandleNotDamagedByHit});
    health->ConnectNotDamagedByPlayerContact({this, &CCreatureTargetingGOC::HandleNotDamagedByPlayerHit});
  }
  if (CCreatureRulesGOC* const rules = FindComponent< CCreatureRulesGOC >(mgr, entity, 0x4a8d8e14)) {
    rules->ConnectProcessAnyContact({this, &CCreatureTargetingGOC::ProcessContact});
  }
  if (CCreatureHeadTrackingGOC* const head = FindComponent< CCreatureHeadTrackingGOC >(mgr, entity, 0xdb0310b9)) {
    head->ConnectGetHeadTrackingTarget({this, &CCreatureTargetingGOC::GetHeadTrackingTarget},
                                       CCreatureHeadTrackingGOC::EGetHeadTrackingTargetPriority(0));
  }
  if (CSteeringGOC* const steering = const_cast< CSteeringGOC* >(
          CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId)))) {
    steering->ConnectFaceTargetId({this, &CCreatureTargetingGOC::GetTargetEntityGOCId});
  }
}

void CCreatureTargetingGOC::FindLinkedTargetObjects(const CStateManagerObject& objects,
                                                    rstl::vector< TUniqueId >& found) const {
  FindLinkedObjects(objects, skSL_Target, found);
}

void CCreatureTargetingGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (CPlayerDeathFallGOC* const deathFall = mgr.GameData()->GetPlayerDeathFallGOC(mgr)) {
    mPlayerRespawnConnection =
        deathFall->ConnectPlayerDeathFallRespawn({this, &CCreatureTargetingGOC::HandlePlayerDeathfallRespawn});
  }
  const CDataEnumBitField& types = Properties< SLdrCreatureTargeting >().mAiTargetType.mTypes;
  mCanTargetPlayer = types.IsBitSet(NActorTargeting::TargetType_Player(mgr));
  mCanTargetAI = types.AnyMatchingSetBits(NActorTargeting::TargetType_AI(mgr));
  mCanTargetProjectiles = types.AnyMatchingSetBits(NActorTargeting::TargetType_Projectile(mgr));
}

void CCreatureTargetingGOC::HandlePlayerDeathfallRespawn(CStateManager& mgr, const CVector3f& position) {
  if (mCanTargetPlayer) {
    if ((position - EntityGOC()->Placement().mTranslation).MagSquared() <= skRespawnDistanceSquared) {
      ForceTargetPlayer(mgr);
    }
  }
}

void CCreatureTargetingGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureTargetingGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  const SLdrCreatureTargeting& properties = Properties< SLdrCreatureTargeting >();
  mTimeWithoutTarget = skLongestTimeWithoutTarget;
  mTimeSinceDamaged = FLT_MAX;
  mTimeSinceAttacked = FLT_MAX;
  mTimeInCombat = 0.f;
  mLastAttackerId = kInvalidUniqueId;
  mTargetId = kInvalidUniqueId;
  mLockOnTargetId = kInvalidUniqueId;
  mLockTimer = 0.f;
  mForgetTimer = 0.f;
  mEnabled = properties.x15c_;
  mHasTarget = false;
  mTargetIsTargetable = false;
  mAcquiredTarget = false;
  mLostTarget = false;
  mTargetIsHostile = false;
  mTargetLostEvent = NScriptMsg::skNoEvent;
  CancelFindBestTargetRequest(mgr);
  CancelUpdateTargetIsTargetableRequest(mgr);
  mCanTargetPlayer = properties.mAiTargetType.mTypes.IsBitSet(NActorTargeting::TargetType_Player(mgr));
  mCanTargetAI = properties.mAiTargetType.mTypes.AnyMatchingSetBits(NActorTargeting::TargetType_AI(mgr));
  // The game writes this to the wrong flag.
  mCanTargetAI = properties.mAiTargetType.mTypes.AnyMatchingSetBits(NActorTargeting::TargetType_Projectile(mgr));
  mPossibleTargets.keys().clear();
  mPossibleTargets.values().clear();
  mObstructedTargets.clear();
  mRecentTargets.clear();
  mContacts.clear();
  mScriptedOverrides.clear();
  mCriteria = &mDefaultCriteria;
}

void CCreatureTargetingGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("HasAcquiredTarget"), {this, &CCreatureTargetingGOC::HasAcquiredTarget}},
      {FSM_NAME("IsLosingTarget"), {this, &CCreatureTargetingGOC::IsLosingTarget}},
      {FSM_NAME("HasLostTarget"), {this, &CCreatureTargetingGOC::HasLostTarget}},
      {FSM_NAME("HasPotentialTarget"), {this, &CCreatureTargetingGOC::HasPotentialTarget}},
      {FSM_NAME("TargetIsInLiquid"), {this, &CCreatureTargetingGOC::TargetIsInLiquid}},
      {FSM_NAME("TargetIsPlayer"), {this, &CCreatureTargetingGOC::TargetIsPlayer}},
      {FSM_NAME("IsTargetingEnabled"), {this, &CCreatureTargetingGOC::IsTargetingEnabled}},
      {FSM_NAME("IsTargetDistanceWithin"), {this, &CCreatureTargetingGOC::IsTargetDistanceWithin}},
      {FSM_NAME("HasSightOfTarget"), {this, &CCreatureTargetingGOC::HasSightOfTarget}},
      {FSM_NAME("Target_HasLostSightOfTarget"), {this, &CCreatureTargetingGOC::HasLostSightOfTarget}},
      {FSM_NAME("RecentlyAttackedByTarget"), {this, &CCreatureTargetingGOC::RecentlyAttackedByTarget}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("ForgetTarget"), {this, &CCreatureTargetingGOC::ForgetTarget}},
      {FSM_NAME("SetTargetingEnabled"), {this, &CCreatureTargetingGOC::SetTargetingEnabled}},
      {FSM_NAME("ForceTargetPlayer"), {this, &CCreatureTargetingGOC::ForceTargetPlayer}},
      {FSM_NAME("ForceSwitchToBestTarget"), {this, &CCreatureTargetingGOC::ForceSwitchToBestTarget}},
      {FSM_NAME("OverrideTargetLockTimer"), {this, &CCreatureTargetingGOC::OverrideTargetLockTimer}},
      {FSM_NAME("SetPathToTargetObstructed"), {this, &CCreatureTargetingGOC::SetPathToTargetObstructed}},
      {FSM_NAME("SetPathToTargetClear"), {this, &CCreatureTargetingGOC::SetPathToTargetClear}},
      {FSM_NAME("Targeting_ConnectLineOfSightFunctor"), {this, &CCreatureTargetingGOC::ConnectLineOfSightFunctor}},
      {FSM_NAME("Targeting_DisconnectLineOfSightFunctor"),
       {this, &CCreatureTargetingGOC::DisconnectLineOfSightFunctor}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureTargetingGOC::HandleOtherCreatureAction(CStateManager& mgr, TUniqueId id,
                                                      NCreature::EBroadcastAction action) {
  if (mEnabled && mBroadcasts.size() < 5) {
    const SBroadcast broadcast = {action, id};
    mBroadcasts.push_back(broadcast);
  }
}

void CCreatureTargetingGOC::HandleDamaged(CStateManager& mgr, const rstl::array< float, 5 >& damage, float x3,
                                          TUniqueId attacker, const CDamageInfo& info, TUniqueId x6) {
  if (NDamageUtil::GetTotalDamage(damage) > 0.f) {
    if (const CEntityGOC* const entity = EntityOf(mgr, attacker)) {
      if (const CProjectileGOC* const projectile = FindComponent< CProjectileGOC >(mgr, *entity, 0xb692d28b)) {
        attacker = projectile->GetOriginatorId();
      }
    }
    if (attacker != mTargetId) {
      mLockTimer = 0.f;
    }
    mLastAttackerId = attacker;
    mTimeSinceDamaged = 0.f;
  }
  mTimeSinceAttacked = 0.f;
}

void CCreatureTargetingGOC::HandleNotDamagedByHit(CStateManager& mgr) {
  mTimeSinceAttacked = 0.f;
}

void CCreatureTargetingGOC::HandleNotDamagedByPlayerHit(CStateManager& mgr) {
  mTimeSinceAttacked = 0.f;
}

void CCreatureTargetingGOC::ProcessContact(CStateManager& mgr, const CContactResult& contact) {
  if (!mEnabled) {
    return;
  }
  const ulong types = contact.mTypes.GetBits();
  if (types == 1 ||
      !((CContactResult::skDamagedContactTypes.GetBits() & types) || (skAlertingContactTypes.GetBits() & types) ||
        (CContactResult::skHitReactionRequest.GetBits() & types))) {
    return;
  }
  if (mContacts.size() == 5) {
    mContacts.erase(mContacts.begin(), mContacts.begin() + 1);
  }
  mContacts.push_back(contact);
}

const CEntityGOC* const CCreatureTargetingGOC::GetHeadTrackingTarget(const CStateManager& mgr) const {
  return GetTargetEntityGOC(mgr);
}

const TUniqueId CCreatureTargetingGOC::GetTargetEntityGOCId(const CStateManager& mgr) const {
  return mTargetId;
}

bool CCreatureTargetingGOC::HasAcquiredTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  return mAcquiredTarget;
}

bool CCreatureTargetingGOC::IsLosingTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithReal32Data* const data =
          SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties)) {
    if (Properties< SLdrCreatureTargeting >().x154_ - mForgetTimer >= data->mValue) {
      return true;
    }
  }
  return mForgetTimer <= 0.f;
}

bool CCreatureTargetingGOC::HasLostTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  return mLostTarget;
}

bool CCreatureTargetingGOC::HasPotentialTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  return mHasTarget;
}

bool CCreatureTargetingGOC::TargetIsInLiquid(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const CEntityGOC* const target = GetTargetEntityGOC(mgr)) {
    if (const CLiquidInhabitantGOC* const inhabitant = NEntityUtils::GetLiquidInhabitantGOC(mgr, *target)) {
      return inhabitant->IsInLiquid();
    }
  }
  return false;
}

bool CCreatureTargetingGOC::TargetIsPlayer(CStateManager& mgr, const CFSMProperties& properties) const {
  return TargetIsPlayer(mgr);
}

bool CCreatureTargetingGOC::TargetIsPlayer(const CStateManager& mgr) const {
  const CEntityGOC* const target = EntityOf(mgr, mTargetId);
  return target != nullptr && target->IsPlayer();
}

bool CCreatureTargetingGOC::IsTargetingEnabled(CStateManager& mgr, const CFSMProperties& properties) const {
  return mEnabled;
}

bool CCreatureTargetingGOC::IsTargetDistanceWithin(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithReal32Data* const data =
          SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties)) {
    return NActorTargeting::IsTargetDistanceWithin(mgr, *this, data->mValue);
  }
  if (const SLdrFSMEditorTriggerWithVar* const data = SLdrFSMEditorTriggerWithVar::GetProperties(properties)) {
    if (const CAnimationControllerGOC* const animation =
            FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7)) {
      const rstl::optional_object< float > distance =
          animation->GetAnimationController().GetAutoVarFSM().GetReal32FromVar(data->xc_);
      if (distance.valid()) {
        return NActorTargeting::IsTargetDistanceWithin(mgr, *this, *distance);
      }
    }
  }
  return false;
}

bool CCreatureTargetingGOC::HasSightOfTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithReal32Data* const data = SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties);
  return data != nullptr && HasSightOfTarget(mgr, data->mValue);
}

bool CCreatureTargetingGOC::HasSightOfTarget(const CStateManager& mgr, float time) const {
  if (mTargetId != kInvalidUniqueId) {
    if (const CLineOfSightGOC* const sight = GetLineOfSightGOC(mgr)) {
      return sight->GetTimeWithLineOfSight(mTargetId) > time;
    }
  }
  return false;
}

bool CCreatureTargetingGOC::HasLostSightOfTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithReal32Data* const data =
          SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties)) {
    if (const CLineOfSightGOC* const sight = GetLineOfSightGOC(mgr)) {
      return sight->GetTimeWithoutLineOfSight(mTargetId) > data->mValue;
    }
  }
  return false;
}

bool CCreatureTargetingGOC::RecentlyAttackedByTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithReal32Data* const data = SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties);
  return data != nullptr && mTimeSinceAttacked <= data->mValue;
}

void CCreatureTargetingGOC::ForgetTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  ForgetTarget(mgr);
}

void CCreatureTargetingGOC::ForgetTarget(CStateManager& mgr) {
  mRecentTargets.erase(mTargetId);
  SetTarget(mgr, kInvalidUniqueId);
}

void CCreatureTargetingGOC::SetTargetingEnabled(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    SetTargetingEnabled(mgr, data->xc_ != 0);
  }
}

void CCreatureTargetingGOC::SetTargetingEnabled(CStateManager& mgr, bool enabled) {
  if (mEnabled != enabled) {
    mEnabled = enabled;
  }
  if (!mEnabled) {
    ForgetTarget(mgr);
    mRecentTargets.clear();
    CancelFindBestTargetRequest(mgr);
    CancelUpdateTargetIsTargetableRequest(mgr);
  }
}

void CCreatureTargetingGOC::ForceTargetPlayer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  ForceTargetPlayer(mgr);
}

void CCreatureTargetingGOC::ForceTargetPlayer(CStateManager& mgr) {
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    SetTarget(mgr, player->GetEntityUniqueId());
    const SLdrCreatureTargeting& properties = Properties< SLdrCreatureTargeting >();
    mLockTimer = mHasTarget ? properties.x150_ : 0.f;
    mForgetTimer = properties.x154_;
  }
}

void CCreatureTargetingGOC::ForceSwitchToBestTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  ForceSwitchToBestTarget(mgr);
}

void CCreatureTargetingGOC::ForceSwitchToBestTarget(CStateManager& mgr) {
  const TUniqueId best = FindBestTarget(mgr);
  if (best != mTargetId) {
    SetTarget(mgr, best);
  }
}

void CCreatureTargetingGOC::OverrideTargetLockTimer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithReal32Data* const data =
          SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties)) {
    mLockTimer = data->xc_;
  }
}

void CCreatureTargetingGOC::SetPathToTargetObstructed(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetPathToTargetObstructed(mgr);
}

void CCreatureTargetingGOC::SetPathToTargetObstructed(CStateManager& mgr) {
  if (mObstructedTargets.size() == skMostRemembered) {
    TObstructedTargets::iterator oldest = mObstructedTargets.end();
    uint frame = 0xffffffff;
    for (TObstructedTargets::iterator it = mObstructedTargets.begin(); it != mObstructedTargets.end(); ++it) {
      if (it->second < frame) {
        frame = it->second;
        oldest = it;
      }
    }
    mObstructedTargets.erase(oldest);
  }
  mObstructedTargets[mTargetId] = mgr.GetFrameCount();
}

void CCreatureTargetingGOC::SetPathToTargetClear(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetPathToTargetClear();
}

void CCreatureTargetingGOC::SetPathToTargetClear() {
  mObstructedTargets.erase(mTargetId);
}

void CCreatureTargetingGOC::ConnectLineOfSightFunctor(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  ConnectDefaultLineOfSightFunctor(mgr);
}

void CCreatureTargetingGOC::DisconnectLineOfSightFunctor(CStateManager& mgr, const CFSMProperties& properties,
                                                         float dt) {
  DisconnectDefaultLineOfSightFunctor(mgr);
}

void CCreatureTargetingGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (active) {
    if (mPlayerRespawnConnection.get() == nullptr) {
      if (CPlayerDeathFallGOC* const deathFall = mgr.GameData()->GetPlayerDeathFallGOC(mgr)) {
        mPlayerRespawnConnection =
            deathFall->ConnectPlayerDeathFallRespawn({this, &CCreatureTargetingGOC::HandlePlayerDeathfallRespawn});
      }
    }
  } else {
    mPlayerRespawnConnection.reset(nullptr);
  }
}

NGeneration::EResetResult CCreatureTargetingGOC::ResetForGeneration(CStateManager& mgr,
                                                                    const NGeneration::SGenerateOptions& options) {
  CacheOptionalComponents(mgr);
  FindLinkedTargetObjects(mgr.GetObjectManager(), mLinkedTargets);
  for (const rstl::ncrc_ptr< ITargetSelector >& selector : mSelectors) {
    if (selector) {
      selector->Configure(mgr, *this, *EntityGOC());
    }
  }
  Reset(mgr, NResetObject::SResetContext(0));
  return NGeneration::EResetResult(0);
}

void CCreatureTargetingGOC::SetCanTargetPlayer(CStateManager& mgr, bool can) {
  if (mCanTargetPlayer != can) {
    mCanTargetPlayer = can;
    if (!can && NGOCUtils::IsPlayer(mTargetId, mgr)) {
      ForgetTarget(mgr);
    }
  }
}

void CCreatureTargetingGOC::UpdateCanTargetFlags(CStateManager& mgr) {
  SetCanTargetPlayer(mgr, mTargetTypes.IsBitSet(NActorTargeting::TargetType_Player(mgr)));
  mCanTargetAI = mTargetTypes.AnyMatchingSetBits(NActorTargeting::TargetType_AI(mgr));
}

void CCreatureTargetingGOC::UseAlternateTargetPrioritizationCriteria(CStateManager& mgr, uint index) {
  if (const TCriteria* const criteria = GetAlternateTargetPriorityCriteria(index)) {
    mCriteria = criteria;
  }
}

void CCreatureTargetingGOC::RestoreDefaultTargetPrioritizationCriteria(CStateManager& mgr) {
  mCriteria = &mDefaultCriteria;
}

void CCreatureTargetingGOC::CancelFindBestTargetRequest(CStateManager& mgr) {
  if (mFindRequest.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mFindRequest);
  }
  mFindRequest.clear();
}

void CCreatureTargetingGOC::CancelUpdateTargetIsTargetableRequest(CStateManager& mgr) {
  if (mUpdateRequest.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mUpdateRequest);
  }
  mUpdateRequest.clear();
}

void CCreatureTargetingGOC::ConnectOnTargetChanged(const TFunctorR< void, CStateManager&, const TUniqueId >& callback) {
  rstl::reserve_more(mTargetChanged, 1);
  mTargetChanged.push_back(callback);
}

void CCreatureTargetingGOC::ConnectCanSelectNewTarget(const TFunctorR< const bool, const CStateManager& >& callback) {
  rstl::reserve_more(mCanSelectNewTarget, 1);
  mCanSelectNewTarget.push_back(callback);
}

void CCreatureTargetingGOC::NotifyOnTargetChanged(CStateManager& mgr) {
  for (const TFunctorR< void, CStateManager&, const TUniqueId >& callback : mTargetChanged) {
    callback(mgr, mTargetId);
  }
}

void CCreatureTargetingGOC::ResetFrameVariables() {
  mAcquiredTarget = false;
  mLostTarget = false;
}

void CCreatureTargetingGOC::UpdateScriptedOverrides(const CStateManager& mgr) {
  for (rstl::vector< SScriptedOverride >::iterator it = mScriptedOverrides.begin(); it != mScriptedOverrides.end();) {
    if (EntityOf(mgr, it->mId) == nullptr) {
      it = mScriptedOverrides.erase(it);
    } else {
      ++it;
    }
  }
}

const CEntityGOC* CCreatureTargetingGOC::GetTargetEntityGOC(const CStateManager& mgr) const {
  const CEntityGOC* const target = EntityOf(mgr, mTargetId);
  return target != nullptr && target->IsReallyActive() ? target : nullptr;
}

bool CCreatureTargetingGOC::IsInValidState(const CStateManager& mgr, const CEntityGOC& entity) const {
  const SLdrCreatureTargeting& properties = Properties< SLdrCreatureTargeting >();
  bool valid = entity.IsReallyActive() && (!properties.x15d_ || NActorTargeting::IsAlive(mgr, entity)) &&
               (!properties.x15e_ || !NActorTargeting::IsFalling(mgr, entity)) &&
               NActorTargeting::CreatureIsTargetable(mgr, entity);
  if (properties.x15f_) {
    const TAreaId area = NActorTargeting::GetCurrentAreaIdForEntity(mgr, *EntityGOC());
    valid &= area == NActorTargeting::GetCurrentAreaIdForEntity(mgr, entity);
  }
  return valid;
}

bool CCreatureTargetingGOC::IsTargetable(const CStateManager& mgr, const CEntityGOC& entity) const {
  return IsTargetable_SimpleConditions(mgr, entity) && IsTargetable_TargetSelectors(mgr, entity);
}

bool CCreatureTargetingGOC::IsTargetable(const CStateManager& mgr, const ITargetSelector& selector,
                                         const CEntityGOC& entity) const {
  return entity.GetUniqueId() == mLockOnTargetId || selector.IsTargetable(mgr, *this, *EntityGOC(), entity);
}

void CCreatureTargetingGOC::UpdateForgetTimer(const CStateManager& mgr, bool targetable, float dt) {
  if (targetable) {
    mForgetTimer = Properties< SLdrCreatureTargeting >().x154_;
    RememberRecentTarget(mgr, mTargetId);
  } else if (mTargetId != mLockOnTargetId) {
    mForgetTimer = CMath::FastMax(0.f, mForgetTimer - dt);
  }
}

void CCreatureTargetingGOC::UpdateLockTimer(float dt) {
  if (mLockTimer > 0.f) {
    mLockTimer = CMath::FastMax(0.f, mLockTimer - dt);
  }
}

TUniqueId CCreatureTargetingGOC::GetTargetIdForPlayerTarget(const CStateManager& mgr, const CEntityGOC& player) const {
  return player.GetEntityUniqueId();
}

void CCreatureTargetingGOC::SetTarget(CStateManager& mgr, const TUniqueId& id) {
  if (id == mTargetId) {
    return;
  }
  const SLdrCreatureTargeting& properties = Properties< SLdrCreatureTargeting >();
  const bool had = mTargetId != kInvalidUniqueId;
  const bool has = id != kInvalidUniqueId;
  mHasTarget = has;
  mTargetIsTargetable = has;
  mAcquiredTarget = has && !had;
  mLostTarget = had && !has;
  mTargetId = id;
  mLockTimer = has ? properties.x150_ : 0.f;
  mForgetTimer = properties.x154_;
  mTargetIsHostile = HasFactionResponseToTarget(mgr, NFaction::EResponse(0));
  if (mTargetId != kInvalidUniqueId) {
    mTimeWithoutTarget = 0.f;
    if (!mTargetIsHostile) {
      mTimeInCombat = 0.f;
    }
  }
  NotifyOnTargetChanged(mgr);
  SendTargetingScriptEvents(mgr);
}

bool CCreatureTargetingGOC::CanSelectNewTarget(const CStateManager& mgr) const {
  for (const TFunctorR< const bool, const CStateManager& >& callback : mCanSelectNewTarget) {
    if (!callback(mgr)) {
      return false;
    }
  }
  return true;
}

bool CCreatureTargetingGOC::CanExecuteFindBestTargetRequest(const CStateManager& mgr) const {
  return mFindRequest.valid() && mFindRequest->TryExecute(mgr);
}

TUniqueId CCreatureTargetingGOC::FindBestTarget(const CStateManager& mgr) {
  TUniqueId best = kInvalidUniqueId;
  mFindRequest.clear();
  CalculatePossibleTargetsList(mgr);
  PrioritizeTargets(mgr, mPossibleTargets);
  const rstl::vector< NActorTargeting::SPossibleTarget >& targets = mPossibleTargets.values();
  for (int i = targets.size() - 1; i >= 0; --i) {
    const CEntityGOC* const entity = EntityOf(mgr, targets[i].mId);
    if (entity != nullptr && IsTargetable_TargetSelectors(mgr, *entity)) {
      best = targets[i].mId;
      break;
    }
  }
  if (best == kInvalidUniqueId) {
    for (int i = targets.size() - 1; i >= 0; --i) {
      if (mRecentTargets.find(targets[i].mId) != mRecentTargets.end()) {
        const CEntityGOC* const entity = EntityOf(mgr, targets[i].mId);
        if (entity != nullptr && IsInValidState(mgr, *entity)) {
          best = targets[i].mId;
          break;
        }
      }
    }
  }
  mContacts.clear();
  return best;
}

bool CCreatureTargetingGOC::HasTargetEntityGOC(const CStateManager& mgr) const {
  return GetTargetEntityGOC(mgr) != nullptr;
}

CEntityGOC* CCreatureTargetingGOC::TargetEntityGOC(CStateManager& mgr) const {
  return const_cast< CEntityGOC* >(GetTargetEntityGOC(mgr));
}

const CEntityGOC* CCreatureTargetingGOC::GetBaseTargetForNavigationEntityGOC(const CStateManager& mgr) const {
  return GetTargetEntityGOC(mgr);
}

CEntityGOC* CCreatureTargetingGOC::BaseTargetForNavigationEntityGOC(CStateManager& mgr) const {
  return TargetEntityGOC(mgr);
}

bool CCreatureTargetingGOC::HasFactionResponseToTarget(const CStateManager& mgr, NFaction::EResponse response) const {
  const CEntityGOC* const target = GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return false;
  }
  if (NFaction::HasResponseToAnyFaction(mgr.GetObjectManager(), *EntityGOC(), *target, response)) {
    return true;
  }
  if (mCanTargetProjectiles) {
    if (const CEntityGOC* const shooter = ShooterOf(mgr, *target)) {
      return NFaction::HasResponseToAnyFaction(mgr.GetObjectManager(), *EntityGOC(), *shooter, response);
    }
  }
  return false;
}

bool CCreatureTargetingGOC::CanTargetPlayer() const {
  return mCanTargetPlayer;
}

bool CCreatureTargetingGOC::IsTargetable_SimpleConditions(const CStateManager& mgr, const CEntityGOC& entity) const {
  if (entity.GetUniqueId() == mLockOnTargetId) {
    return true;
  }
  if (!IsInValidState(mgr, entity) || (entity.IsPlayer() && !mCanTargetPlayer)) {
    return false;
  }
  if (const CAiTargetGOC* const target = FindComponent< CAiTargetGOC >(mgr, entity, 0x9e20d0af)) {
    if (!mTargetTypes.AnyMatchingSetBits(target->GetTargetTypes())) {
      return false;
    }
  }
  return HasAnyFaction(mgr, entity);
}

bool CCreatureTargetingGOC::HasAnyFaction(const CStateManager& mgr, const CEntityGOC& entity) const {
  if (mFactions.AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), entity))) {
    return true;
  }
  if (mCanTargetProjectiles) {
    if (const CEntityGOC* const shooter = ShooterOf(mgr, entity)) {
      return mFactions.AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), *shooter));
    }
  }
  return false;
}

bool CCreatureTargetingGOC::IsTargetable_TargetSelectors(const CStateManager& mgr, const CEntityGOC& entity) const {
  if (mSelectors.empty()) {
    return true;
  }
  for (const rstl::ncrc_ptr< ITargetSelector >& selector : mSelectors) {
    if (selector && selector->IsTargetable(mgr, *this, *EntityGOC(), entity)) {
      return true;
    }
  }
  return false;
}

const NActorTargeting::TPossibleTargets& CCreatureTargetingGOC::CalculatePossibleTargetsList(const CStateManager& mgr) {
  mPossibleTargets.keys().clear();
  mPossibleTargets.values().clear();
  BuildPossibleTargetList(mgr, mPossibleTargets);
  PrunePossibleTargetList(mgr, mPossibleTargets);
  return mPossibleTargets;
}

void CCreatureTargetingGOC::BuildPossibleTargetList(const CStateManager& mgr,
                                                    NActorTargeting::TPossibleTargets& targets) const {
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  targets.keys().clear();
  targets.values().clear();
  if (mCanTargetPlayer) {
    NActorTargeting::AddPlayerAsPossibleTarget(mgr, targets);
  }
  if (mCanTargetAI) {
    NActorTargeting::AddAIAsPossibleTargets(mgr, targets, position, GetEntityUniqueId(), skTargetDistance);
  }
  if (mCanTargetProjectiles) {
    NActorTargeting::AddProjectilesAsPossibleTargets(mgr, targets, position, GetEntityUniqueId(), skTargetDistance);
  }
  if (!mLinkedTargets.empty()) {
    NActorTargeting::AddLinkedTargetsAsPossibleTargets(mgr, targets, mLinkedTargets);
  }
  if (const CEntityGOC* const locked = EntityOf(mgr, mLockOnTargetId)) {
    const CStateManagerObject& objects = mgr.GetObjectManager();
    if (objects.GetComponentById(locked->GetFirstComponentByInterfaceType(objects, skOrbitTargetInterface)) !=
        nullptr) {
      if (uint(targets.size()) >= uint(targets.capacity())) {
        return;
      }
      AddPossibleTarget(targets, locked->GetUniqueId());
    }
  }
  if (mTargetTypes.AnyBitsSet()) {
    NActorTargeting::AddAiTargetTypesAsPossibleTargets(mgr, targets, mTargetTypes, position, skTargetDistance);
  }
  for (TRecentTargets::const_iterator it = mRecentTargets.begin(); it != mRecentTargets.end(); ++it) {
    TUniqueId id = it->first;
    if (const CEntityGOC* const entity = EntityOf(mgr, id)) {
      if (entity->IsPlayer()) {
        id = entity->GetEntityUniqueId();
      }
    }
    AddPossibleTarget(targets, id);
  }
}

void CCreatureTargetingGOC::PrunePossibleTargetList(const CStateManager& mgr,
                                                    NActorTargeting::TPossibleTargets& targets) const {
  typedef rstl::vector< NActorTargeting::SPossibleTarget > TValues;
  for (TValues::iterator it = targets.values().begin(); it != targets.values().end();) {
    const CEntityGOC* const entity = EntityOf(mgr, it->mId);
    if (entity == nullptr || !IsTargetable_SimpleConditions(mgr, *entity)) {
      targets.keys().erase(targets.keys().begin() + (it - targets.values().begin()));
      it = targets.values().erase(it);
    } else {
      ++it;
    }
  }
}

void CCreatureTargetingGOC::PrioritizeTargets(const CStateManager& mgr,
                                              NActorTargeting::TPossibleTargets& targets) const {
  if (uint(targets.size()) < 2) {
    return;
  }
  for (NActorTargeting::SPossibleTarget& target : targets.values()) {
    PrioritizeTarget(mgr, target);
  }
  rstl::sort(targets.values().begin(), targets.values().end());
}

void CCreatureTargetingGOC::PrioritizeTarget(const CStateManager& mgr, NActorTargeting::SPossibleTarget& target) const {
  if (mCriteria != nullptr) {
    for (const rstl::ncrc_ptr< ITargetPriorityCriterion >& criterion : *mCriteria) {
      if (criterion) {
        criterion->AdjustTargetPriority(mgr, *this, *EntityGOC(), target);
      }
    }
  }
}

void CCreatureTargetingGOC::ForceSetTarget(CStateManager& mgr, const TUniqueId& id) {
  SetTarget(mgr, id);
}

int CCreatureTargetingGOC::GetScriptedOverridePriority(TUniqueId id) const {
  for (const SScriptedOverride& scripted : mScriptedOverrides) {
    if (scripted.mId == id) {
      return scripted.mPriority;
    }
  }
  return 0;
}

void CCreatureTargetingGOC::ResetAllScriptedOverrides() {
  mScriptedOverrides.clear();
}

void CCreatureTargetingGOC::SetScriptedOverridePriority(TUniqueId id,
                                                        NActorTargeting::EScriptedOverridePriority priority) {
  for (rstl::vector< SScriptedOverride >::iterator it = mScriptedOverrides.begin(); it != mScriptedOverrides.end();
       ++it) {
    if (it->mId == id) {
      if (priority == 0) {
        mScriptedOverrides.erase(it);
      } else {
        it->mPriority = priority;
      }
      return;
    }
  }
  if (mScriptedOverrides.capacity() < mScriptedOverrides.size() + 1) {
    mScriptedOverrides.reserve(mScriptedOverrides.capacity() + 10);
  }
  const SScriptedOverride scripted = {id, priority};
  mScriptedOverrides.push_back(scripted);
}

void CCreatureTargetingGOC::GatherTargetsForLineOfSight(
    const CStateManager& mgr, rstl::growable_reserved_vector< TUniqueId, 32 >& targets) const {
  if (mTargetId != kInvalidUniqueId) {
    targets.reserve_by_double_for_push_back_if_overflowed();
    targets.push_back(mTargetId);
  }
}

const CLineOfSightGOC* CCreatureTargetingGOC::GetLineOfSightGOC(const CStateManager& mgr) const {
  return CLineOfSightGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLineOfSightId));
}

void CCreatureTargetingGOC::SendTargetingScriptEvents(CStateManager& mgr) {
  NCreatureUtils::QueueScriptMsgsAndNotify(mTargetId != kInvalidUniqueId ? skSE_TargetAcquired : skSE_TargetLost, mgr,
                                           *this);
  if (!(mTargetLostEvent == NScriptMsg::skNoEvent)) {
    NCreatureUtils::QueueScriptMsgsAndNotify(mTargetLostEvent, mgr, *this);
    mTargetLostEvent = NScriptMsg::skNoEvent;
  }
  if (mTargetId != kInvalidUniqueId) {
    NScriptMsg::EScriptEvent acquired = NScriptMsg::skNoEvent;
    NScriptMsg::EScriptEvent lost = NScriptMsg::skNoEvent;
    if (TargetIsPlayer(mgr)) {
      acquired = skSE_PlayerTargetAcquired;
      lost = skSE_PlayerTargetLost;
    }
    if (!(acquired == NScriptMsg::skNoEvent)) {
      NCreatureUtils::QueueScriptMsgsAndNotify(acquired, mgr, *this);
      mTargetLostEvent = lost;
    }
  }
}

const rstl::vector< rstl::ncrc_ptr< ITargetPriorityCriterion > >*
CCreatureTargetingGOC::GetAlternateTargetPriorityCriteria(uint index) const {
  return index < uint(mAlternateCriteria.size()) ? &mAlternateCriteria[index] : nullptr;
}

void CCreatureTargetingGOC::HandleLockOnTargetChanged(CStateManager& mgr, rstl::optional_object< TUniqueId > target,
                                                      rstl::optional_object< TUniqueId > previous) {
  mLockOnTargetId = kInvalidUniqueId;
  if (target.valid()) {
    if (const CEntityGOC* const entity = EntityOf(mgr, *target)) {
      mLockOnTargetId = entity->GetUniqueId();
    }
  }
}

void CCreatureTargetingGOC::OnPlayerMountedStateChanged(CStateManager& mgr, bool mounted) {
  if (mounted && NGOCUtils::IsPlayer(mTargetId, mgr)) {
    ForgetTarget(mgr);
  }
}

void CCreatureTargetingGOC::RememberRecentTarget(const CStateManager& mgr, TUniqueId id) {
  if (id == kInvalidUniqueId || !(Properties< SLdrCreatureTargeting >().x158_ > 0.f)) {
    return;
  }
  const CEntityGOC* const entity = EntityOf(mgr, id);
  if (entity == nullptr) {
    return;
  }
  if (mRecentTargets.size() == skMostRemembered && !(mRecentTargets.find(id) != mRecentTargets.end())) {
    TRecentTargets::iterator oldest = mRecentTargets.end();
    float time = -FLT_MAX;
    for (TRecentTargets::iterator it = mRecentTargets.begin(); it != mRecentTargets.end(); ++it) {
      if (it->second.mTime > time) {
        time = it->second.mTime;
        oldest = it;
      }
    }
    mRecentTargets.erase(oldest);
  }
  SRecentTargetInfo& info = mRecentTargets[id];
  info.mTime = 0.f;
  info.mPosition = entity->Placement().mTranslation;
}

bool CCreatureTargetingGOC::IsTargetAlive(const CStateManager& mgr) const {
  if (mTargetId != kInvalidUniqueId) {
    if (const CEntityGOC* const target = GetTargetEntityGOC(mgr)) {
      return NActorTargeting::IsAlive(mgr, *target);
    }
  }
  return false;
}

TUniqueId CCreatureTargetingGOC::GetMostRecentTargetEntityGOCId(float time) const {
  TUniqueId id = mTargetId;
  if (id == kInvalidUniqueId) {
    for (TRecentTargets::const_iterator it = mRecentTargets.begin(); it != mRecentTargets.end(); ++it) {
      if (it->second.mTime <= time) {
        id = it->first;
        time = it->second.mTime;
      }
    }
  }
  return id;
}

void CCreatureTargetingGOC::ConnectDefaultLineOfSightFunctor(CStateManager& mgr) {
  if (CLineOfSightGOC* const sight = const_cast< CLineOfSightGOC* >(GetLineOfSightGOC(mgr))) {
    sight->PushGatherCheckedTargetsFunctor({this, &CCreatureTargetingGOC::GatherTargetsForLineOfSight});
    sight->TryUpdateHasLineOfSight(mgr, EAITaskScheduling(0));
  }
}

void CCreatureTargetingGOC::DisconnectDefaultLineOfSightFunctor(CStateManager& mgr) {
  if (CLineOfSightGOC* const sight = const_cast< CLineOfSightGOC* >(GetLineOfSightGOC(mgr))) {
    sight->PopGatherCheckedTargetsFunctor({this, &CCreatureTargetingGOC::GatherTargetsForLineOfSight});
  }
}

const CSteeringGOC* CCreatureTargetingGOC::GetSteeringComponent(const CStateManager& mgr) const {
  return CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId));
}

COMPONENT_CONSTRUCT(CCreatureTargetingGOC)
COMPONENT_SIZE(CCreatureTargetingGOC)
