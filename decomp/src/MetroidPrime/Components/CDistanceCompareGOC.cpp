#include "MetroidPrime/Components/CDistanceCompareGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDistanceCompare.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDistanceComparePayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealCompareEventCriteria.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Nearer = {0x3a830599};
static const NScriptMsg::EScriptEvent skSE_Same = {0xe2a3d283};
static const NScriptMsg::EScriptEvent skSE_Farther = {0x00d1868a};
static const NScriptMsg::EScriptEvent skSE_ClosestOfGroup = {0x7a1a7ca8};
static const NScriptMsg::EScriptEvent skSE_FarthestOfGroup = {0xc9a6961a};
static const NScriptMsg::EScriptEvent skSE_DistanceReached = {0xf2959b3e};
static const NScriptMsg::EScriptLink skFromLink = {0xde24917c};
static const NScriptMsg::EScriptLink skToLink = {0x531e6d56};
static const NScriptMsg::EScriptLink skPhaseLink = {0xa0f881d6};
static const NScriptMsg::EScriptLink skRealValueLink = {0x95cfb497};
static const NScriptMsg::EScriptLink skEndLink = {0xec1fe22c};
static const NScriptMsg::EScriptLink skStartLink = {0x1bea64aa};
static const float skSameDistance = 0.05f;

static inline bool IsSame(float a, float b) { return __builtin_fabsf(a - b) < skSameDistance; }
static inline bool IsSameOrMore(float a, float b) { return a >= b || IsSame(a, b); }
static inline bool IsSameOrLess(float a, float b) { return a <= b || IsSame(a, b); }
static inline bool IsMore(float a, float b) { return a > b && !IsSame(a, b); }
static inline bool IsLess(float a, float b) { return a < b && !IsSame(a, b); }

COMPONENT_CASTS_SOURCE(CDistanceCompareGOC, 0x46033f8d)

CDistanceCompareGOC::CDistanceCompareGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CDistanceCompareGOC::Think)
, mOriginator(GetUniqueId())
, mFromTransformChangedSlot(*this, &CDistanceCompareGOC::ConnectionTransformsChanged)
, mToTransformChangedSlot(*this, &CDistanceCompareGOC::ConnectionTransformsChanged)
, mFromId(kInvalidUniqueId)
, mToId(kInvalidUniqueId)
, mStartId(kInvalidUniqueId)
, mEndId(kInvalidUniqueId)
, mDistanceSquared(0.f)
, mTransformChanged(false) {}

COMPONENT_TYPE_SOURCE(CDistanceCompareGOC, 0x46033f8d)

COMPONENT_INTERFACE_SOURCE(CDistanceCompareGOC, 0x46033f8d)

void CDistanceCompareGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x269a8b6d:
    OnAction_SetOriginatorAsCompareFromObject(mgr, msg);
    break;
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
  case 0x728dc582:
    OnAction_QueryDistance(mgr, msg, PayloadOf< SLdrDistanceComparePayload >(msg));
    break;
  case 0xaa5980c6:
    OnAction_SetOriginatorAsCompareToObject(mgr, msg);
    break;
  }
}

void CDistanceCompareGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

CDistanceCompareGOC::~CDistanceCompareGOC() {}

void CDistanceCompareGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mPhaseUtil.reset();
  }
  if (mRealValueUtil.get() != nullptr) {
    mRealValueUtil->SetUseExternalTimeOnCachedEntries(mgr, false, -1, CRealValueDriverUtil::TTags());
    mRealValueUtil.reset();
  }
  mThinkSlot.Disconnect();
  mFromTransformChangedSlot.Disconnect();
  mToTransformChangedSlot.Disconnect();
}

void CDistanceCompareGOC::OnAction_QueryDistance(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrDistanceComparePayload& payload) {
  if (IsReallyActive()) {
    const float distance = AsReal(payload.x8_);
    const float squared = distance * distance;
    QueueScriptMsgs(squared > mDistanceSquared    ? skSE_Nearer
                    : squared == mDistanceSquared ? skSE_Same
                                                  : skSE_Farther,
                    mgr);
  }
}

void CDistanceCompareGOC::OnAction_SetOriginatorAsCompareFromObject(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mFromId != msg.GetOriginator().mId) {
    mFromId = msg.GetOriginator().mId;
    CreateTransformUpdateHandle(mgr, mFromId, kCS_From);
    CalculateDistanceAndUpdatePhase(mgr);
  }
}

