#include "MetroidPrime/Components/CApplyDamageGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrApplyDamage.hpp"
#include "MetroidPrime/ScriptLoader/SLdrApplyDamageAlongPathActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageInfoPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRespondToDamageResultEventCriteria.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"

static NScriptMsg::EScriptEvent skApplied = {0xf65b70ca};
static NScriptMsg::EScriptLink skDamageSource = {0x29a2873d};
static NScriptMsg::EScriptLink skPathControl = {0xe703b6d3};

// The results as the level's data numbers them.
static const int skResultNumbers[] = {0, 1, 2, 4, 3, 3, 3};

COMPONENT_CASTS_SOURCE(CApplyDamageGOC, 0x3175df36)

COMPONENT_TYPE_SOURCE(CApplyDamageGOC, 0x3175df36)

COMPONENT_INTERFACE_SOURCE(CApplyDamageGOC, 0x3175df36)

void CApplyDamageGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x54734d8e:
    OnAction_ResetDamageInfoToDefault(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x814d3077:
    OnAction_OverrideDamageInfo(mgr, msg, PayloadOf< SLdrDamageInfoPayload >(msg));
    break;
  case 0x83e5dc15:
    OnAction_DamageWorldExcludeOriginator(mgr, msg);
    break;
  case 0xa761598a:
    OnAction_ClearExcludedEntitiesList(mgr, msg);
    break;
  case 0xb34890cd:
    OnAction_DamageWorldAlongPath(mgr, msg, PayloadOf< SLdrApplyDamageAlongPathActionPayload >(msg));
    break;
  case 0xbbf2bb14:
    OnAction_DamageWorld(mgr, msg);
    break;
  case 0xe6c95e41:
    OnAction_DamageOriginator(mgr, msg);
    break;
  }
}

void CApplyDamageGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CApplyDamageGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CApplyDamageGOC::CApplyDamageGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CApplyDamageGOC::Think)
, mDamageInfo(Properties< SLdrApplyDamage >().x8_)
, mDirectDamageInfo(Properties< SLdrApplyDamage >().xe8_)
, mPathControl(kInvalidUniqueId)
, mAppliedCallback()
, mModifyDamageInfo()
, mPathDistance(0.f)
, mPathSpeed(200.f)
, mPathDirection(-1)
, mDamageInfoChanged(false) {
  SetDamageOriginatorId(GetUniqueId());
}

CApplyDamageGOC::~CApplyDamageGOC() {}

inline void CApplyDamageGOC::SetDamageInfo(const SLdrDamageInfo& properties) {
  mDamageInfo.MoveFrom(CDamageInfo(properties));
  SetDamageOriginatorId(GetUniqueId());
}

inline TUniqueId CApplyDamageGOC::FindDamageSource(CStateManager& mgr) const {
  const TUniqueId source =
      FindLinkedObject_if(mgr.ObjectManager(), skDamageSource, NEntityUtils::CIsActiveEntityPredicate());
  return kInvalidUniqueId == source ? GetUniqueId() : source;
}

inline bool CApplyDamageGOC::DoesDamage() const {
  return mDamageInfo.HasDamageTypes() || mDamageInfo.GetDamageOverTime().valid() ||
         (mDamageInfo.GetSourceFlags() & 1) != 0;
}

inline void CApplyDamageGOC::ForgetExcluded() {
  if (!Properties< SLdrApplyDamage >().x1cb_) {
    mExcluded.clear();
  }
}

inline void CApplyDamageGOC::Exclude(TUniqueId id) {
  if (kInvalidUniqueId != id && rstl::find(mExcluded.begin(), mExcluded.end(), id) == mExcluded.end()) {
    mExcluded.push_back(id);
  }
}

void CApplyDamageGOC::OnAction_DamageOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  const TUniqueId target = msg.GetOriginator().mId;
  if (target != kInvalidUniqueId) {
    ForgetExcluded();
    ApplyDamage(mgr, target, mExcluded, rstl::optional_object< CTransform4f >(), NDamageUtil::TDamageCallback());
  }
}

void CApplyDamageGOC::OnAction_DamageWorld(CStateManager& mgr, const CScriptMsg& msg) {
  ForgetExcluded();
  ApplyDamage(mgr, kInvalidUniqueId, mExcluded, rstl::optional_object< CTransform4f >(),
              NDamageUtil::TDamageCallback());
}

void CApplyDamageGOC::OnAction_DamageWorldExcludeOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  const TUniqueId originator = msg.GetOriginator().mId;
  ForgetExcluded();
  Exclude(originator);
  ApplyDamage(mgr, kInvalidUniqueId, mExcluded, rstl::optional_object< CTransform4f >(),
              NDamageUtil::TDamageCallback());
}

