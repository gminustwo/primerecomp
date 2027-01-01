#include "MetroidPrime/Components/CAngleCompareGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CPhaseRelayGOC.hpp"
#include "MetroidPrime/Components/CRealValueRelayGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAngleCompare.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealCompareActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealCompareEventCriteria.hpp"

static NScriptMsg::EScriptEvent skUnchanged = {0x9dd7cf6f};
static NScriptMsg::EScriptEvent skIncreasing = {0xa2e7dfb1};
static NScriptMsg::EScriptEvent skDecreasing = {0x60bee329};
static NScriptMsg::EScriptEvent skAtFrom = {0x43671708};
static NScriptMsg::EScriptEvent skAtTo = {0x6b082751};
static NScriptMsg::EScriptEvent skCompared = {0x53fb60bf};
static NScriptMsg::EScriptEvent skQueryTrue = {0x320f7bb};
static NScriptMsg::EScriptEvent skQueryFalse = {0xfc14a0ba};
static NScriptMsg::EScriptLink skPhaseRelay = {0x777bdbc1};
static NScriptMsg::EScriptLink skObject1 = {0x7698334b};
static NScriptMsg::EScriptLink skObject2 = {0xcb915ea9};
static NScriptMsg::EScriptLink skObject3 = {0x47f67e26};
static NScriptMsg::EScriptLink skObject4 = {0x36a3cf1d};
static NScriptMsg::EScriptLink skRealValueRelay = {0xb12f4e84};

static const NScriptMsg::EScriptEvent* const skChangeEvents[] = {&skUnchanged, &skIncreasing, &skDecreasing};

namespace {
// What an object of a direction is.
enum EObjectType { kOT_Self = 0, kOT_Player = 1, kOT_Camera = 2, kOT_Linked1 = 3, kOT_Linked4 = 6 };

inline bool Compare(int comparison, float value, float with) {
  switch (comparison) {
  case 0:
    return __builtin_fabsf(value - with) < 1.f;
  case 1:
    return !(__builtin_fabsf(value - with) < 1.f);
  case 2:
    return value > with && !(__builtin_fabsf(value - with) < 1.f);
  case 3:
    return value >= with || __builtin_fabsf(with - value) < 1.f;
  case 4:
    return value < with && !(__builtin_fabsf(value - with) < 1.f);
  case 5:
    return value <= with || __builtin_fabsf(with - value) < 1.f;
  }
  return false;
}

inline bool WentPast(float last, float angle, float value) {
  const float low = last < angle ? last : angle;
  if (!(value >= low || __builtin_fabsf(low - value) < 1.f)) {
    return false;
  }
  const float high = last < angle ? angle : last;
  return value <= high || __builtin_fabsf(high - value) < 1.f;
}
} // namespace

static CVector3f PositionOf(CStateManager& mgr, const CGameObjectComponent& self, int type, TUniqueId linked) {
  CVector3f position = CVector3f::skZeroVector;
  switch (type) {
  case kOT_Self:
    position = self.EntityGOC()->Placement().mTranslation;
    break;
  case kOT_Player:
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      position = player->Placement().mTranslation;
    }
    break;
  case kOT_Camera:
    position = mgr.DisplayManager()->GetCurrentCameraTransform(mgr).GetColumn(3);
    break;
  case 3:
  case 4:
  case 5:
  case 6: {
    const CGameObjectComponent* const component = mgr.ObjectManager().GetComponentById(linked);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      position = component->EntityGOC()->Placement().mTranslation;
    }
    break;
  }
  }
  return position;
}

// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] static CVector3f DirectionBetweenObjects(CStateManager& mgr, const CGameObjectComponent& self,
                                         NAngleCompare::SAngleCompareVector vector) {
  const CVector3f from = PositionOf(mgr, self, vector.mFrom, vector.mObject);
  const CVector3f to = PositionOf(mgr, self, vector.mTo, vector.mOtherObject);
  return to - from;
}

COMPONENT_CASTS_SOURCE(CAngleCompareGOC, 0xdae5d368)