void CDistanceCompareGOC::OnAction_SetOriginatorAsCompareToObject(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mToId != msg.GetOriginator().mId) {
    mToId = msg.GetOriginator().mId;
    CreateTransformUpdateHandle(mgr, mToId, kCS_To);
    CalculateDistanceAndUpdatePhase(mgr);
  }
}

void CDistanceCompareGOC::Think(CStateManager& mgr, float dt) {
  if (mTransformChanged) {
    CalculateDistanceAndUpdatePhase(mgr);
    mTransformChanged = false;
  }
}

void CDistanceCompareGOC::ConnectionTransformsChanged(const CEntityGOC& entity) { mTransformChanged = true; }

static CCreatureTargetingGOC* TargetingOf(CStateManager& mgr, TUniqueId id) {
  if (CGameObjectComponent* object = mgr.ObjectManager().ComponentById(id)) {
    if (CEntityGOC* entity = object->EntityGOC()) {
      const TUniqueId targetingId = entity->GetFirstComponentByComponentType(EGOComponentType(0x2095a979));
      if (targetingId != kInvalidUniqueId) {
        return static_cast< CCreatureTargetingGOC* >(mgr.ObjectManager().ComponentById(targetingId));
      }
    }
  }
  return nullptr;
}

void CDistanceCompareGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mFromId = GetComparisonObject(mgr, NDistanceCompareGOC::EObjectType(Properties< SLdrDistanceCompare >().xc_), kCS_From);
  mToId = GetComparisonObject(mgr, NDistanceCompareGOC::EObjectType(Properties< SLdrDistanceCompare >().x10_), kCS_To);
  if (Properties< SLdrDistanceCompare >().xc_ == NDistanceCompareGOC::kOT_TargetOfLinked) {
    if (CCreatureTargetingGOC* targeting = TargetingOf(mgr, mToId)) {
      targeting->ConnectOnTargetChanged(
          TFunctorR< void, CStateManager&, const TUniqueId >(this, &CDistanceCompareGOC::OnToTargetChanged));
    }
  } else if (Properties< SLdrDistanceCompare >().x10_ == NDistanceCompareGOC::kOT_TargetOfLinked) {
    if (CCreatureTargetingGOC* targeting = TargetingOf(mgr, mFromId)) {
      targeting->ConnectOnTargetChanged(
          TFunctorR< void, CStateManager&, const TUniqueId >(this, &CDistanceCompareGOC::OnFromTargetChanged));
    }
  }
  mStartId = GetLinkedDistanceObject(mgr, kLT_Start);
  mEndId = GetLinkedDistanceObject(mgr, kLT_End);
  RebuildDriverUtils(mgr);
  CreateTransformUpdateHandle(mgr, mFromId, kCS_From);
  CreateTransformUpdateHandle(mgr, mToId, kCS_To);
  CalculateDistanceAndUpdatePhase(mgr);
}

TUniqueId CDistanceCompareGOC::GetComparisonObject(const CStateManager& mgr, NDistanceCompareGOC::EObjectType type,
                                                   EComparisonSide side) const {
  switch (type) {
  case NDistanceCompareGOC::kOT_Self:
    return GetEntityUniqueId();
  case NDistanceCompareGOC::kOT_Player:
    if (const CEntityGOC* player = mgr.GameData()->GetPlayer()) {
      return player->GetUniqueId();
    }
    break;
  case NDistanceCompareGOC::kOT_Linked:
    return FindLinkedObject(mgr.GetObjectManager(), side == kCS_From ? skFromLink : skToLink);
  case NDistanceCompareGOC::kOT_TargetOfLinked: {
    const TUniqueId id = FindLinkedObject(mgr.GetObjectManager(), side == kCS_From ? skToLink : skFromLink);
    if (const CGameObjectComponent* object = mgr.GetObjectManager().GetComponentById(id)) {
      if (const CEntityGOC* entity = object->EntityGOC()) {
        return NActorTargeting::GetTargetOfEntity(mgr, *entity);
      }
    }
    break;
  }
  }
  return kInvalidUniqueId;
}

void CDistanceCompareGOC::OnToTargetChanged(CStateManager& mgr, TUniqueId id) {
  mToId = id;
  CreateTransformUpdateHandle(mgr, mToId, kCS_To);
}

// The game changes the same side here.
void CDistanceCompareGOC::OnFromTargetChanged(CStateManager& mgr, TUniqueId id) {
  mToId = id;
  CreateTransformUpdateHandle(mgr, mToId, kCS_To);
}