void CApplyDamageGOC::OnAction_DamageWorldAlongPath(CStateManager& mgr, const CScriptMsg& msg,
                                                    const SLdrApplyDamageAlongPathActionPayload& payload) {
  if (IsReallyActive()) {
    const CPathControlGOC* const path =
        CPathControlGOC::CastToConstPtr(mgr.ObjectManager().GetComponentById(mPathControl));
    if (path != nullptr) {
      mExcluded.clear();
      mPathDistance = payload.mSplineAdvancementDirection == 1 ? 0.f : path->GetSpline().GetLength();
      mPathSpeed = payload.x8_;
      mPathDirection = payload.mSplineAdvancementDirection;
      mThinkSlot.SetActive(true);
    }
  }
}

void CApplyDamageGOC::OnAction_OverrideDamageInfo(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrDamageInfoPayload& payload) {
  if (IsReallyActive()) {
    SetDamageInfo(payload.mDamageInfo);
    mDamageInfoChanged = true;
  }
}

void CApplyDamageGOC::OnAction_ResetDamageInfoToDefault(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetDamageInfo(Properties< SLdrApplyDamage >().x8_);
    mDamageInfoChanged = false;
  }
}

void CApplyDamageGOC::OnAction_ClearExcludedEntitiesList(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mExcluded.clear();
  }
}

void CApplyDamageGOC::Think(CStateManager& mgr, float dt) {
  const CPathControlGOC* const path =
      CPathControlGOC::CastToConstPtr(mgr.ObjectManager().GetComponentById(mPathControl));
  if (path != nullptr) {
    const TUniqueId source = FindDamageSource(mgr);
    const float step = mPathDirection == 1 ? mPathSpeed * dt : -(mPathSpeed * dt);
    const float length = path->GetSpline().GetLength();
    const float to = CMath::FastMin(CMath::FastMax(0.f, mPathDistance + step), length);
    NDamageUtil::ApplyDamageToWorld(mgr, source, mExcluded, mDamageInfo, path->GetSpline(), mPathDistance, to,
                                    NDamageUtil::TDamageCallback(this, &CApplyDamageGOC::HandleAppliedDamage_Exclude));
    mPathDistance += step;
    if (!(mPathDistance <= 0.f || mPathDistance >= path->GetSpline().GetLength())) {
      return;
    }
  }
  mThinkSlot.SetActive(false);
  mPathDirection = -1;
}

void CApplyDamageGOC::SetDamageOriginatorId(TUniqueId id) {
  mDamageInfo.SetOriginatorId(id);
  mDirectDamageInfo.SetOriginatorId(id);
}

void CApplyDamageGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityLoaded_SharedWithGenerationReset(mgr);
}

void CApplyDamageGOC::EntityLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  mPathControl = FindLinkedComponent(mgr.ObjectManager(), skPathControl, EComponentInterfaceType(-0xfdbf2dd));
}

// The object's one touch has to look for what damages it, unless the level says otherwise.
void CApplyDamageGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrApplyDamage >().x1cc_) {
    return;
  }
  rstl::vector< TUniqueId > ids;
  EntityGOC()->GetAllComponentsByInterfaceType(mgr.ObjectManager(), EComponentInterfaceType(0x3f069be4), ids);
  if (ids.size() == 1) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(ids[0]);
    if (component != nullptr && component->GetInterfaceType() == EComponentInterfaceType(0x3f069be4)) {
      ITouchableGOC* const touchable = static_cast< ITouchableGOC* >(component);
      touchable->SelfTouchTags().TrySetBitValue(mgr.TouchManager()->GetApplyDamageTag(), true);
      touchable->TouchedByTagsOnOther().TrySetBitValue(mgr.TouchManager()->GetDamageTag(), true);
    }
  }
}

NGeneration::EResetResult CApplyDamageGOC::ResetForGeneration(CStateManager& mgr,
                                                              const NGeneration::SGenerateOptions& options) {
  if (mDamageInfoChanged) {
    SetDamageInfo(Properties< SLdrApplyDamage >().x8_);
    mDamageInfoChanged = false;
  }
  SetDamageOriginatorId(GetUniqueId());
  mExcluded.clear();
  mPathDirection = -1;
  EntityLoaded_SharedWithGenerationReset(mgr);
  return NGeneration::kRR_Ready;
}

void CApplyDamageGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && mPathDirection != -1);
}