CAngleCompareGOC::~CAngleCompareGOC() {}

COMPONENT_TYPE_SOURCE(CAngleCompareGOC, 0xdae5d368)

COMPONENT_INTERFACE_SOURCE(CAngleCompareGOC, 0xdae5d368)

void CAngleCompareGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xbc676e7:
    OnAction_QueryAngle(mgr, msg, PayloadOf< SLdrRealCompareActionPayload >(msg));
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
  case 0xe5e4af58:
    OnAction_ForceCheckForEvents(mgr, msg);
    break;
  }
}

CAngleCompareGOC::CAngleCompareGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAngleCompareGOC::Think)
, mPhaseRelay(kInvalidUniqueId)
, mRealValueRelay(kInvalidUniqueId)
, mFirst(Properties< SLdrAngleCompare >().x8_.mAngleCompareVectorType)
, mSecond(Properties< SLdrAngleCompare >().x14_.mAngleCompareVectorType)
, mAngle(0.f)
, mLastAngle(0.f)
, mChange(0) {}

void CAngleCompareGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (const CPhaseRelayGOC* const relay = GetPhaseRelayGOC(mgr)) {
    const_cast< CPhaseRelayGOC* >(relay)->SetExternallyDriven(mgr, CPhaseRelayGOC::EExternallyDriven(0),
                                                              CDataEnumValue::Invalid(), -1, CPhaseRelayGOC::TTags());
  }
  if (const CRealValueRelayGOC* const relay = GetRealValueRelayGOC(mgr)) {
    const_cast< CRealValueRelayGOC* >(relay)->SetExternallyDriven(mgr, CRealValueRelayGOC::EExternallyDriven(0), -1,
                                                                  CRealValueRelayGOC::TTags());
  }
}

void CAngleCompareGOC::OnAction_ForceCheckForEvents(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendEvents(mgr, kFCFE_Yes);
  }
}

void CAngleCompareGOC::OnAction_QueryAngle(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrRealCompareActionPayload& payload) {
  if (IsReallyActive()) {
    QueueScriptMsgs(Compare(payload.mRelationalOperator, mAngle, AsReal(payload.xc_)) ? skQueryTrue : skQueryFalse, mgr,
                    OriginatorOf(*this));
  }
}

inline float CAngleCompareGOC::MeasureAngle(CStateManager& mgr) {
  CalculateCompareVector(mgr, mFirst);
  CalculateCompareVector(mgr, mSecond);
  return CVector3f::GetAngleDiff(mFirst.mDirection, mSecond.mDirection) * 0.15915494f * 360.f;
}

void CAngleCompareGOC::Think(CStateManager& mgr, float dt) {
  if (!ShouldThink(mgr)) {
    mThinkSlot.SetActive(false);
    return;
  }
  CalculateAngle(mgr);
  SendEvents(mgr, kFCFE_No);
  UpdatePhase(mgr);
}

void CAngleCompareGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  InitializeCompareVector(mgr, mFirst, Properties< SLdrAngleCompare >().x8_);
  InitializeCompareVector(mgr, mSecond, Properties< SLdrAngleCompare >().x14_);
  if (IsReallyActive()) {
    mAngle = MeasureAngle(mgr);
    mLastAngle = mAngle;
    UpdatePhase(mgr);
  }
}