TUniqueId CDistanceCompareGOC::GetLinkedDistanceObject(const CStateManager& mgr, ELinkType type) const {
  ELdrDistanceCompareDistanceType distanceType;
  if (type == kLT_End) {
    distanceType = Properties< SLdrDistanceCompare >().x1c_;
  } else if (type == kLT_Start) {
    distanceType = Properties< SLdrDistanceCompare >().x14_;
  } else {
    return kInvalidUniqueId;
  }
  if (distanceType != 1) {
    return kInvalidUniqueId;
  }
  return FindOneLinkedObject(mgr.GetObjectManager(), type == kLT_End ? skEndLink : skStartLink);
}

void CDistanceCompareGOC::RebuildDriverUtils(CStateManager& mgr) {
  if (HasLinkedObject(mgr.GetObjectManager(), skPhaseLink)) {
    if (mPhaseUtil.get() == nullptr) {
      mPhaseUtil.reset(NEW CPhaseDriverUtil());
    }
    mPhaseUtil->ClearCachedEntries();
    mPhaseUtil->AddCacheEntriesByLink(mgr, *this, skPhaseLink);
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(mgr), OriginatorOf(*this), -1,
                                          CPhaseDriverUtil::TTags());
    }
  } else if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
  if (HasLinkedObject(mgr.GetObjectManager(), skRealValueLink)) {
    if (mRealValueUtil.get() == nullptr) {
      mRealValueUtil.reset(NEW CRealValueDriverUtil());
    }
    mRealValueUtil->ClearCachedEntries();
    mRealValueUtil->AddCacheEntriesByLink(mgr, *this, skRealValueLink);
    if (IsReallyActive()) {
      mRealValueUtil->SetUseExternalTimeOnCachedEntries(mgr, true, -1, CRealValueDriverUtil::TTags());
      mRealValueUtil->ResetCachedEntries(mgr, *this, CRealValueDriverUtil::TTags());
      mRealValueUtil->SetRealValueOnCachedEntries(mgr, CMath::SqrtF(mDistanceSquared), OriginatorOf(*this), -1,
                                                  CRealValueDriverUtil::TTags());
    }
  } else if (mRealValueUtil.get() != nullptr) {
    mRealValueUtil->SetUseExternalTimeOnCachedEntries(mgr, false, -1, CRealValueDriverUtil::TTags());
  }
}

void CDistanceCompareGOC::CreateTransformUpdateHandle(CStateManager& mgr, const TUniqueId& id, EComparisonSide side) {
  if (CGameObjectComponent* object = mgr.ObjectManager().ComponentById(id)) {
    if (CEntityGOC* entity = object->EntityGOC()) {
      entity->TransformSignal().Connect(side == kCS_From ? mFromTransformChangedSlot : mToTransformChangedSlot);
    }
  }
}

void CDistanceCompareGOC::CalculateDistanceAndUpdatePhase(CStateManager& mgr) {
  CGameObjectComponent* from = mgr.ObjectManager().ComponentById(mFromId);
  if (from == nullptr || from->EntityGOC() == nullptr) {
    return;
  }
  CGameObjectComponent* to = mgr.ObjectManager().ComponentById(mToId);
  if (to == nullptr || to->EntityGOC() == nullptr) {
    return;
  }
  CVector3f delta =
      to->EntityGOC()->Placement().mTranslation - from->EntityGOC()->Placement().mTranslation;
  switch (Properties< SLdrDistanceCompare >().mDistanceCompareAxis) { // the names of the values aren't known
  case 1:
    delta.SetY(0.f);
    break;
  case 2:
    delta.SetZ(0.f);
    break;
  case 3:
    delta.SetX(0.f);
    break;
  case 4:
    delta.SetY(0.f);
    delta.SetZ(0.f);
    break;
  case 5:
    delta.SetX(0.f);
    delta.SetY(0.f);
    break;
  case 6:
    delta.SetX(0.f);
    delta.SetZ(0.f);
    break;
  }
  const float squared = delta.MagSquared();
  const float squaredBefore = mDistanceSquared;
  if (squared == squaredBefore) {
    return;
  }
  mDistanceSquared = squared;
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(mgr), mOriginator, -1, CPhaseDriverUtil::TTags());
  }
  if (mRealValueUtil.get() != nullptr) {
    mRealValueUtil->SetRealValueOnCachedEntries(mgr, FastSqrtF(mDistanceSquared), mOriginator, -1,
                                                CRealValueDriverUtil::TTags());
  }
  const SConnectionRange connections = GetConnectionRange(skSE_DistanceReached, ETypedefInterfaceType(0x96686e6c));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  if (it != end) {
    const float distance = FastSqrtF(squared);
    const float before = FastSqrtF(squaredBefore);
    const float nearest = before < distance ? before : distance;
    const float farthest = before < distance ? distance : before;
    do {
      const SLdrRealCompareEventCriteria& criteria =
          static_cast< const SLdrRealCompareEventCriteria& >(*it->mCriteria);
      const float value = AsReal(criteria.xc_);
      if (IsSameOrMore(value, nearest) && IsSameOrLess(value, farthest)) { // came past it
        bool send = false;
        switch (criteria.mRelationalOperator) { // names of the values aren't known
        case 0:
          send = IsSame(distance, value);
          break;
        case 1:
          send = !IsSame(distance, value);
          break;
        case 2:
          send = IsMore(distance, value);
          break;
        case 3:
          send = IsSameOrMore(distance, value);
          break;
        case 4:
          send = IsLess(distance, value);
          break;
        case 5:
          send = IsSameOrLess(distance, value);
          break;
        }
        if (send) {
          QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                           NScriptMsg::SOriginator(GetEntityUniqueId()));
        }
      }
      ++it;
    } while (it != end);
  }
}