void CApplyDamageGOC::ApplyDamage(CStateManager& mgr, TUniqueId target, TUniqueId attacker,
                                  rstl::optional_object< CTransform4f > xf) {
  ForgetExcluded();
  Exclude(attacker);
  ApplyDamage(mgr, target, mExcluded, xf, NDamageUtil::TDamageCallback());
}

void CApplyDamageGOC::ApplyDamage(CStateManager& mgr, TUniqueId target,
                                  const rstl::growable_reserved_vector< TUniqueId, 32 >& ignored,
                                  rstl::optional_object< CTransform4f > xf,
                                  const TFunctorR< void, CStateManager&, const CDamageResult& >& callback) {
  if (IsReallyActive()) {
    if (mDamageInfo.HasDamageTypes() || Properties< SLdrApplyDamage >().x1ca_ ||
        mDamageInfo.GetDamageOverTime().valid() || (mDamageInfo.GetSourceFlags() & 1) != 0) {
      const TUniqueId source = FindDamageSource(mgr);
      if (mModifyDamageInfo) {
        mModifyDamageInfo(mgr, target, mDamageInfo);
        mDamageInfoChanged = true;
      }
      SetOptionalDamageOriginatorTransform(xf);
      mDamageInfo.SetX149(Properties< SLdrApplyDamage >().x1ca_);
      mAppliedCallback = callback;
      const NDamageUtil::TDamageCallback applied =
          Properties< SLdrApplyDamage >().x1cb_
              ? NDamageUtil::TDamageCallback(this, &CApplyDamageGOC::HandleAppliedDamage_Exclude)
              : NDamageUtil::TDamageCallback(this, &CApplyDamageGOC::HandleAppliedDamage_Common);
      if (kInvalidUniqueId == target) {
        NDamageUtil::ApplyDamageToWorld(mgr, source, ignored, mDamageInfo, applied);
      } else if (!Properties< SLdrApplyDamage >().x1c8_) {
        NDamageUtil::ApplyDamage(mgr, source, target, mDamageInfo, applied, ignored);
      } else {
        NDamageUtil::ApplyDamage(mgr, source, target, mDirectDamageInfo, mDamageInfo, applied, ignored);
      }
    }
    if (Properties< SLdrApplyDamage >().x1c9_) {
      mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
    }
  }
  mAppliedCallback = NDamageUtil::TDamageCallback();
}

void CApplyDamageGOC::SetOptionalDamageOriginatorTransform(rstl::optional_object< CTransform4f > xf) {
  mDamageInfo.SetTransform(xf);
  mDirectDamageInfo.SetTransform(xf);
}

void CApplyDamageGOC::HandleAppliedDamage_Common(CStateManager& mgr, const CDamageResult& result) {
  if (mAppliedCallback) {
    mAppliedCallback(mgr, result);
  }
  const SConnectionRange connections = GetConnectionRange(skApplied, ETypedefInterfaceType(-0x3d066b87));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    const SLdrRespondToDamageResultEventCriteria& criteria =
        static_cast< const SLdrRespondToDamageResultEventCriteria& >(*connection->mCriteria);
    if (criteria.xc_ || skResultNumbers[result.mResult] == criteria.mDamageResult) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                       OriginatorOf(*this));
    }
  }
}

void CApplyDamageGOC::HandleAppliedDamage_Exclude(CStateManager& mgr, const CDamageResult& result) {
  HandleAppliedDamage_Common(mgr, result);
  if (result.mResult == CDamageResult::kR_Damaged && result.mTargetId != kInvalidUniqueId) {
    mExcluded.reserve_by_double_for_push_back_if_overflowed();
    mExcluded.push_back(result.mTargetId);
  }
}

void CApplyDamageGOC::ApplyDamageDirectly(CStateManager& mgr, TUniqueId target,
                                          rstl::optional_object< CTransform4f > xf) {
  if (IsReallyActive()) {
    if (DoesDamage()) {
      SetOptionalDamageOriginatorTransform(xf);
      if (kInvalidUniqueId != target) {
        NDamageUtil::ApplyDamageDirectly(mgr, GetUniqueId(), target,
                                         Properties< SLdrApplyDamage >().x1c8_ ? mDirectDamageInfo : mDamageInfo,
                                         NDamageUtil::TDamageCallback());
      }
    }
    if (Properties< SLdrApplyDamage >().x1c9_) {
      mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
    }
  }
}

void CApplyDamageGOC::SetModifyDamageInfoFunctor(
    const TFunctorR< void, CStateManager&, const TUniqueId, CDamageInfo& >& functor) {
  mModifyDamageInfo = functor;
}

COMPONENT_CONSTRUCT(CApplyDamageGOC)
COMPONENT_SIZE(CApplyDamageGOC)