void CAngleCompareGOC::InitializeCompareVector(CStateManager& mgr, NAngleCompare::SAngleCompareVector& vector,
                                               const SLdrAngleCompareVector& properties) {
  static const NScriptMsg::EScriptLink* const skObjects[] = {&skObject1, &skObject2, &skObject3, &skObject4};
  vector.mType = properties.mAngleCompareVectorType;
  switch (vector.mType) {
  case 0:
    vector.mDirection = EntityGOC()->Placement().mTransform.GetColumn(2);
    break;
  case 1:
    vector.mDirection = CVector3f(0.f, 0.f, 1.f);
    break;
  case 2:
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      vector.mDirection = player->Placement().mTransform.GetColumn(2);
    }
    break;
  case 3:
    vector.mDirection = mgr.DisplayManager()->GetCurrentCameraTransform(mgr).GetColumn(2);
    break;
  case 4:
  case 5: {
    vector.mObject = FindLinkedObject(mgr.ObjectManager(), vector.mType == 4 ? skObject1 : skObject2);
    const CGameObjectComponent* const component = mgr.ObjectManager().GetComponentById(vector.mObject);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      vector.mDirection = component->EntityGOC()->Placement().mTransform.GetColumn(2);
    }
    break;
  }
  case 6: {
    if (int(properties.x4_) == int(properties.x8_)) {
      return;
    }
    vector.mFrom = properties.x4_;
    vector.mTo = properties.x8_;
    if (int(properties.x4_) >= kOT_Linked1 && int(properties.x4_) <= kOT_Linked4) {
      const TUniqueId id = FindLinkedObject(mgr.ObjectManager(), *skObjects[properties.x4_ - kOT_Linked1]);
      if (id != kInvalidUniqueId) {
        vector.mObject = id;
      }
    }
    if (int(properties.x8_) >= kOT_Linked1 && int(properties.x8_) <= kOT_Linked4) {
      const TUniqueId id = FindLinkedObject(mgr.ObjectManager(), *skObjects[properties.x8_ - kOT_Linked1]);
      if (id != kInvalidUniqueId) {
        vector.mOtherObject = id;
      }
    }
    vector.mDirection = DirectionBetweenObjects(mgr, *this, vector);
    break;
  }
  }
}

void CAngleCompareGOC::CalculateAngle(CStateManager& mgr) {
  const float angle = MeasureAngle(mgr);
  mLastAngle = mAngle;
  mAngle = angle;
}

void CAngleCompareGOC::UpdatePhase(CStateManager& mgr) {
  if (const CPhaseRelayGOC* const relay = GetPhaseRelayGOC(mgr)) {
    const SLdrAngleCompare& properties = Properties< SLdrAngleCompare >();
    const float from = AsReal(properties.x20_);
    const float to = properties.x24_;
    float phase = (CMath::FastMin(CMath::FastMax(from, mAngle), to) - from) / (to - from);
    if (properties.x28_) {
      phase = 1.f - phase;
    }
    const_cast< CPhaseRelayGOC* >(relay)->SetPhase(mgr, phase, OriginatorOf(*this), CDataEnumValue::Invalid(), -1,
                                                   CPhaseRelayGOC::TTags());
  }
  if (const CRealValueRelayGOC* const relay = GetRealValueRelayGOC(mgr)) {
    const_cast< CRealValueRelayGOC* >(relay)->SetRealValue(mgr, mAngle, OriginatorOf(*this), -1,
                                                           CRealValueRelayGOC::TTags());
  }
}

void CAngleCompareGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(active);
  mPhaseRelay = FindLinkedComponent(mgr.ObjectManager(), skPhaseRelay, EComponentInterfaceType(0x25d40ac3));
  if (const CPhaseRelayGOC* const relay = GetPhaseRelayGOC(mgr)) {
    const_cast< CPhaseRelayGOC* >(relay)->SetExternallyDriven(mgr, CPhaseRelayGOC::EExternallyDriven(active),
                                                              CDataEnumValue::Invalid(), -1, CPhaseRelayGOC::TTags());
  }
  mRealValueRelay = FindLinkedComponent(mgr.ObjectManager(), skRealValueRelay, EComponentInterfaceType(-0x2f56497e));
  if (const CRealValueRelayGOC* const relay = GetRealValueRelayGOC(mgr)) {
    const_cast< CRealValueRelayGOC* >(relay)->SetExternallyDriven(mgr, CRealValueRelayGOC::EExternallyDriven(active),
                                                                  -1, CRealValueRelayGOC::TTags());
  }
  if (active) {
    mAngle = MeasureAngle(mgr);
    mLastAngle = mAngle;
    UpdatePhase(mgr);
  }
}

void CAngleCompareGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (const CPhaseRelayGOC* const relay = GetPhaseRelayGOC(mgr)) {
    const_cast< CPhaseRelayGOC* >(relay)->SetExternallyDriven(mgr, CPhaseRelayGOC::EExternallyDriven(active),
                                                              CDataEnumValue::Invalid(), -1, CPhaseRelayGOC::TTags());
  }
  if (const CRealValueRelayGOC* const relay = GetRealValueRelayGOC(mgr)) {
    const_cast< CRealValueRelayGOC* >(relay)->SetExternallyDriven(mgr, CRealValueRelayGOC::EExternallyDriven(active),
                                                                  -1, CRealValueRelayGOC::TTags());
  }
}

void CAngleCompareGOC::SendEvents(CStateManager& mgr, EForceCheckForEvents force) {
  const int change = __builtin_fabsf(mLastAngle - mAngle) < 0.01f ? 0 : mLastAngle < mAngle ? 1 : 2;
  if (force == kFCFE_No) {
    if (change != mChange) {
      mChange = change;
      QueueScriptMsgs(*skChangeEvents[change], mgr);
    }
    if (mChange == 0) {
      return;
    }
  } else {
    mChange = change;
    QueueScriptMsgs(*skChangeEvents[change], mgr);
  }
  const SConnectionRange connections = GetConnectionRange(skCompared, ETypedefInterfaceType(-0x69979194));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    const SLdrRealCompareEventCriteria& criteria =
        static_cast< const SLdrRealCompareEventCriteria& >(*connection->mCriteria);
    const float value = AsReal(criteria.xc_);
    // Without force only a value that the angle went past, or came within a degree of, since the last time.
    if (force == kFCFE_No && !WentPast(mLastAngle, mAngle, value)) {
      continue;
    }
    if (Compare(criteria.mRelationalOperator, mAngle, value)) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
    }
  }
  const SLdrAngleCompare& properties = Properties< SLdrAngleCompare >();
  if (__builtin_fabsf(mAngle - AsReal(properties.x20_)) < 0.00001f) {
    QueueScriptMsgs(skAtFrom, mgr);
  } else if (__builtin_fabsf(mAngle - properties.x24_) < 0.00001f) {
    QueueScriptMsgs(skAtTo, mgr);
  }
}

bool CAngleCompareGOC::ShouldThink(const CStateManager& mgr) const {
  return GetPhaseRelayGOC(mgr) != nullptr || GetRealValueRelayGOC(mgr) != nullptr || GetConnections().size() > 0;
}

const CPhaseRelayGOC* CAngleCompareGOC::GetPhaseRelayGOC(const CStateManager& mgr) const {
  return CPhaseRelayGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhaseRelay));
}

const CRealValueRelayGOC* CAngleCompareGOC::GetRealValueRelayGOC(const CStateManager& mgr) const {
  return CRealValueRelayGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mRealValueRelay));
}

void CAngleCompareGOC::CalculateCompareVector(CStateManager& mgr, NAngleCompare::SAngleCompareVector& vector) {
  const CEntityGOC* entity = nullptr;
  switch (vector.mType) {
  case 0:
    entity = EntityGOC();
    break;
  case 1:
    return;
  case 2:
    entity = mgr.GameData()->GetPlayer();
    break;
  case 3:
    vector.mDirection = mgr.DisplayManager()->GetCurrentCameraTransform(mgr).GetColumn(2);
    return;
  case 4:
  case 5: {
    const CGameObjectComponent* const component = mgr.ObjectManager().GetComponentById(vector.mObject);
    if (component == nullptr) {
      return;
    }
    entity = component->EntityGOC();
    break;
  }
  case 6:
    vector.mDirection = DirectionBetweenObjects(mgr, *this, vector);
    return;
  }
  if (entity != nullptr) {
    vector.mDirection = entity->Placement().mTransform.GetColumn(2);
  }
}

COMPONENT_CONSTRUCT(CAngleCompareGOC)
COMPONENT_SIZE(CAngleCompareGOC)