float CDistanceCompareGOC::GetPhase(const CStateManager& mgr) const {
  float startDistance = -1.f;
  if (Properties< SLdrDistanceCompare >().x14_ == 1) {
    if (const CGameObjectComponent* object = mgr.GetObjectManager().GetComponentById(mStartId)) {
      if (const CEntityGOC* entity = object->EntityGOC()) {
        startDistance = (entity->Placement().mTranslation - EntityGOC()->Placement().mTranslation).Magnitude();
      }
    }
  } else if (Properties< SLdrDistanceCompare >().x14_ == 0) {
    startDistance = AsReal(Properties< SLdrDistanceCompare >().x18_);
  }
  float endDistance = -1.f;
  if (Properties< SLdrDistanceCompare >().x1c_ == 1) {
    if (const CGameObjectComponent* object = mgr.GetObjectManager().GetComponentById(mEndId)) {
      if (const CEntityGOC* entity = object->EntityGOC()) {
        endDistance = (entity->Placement().mTranslation - EntityGOC()->Placement().mTranslation).Magnitude();
      }
    }
  } else if (Properties< SLdrDistanceCompare >().x1c_ == 0) {
    endDistance = Properties< SLdrDistanceCompare >().x20_;
  }
  float phase = 0.f;
  if (!(__builtin_fabsf(endDistance - startDistance) < 1e-05f)) {
    phase = (CMath::SqrtF(mDistanceSquared) - startDistance) / (endDistance - startDistance);
  }
  return endDistance > startDistance ? CMath::Clamp(0.f, phase, 1.f) : 1.f;
}

void CDistanceCompareGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (active) {
    if (mPhaseUtil.get() != nullptr) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(mgr), msg.GetOriginator(), -1,
                                          CPhaseDriverUtil::TTags());
    }
    if (mRealValueUtil.get() != nullptr) {
      mRealValueUtil->SetUseExternalTimeOnCachedEntries(mgr, true, -1, CRealValueDriverUtil::TTags());
      mRealValueUtil->SetRealValueOnCachedEntries(mgr, FastSqrtF(mDistanceSquared), msg.GetOriginator(), -1,
                                                  CRealValueDriverUtil::TTags());
    }
    CalculateDistanceAndUpdatePhase(mgr);
  } else {
    if (mPhaseUtil.get() != nullptr) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    }
    if (mRealValueUtil.get() != nullptr) {
      mRealValueUtil->SetUseExternalTimeOnCachedEntries(mgr, false, -1, CRealValueDriverUtil::TTags());
    }
  }
}

void CDistanceCompareGOC::SendGroupComparisonMessage(CStateManager& mgr,
                                                     NDistanceCompareGOC::EGroupComparisonResult result) {
  if (IsReallyActive()) {
    QueueScriptMsgs(result == NDistanceCompareGOC::kGCR_Closest ? skSE_ClosestOfGroup : skSE_FarthestOfGroup, mgr);
  }
}

COMPONENT_CONSTRUCT(CDistanceCompareGOC)
COMPONENT_SIZE(CDistanceCompareGOC)
