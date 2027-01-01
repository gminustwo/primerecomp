#include "MetroidPrime/Components/CScriptedMotionGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueLinkData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCoordinateSpaceBundle.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionActionPayloadWithTag.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionReachedTimeEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionReachedTimeEventCriteriaWithTag.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestampActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestampActionPayloadWithTag.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionTimestamp/IScriptedMotionTimestamp.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"

// Names of events, links and values are guesses.
static const NScriptMsg::EScriptEvent skSE_ReachedStart = {0x25e0fecf};
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0x23756b50};
static const NScriptMsg::EScriptEvent skSE_ReachedTime = {0x9b22125a};
static const NScriptMsg::EScriptEvent skSE_MovesForward = {0x10f0f778};
static const NScriptMsg::EScriptEvent skSE_MovesInReverse = {0x92531f65};
static const NScriptMsg::EScriptEvent skSE_MovesBothWays = {0xcb047e07};
static const NScriptMsg::EScriptEvent skSE_ChangedDirection = {0xd30722f0};
static const NScriptMsg::EScriptEvent skSE_TrackStarted = {0x6b0acf1e};
static const NScriptMsg::EScriptEvent skSE_TrackStopped = {0x72510078};
static const NScriptMsg::EScriptEvent skSE_TrackReachedStart = {0x806a51d6};
static const NScriptMsg::EScriptEvent skSE_TrackReachedEnd = {0x2cb3e8cc};
static const NScriptMsg::EScriptEvent skSE_TrackReachedTime = {0x7b4480cc};
static const NScriptMsg::EScriptEvent skSE_TrackMovesForward = {0xfbdade6d};
static const NScriptMsg::EScriptEvent skSE_TrackMovesInReverse = {0x67b3cc12};
static const NScriptMsg::EScriptEvent skSE_TrackMovesBothWays = {0x6b7ab818};
static const NScriptMsg::EScriptEvent skSE_TrackChangedDirection = {0x886751f1};
static const NScriptMsg::EScriptEvent skSE_ControlStarted = {0xf5ba3a0e};
static const NScriptMsg::EScriptEvent skSE_ControlStopped = {0x637ab68b};
static const NScriptMsg::EScriptEvent skSE_ControlReachedStart = {0xf8466677};
static const NScriptMsg::EScriptEvent skSE_ControlReachedEnd = {0x8128e5bf};
static const NScriptMsg::EScriptEvent skSE_ControlReachedTime = {0x31688ccf};
static const NScriptMsg::EScriptEvent skSE_ControlMovesForward = {0x22cc9f9f};
static const NScriptMsg::EScriptEvent skSE_ControlMovesInReverse = {0x41aaacf3};
static const NScriptMsg::EScriptEvent skSE_ControlChangedDirection = {0xd5fba47c};
static const NScriptMsg::EScriptEvent skSE_Started = {0x385fe8a1};
static const NScriptMsg::EScriptEvent skSE_Stopped = {0x3b2fe8c6};
static const NScriptMsg::EScriptLink skThinkLink = {0xd6b7d86d};
static const NScriptMsg::EScriptLink skMovedObjectLink = {0x5b3b70a1};
static const NScriptMsg::EScriptLink skTargetLink = {0xdd8a0cae};
static const ETypedefInterfaceType skTagCriteria = ETypedefInterfaceType(0xa62a133d);
static const ETypedefInterfaceType skTimeCriteria = ETypedefInterfaceType(0xe8fc4979);
static const ETypedefInterfaceType skTimeWithTagCriteria = ETypedefInterfaceType(0xb3d97bdf);

static const EComponentInterfaceType skMotionType = EComponentInterfaceType(0xf78649c8);

// Values of ELdrScriptedMotionReachedTimeDirection: when passing a time counts.
enum EPassing { kP_AnyDirection, kP_Forward, kP_Reverse, kP_SetToTimeOnly };

// Values of ELdrScriptedMotionMovedObjects.
enum EMovedObjects { kMO_LinkedOrSelf, kMO_Self, kMO_Linked, kMO_Both };

static inline bool IsNear(float a, float b) { return __builtin_fabsf(a - b) < 0.00001f; }

static inline const SLdrIScriptedMotionTimestamp&
TimestampOf(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  return static_cast< const SLdrIScriptedMotionTimestamp& >(*properties);
}

static inline CTransform4f ScaledTransformOf(const CEntityGOC& entity) {
  const CTransform4f& xf = entity.Placement().mTransform;
  const CVector3f& scale = entity.Placement().mScale;
  const float x = scale.GetX();
  const float y = scale.GetY();
  const float z = scale.GetZ();
  return CTransform4f(x * xf.Get(0, 0), y * xf.Get(0, 1), z * xf.Get(0, 2), xf.Get(0, 3), x * xf.Get(1, 0),
                      y * xf.Get(1, 1), z * xf.Get(1, 2), xf.Get(1, 3), x * xf.Get(2, 0), y * xf.Get(2, 1),
                      z * xf.Get(2, 2), xf.Get(2, 3));
}

static inline void SendConnection(CStateManager& mgr, CScriptedMotionGOC& motion, const SConnection& connection) {
  motion.QueueScriptMessagesForConnection(mgr, connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                          NScriptMsg::SOriginator(motion.GetEntityUniqueId()));
}

// To the connections that are for this track or control.
static void SendTagEvent(CStateManager& mgr, CScriptedMotionGOC& motion, NScriptMsg::EScriptEvent event,
                         const CDataEnumValue& tag) {
  for (const SConnection& connection : motion.GetConnectionRange(event, skTagCriteria)) {
    if (static_cast< const SLdrDataEnumValueEventCriteria& >(*connection.mCriteria).x8_ == tag) {
      SendConnection(mgr, motion, connection);
    }
  }
}

static void TellDirection(CScriptedMotionGOC& motion, CStateManager& mgr,
                          const rstl::optional_object< NScriptedMotion::EDirection >& before,
                          const rstl::optional_object< NScriptedMotion::EDirection > now) {
  if (!now.valid() || (before.valid() && *before == *now)) {
    return;
  }
  switch (*now) {
  case NScriptedMotion::kD_None:
    motion.QueueScriptMsgs(skSE_MovesBothWays, mgr);
    break;
  case NScriptedMotion::kD_Forward:
    motion.QueueScriptMsgs(skSE_MovesForward, mgr);
    if (before.valid() && *before == NScriptedMotion::kD_Reverse) {
      motion.QueueScriptMsgs(skSE_ChangedDirection, mgr);
    }
    break;
  case NScriptedMotion::kD_Reverse:
    motion.QueueScriptMsgs(skSE_MovesInReverse, mgr);
    if (before.valid() && *before == NScriptedMotion::kD_Forward) {
      motion.QueueScriptMsgs(skSE_ChangedDirection, mgr);
    }
    break;
  }
}

namespace {
// Who hears about the time of the whole motion, or of a track or control.
class ITimeEvents {
public:
  virtual ~ITimeEvents() {}
  virtual void ReachedStart() = 0;
  virtual void ReachedEnd() = 0;
  virtual SConnectionRange GetTimeConnections() const = 0;
  virtual bool GetTime(const SConnection& connection, float& time,
                       ELdrScriptedMotionReachedTimeDirection& passing) const = 0;
  virtual void PassedTime(const SConnection& connection) = 0;
  virtual void SetToTime(const SConnection& connection) = 0;
};

class CTagTimeEvents : public ITimeEvents {
public:
  inline CTagTimeEvents(CStateManager& mgr, CScriptedMotionGOC& motion, NScriptMsg::EScriptEvent reachedStart,
                        NScriptMsg::EScriptEvent reachedEnd, NScriptMsg::EScriptEvent reachedTime,
                        const CDataEnumValue& tag)
  : mMgr(mgr), mMotion(motion), mReachedStart(reachedStart), mReachedEnd(reachedEnd), mReachedTime(reachedTime)
  , mTag(tag) {}

  void ReachedStart() override { SendTagEvent(mMgr, mMotion, mReachedStart, mTag); }
  void ReachedEnd() override { SendTagEvent(mMgr, mMotion, mReachedEnd, mTag); }
  SConnectionRange GetTimeConnections() const override {
    return mMotion.GetConnectionRange(mReachedTime, skTimeWithTagCriteria);
  }
  bool GetTime(const SConnection& connection, float& time,
               ELdrScriptedMotionReachedTimeDirection& passing) const override {
    const SLdrScriptedMotionReachedTimeEventCriteriaWithTag& criteria =
        static_cast< const SLdrScriptedMotionReachedTimeEventCriteriaWithTag& >(*connection.mCriteria);
    if (!(criteria.x8_ == mTag)) {
      return false;
    }
    time = AsReal(criteria.x10_->x8_);
    passing = criteria.x10_->mScriptedMotionReachedTimeDirection;
    return true;
  }
  void PassedTime(const SConnection& connection) override { SendConnection(mMgr, mMotion, connection); }
  void SetToTime(const SConnection& connection) override { SendConnection(mMgr, mMotion, connection); }

private:
  CStateManager& mMgr;
  CScriptedMotionGOC& mMotion;
  NScriptMsg::EScriptEvent mReachedStart;
  NScriptMsg::EScriptEvent mReachedEnd;
  NScriptMsg::EScriptEvent mReachedTime;
  const CDataEnumValue& mTag;
};

class COverallTimeEvents : public ITimeEvents {
public:
  inline COverallTimeEvents(CStateManager& mgr, CScriptedMotionGOC& motion) : mMgr(mgr), mMotion(motion) {}

  void ReachedStart() override { mMotion.QueueScriptMsgs(skSE_ReachedStart, mMgr); }
  void ReachedEnd() override { mMotion.QueueScriptMsgs(skSE_ReachedEnd, mMgr); }
  SConnectionRange GetTimeConnections() const override {
    return mMotion.GetConnectionRange(skSE_ReachedTime, skTimeCriteria);
  }
  bool GetTime(const SConnection& connection, float& time,
               ELdrScriptedMotionReachedTimeDirection& passing) const override {
    const SLdrScriptedMotionReachedTimeEventCriteria& criteria =
        static_cast< const SLdrScriptedMotionReachedTimeEventCriteria& >(*connection.mCriteria);
    time = AsReal(criteria.x8_);
    passing = criteria.mScriptedMotionReachedTimeDirection;
    return true;
  }
  void PassedTime(const SConnection& connection) override { SendConnection(mMgr, mMotion, connection); }
  void SetToTime(const SConnection& connection) override { SendConnection(mMgr, mMotion, connection); }

private:
  CStateManager& mMgr;
  CScriptedMotionGOC& mMotion;
};
} // namespace

static void TellSetToTime(ITimeEvents& events, float now) {
  for (const SConnection& connection : events.GetTimeConnections()) {
    float time = 0.f;
    ELdrScriptedMotionReachedTimeDirection passing = ELdrScriptedMotionReachedTimeDirection(kP_AnyDirection);
    if (events.GetTime(connection, time, passing) && IsNear(time, now) &&
        (passing == kP_SetToTimeOnly || passing == kP_AnyDirection)) {
      events.SetToTime(connection);
    }
  }
}

static void TellMoved(float from, float to, float duration,
                      const rstl::optional_object< NScriptedMotion::EDirection >& direction, ITimeEvents& events) {
  if (!(__builtin_fabsf(from) < 0.00001f) && __builtin_fabsf(to) < 0.00001f) {
    events.ReachedStart();
  } else if (IsNear(to, duration) && !IsNear(from, duration)) {
    events.ReachedEnd();
  }
  if (!direction.valid() || *direction == NScriptedMotion::kD_None) {
    return;
  }
  for (const SConnection& connection : events.GetTimeConnections()) {
    float time = 0.f;
    ELdrScriptedMotionReachedTimeDirection passing = ELdrScriptedMotionReachedTimeDirection(kP_AnyDirection);
    if (!events.GetTime(connection, time, passing) || IsNear(from, time)) {
      continue;
    }
    const float low = from < to ? from : to;
    const float high = from < to ? to : from;
    if (!(time >= low) && !IsNear(low, time)) {
      continue;
    }
    if (!(time <= high) && !IsNear(high, time)) {
      continue;
    }
    if (passing == kP_AnyDirection || (passing == kP_Forward && *direction == NScriptedMotion::kD_Forward) ||
        (passing == kP_Reverse && *direction == NScriptedMotion::kD_Reverse)) {
      events.PassedTime(connection);
    }
  }
}

namespace {
// Turns what the tracks and controls tell into script events.
class CMotionContext : public NScriptedMotion::IContext {
public:
  inline CMotionContext(CStateManager& mgr, CScriptedMotionGOC& motion) : mMgr(mgr), mMotion(motion) {}

  CGameObjectComponent* GetComponent() override { return &mMotion; }
  CRandom16& GetRandom() override { return mMotion.EntityGOC()->GetArea()->Random(); }
  CTransform4f EvaluateTargetTransform(const SLdrScriptedMotionCoordinateSpaceBundle& space) override;
  void TrackStarted(const CDataEnumValue& track) override { SendTagEvent(mMgr, mMotion, skSE_TrackStarted, track); }
  void TrackStopped(const CDataEnumValue& track) override { SendTagEvent(mMgr, mMotion, skSE_TrackStopped, track); }
  void ControlStarted(const CDataEnumValue& control) override {
    SendTagEvent(mMgr, mMotion, skSE_ControlStarted, control);
  }
  void ControlStopped(const CDataEnumValue& control) override {
    SendTagEvent(mMgr, mMotion, skSE_ControlStopped, control);
  }
  void TrackMovesForward(const CDataEnumValue& track) override {
    SendTagEvent(mMgr, mMotion, skSE_TrackMovesForward, track);
  }
  void TrackMovesInReverse(const CDataEnumValue& track) override {
    SendTagEvent(mMgr, mMotion, skSE_TrackMovesInReverse, track);
  }
  void TrackMovesBothWays(const CDataEnumValue& track) override {
    SendTagEvent(mMgr, mMotion, skSE_TrackMovesBothWays, track);
  }
  void ControlMovesForward(const CDataEnumValue& control) override {
    SendTagEvent(mMgr, mMotion, skSE_ControlMovesForward, control);
  }
  void ControlMovesInReverse(const CDataEnumValue& control) override {
    SendTagEvent(mMgr, mMotion, skSE_ControlMovesInReverse, control);
  }
  void TrackChangedDirection(const CDataEnumValue& track) override {
    SendTagEvent(mMgr, mMotion, skSE_TrackChangedDirection, track);
  }
  void ControlChangedDirection(const CDataEnumValue& control) override {
    SendTagEvent(mMgr, mMotion, skSE_ControlChangedDirection, control);
  }
  void TrackMoved(const CDataEnumValue& track, float from, float to, float duration,
                  const rstl::optional_object< NScriptedMotion::EDirection >& direction) override {
    CTagTimeEvents events(mMgr, mMotion, skSE_TrackReachedStart, skSE_TrackReachedEnd, skSE_TrackReachedTime, track);
    TellMoved(from, to, duration, direction, events);
  }
  void TrackSetToTime(const CDataEnumValue& track, float time) override {
    CTagTimeEvents events(mMgr, mMotion, skSE_TrackReachedStart, skSE_TrackReachedEnd, skSE_TrackReachedTime, track);
    TellSetToTime(events, time);
  }
  void ControlMoved(const CDataEnumValue& control, float from, float to, float duration,
                    NScriptedMotion::EDirection direction) override {
    CTagTimeEvents events(mMgr, mMotion, skSE_ControlReachedStart, skSE_ControlReachedEnd, skSE_ControlReachedTime,
                          control);
    TellMoved(from, to, duration, rstl::optional_object< NScriptedMotion::EDirection >(direction), events);
  }
  void ControlSetToTime(const CDataEnumValue& control, float time) override {
    CTagTimeEvents events(mMgr, mMotion, skSE_ControlReachedStart, skSE_ControlReachedEnd, skSE_ControlReachedTime,
                          control);
    TellSetToTime(events, time);
  }

private:
  const CEntityGOC* FindTarget(const CDataEnumValue& tag) const;

  CStateManager& mMgr;
  CScriptedMotionGOC& mMotion;
};

// The active object behind the link with that tag.
inline const CEntityGOC* CMotionContext::FindTarget(const CDataEnumValue& tag) const {
  const CStateManagerObject& objects = mMgr.GetObjectManager();
  const NGOCUtils::CIsActiveGOCPredicate isActive;
  NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange > range =
      mMotion.LinkedObjectRangeWithData(objects, skTargetLink, &isActive);
  NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange >::const_iterator it = range.begin();
  const NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange >::const_iterator end = range.end();
  for (; it != end; ++it) {
    const CGameObjectComponent* component = objects.GetComponentById(*it->mId);
    if (component != nullptr && component->EntityGOC() != nullptr &&
        tag == static_cast< const SLdrDataEnumValueLinkData& >(*it->mItem->mData).x8_) {
      return component->EntityGOC();
    }
  }
  return nullptr;
}

CTransform4f CMotionContext::EvaluateTargetTransform(const SLdrScriptedMotionCoordinateSpaceBundle& space) {
  CTransform4f xf = ScaledTransformOf(*mMotion.EntityGOC());
  const SLdrScriptedMotionTargetBundle& target = space.mScriptedMotionTargetBundle;
  if (target.mScriptedMotionTarget == 0 && !(target.x0_ == CDataEnumValue::Invalid())) { // a linked object
    if (const CEntityGOC* entity = FindTarget(target.x0_)) {
      xf = ScaledTransformOf(*entity);
    }
  }
  return xf;
}
} // namespace

typedef rstl::auto_ptr< NScriptedMotion::CMotionTrack > TTrackPtr; // the name is a guess

COMPONENT_CASTS_SOURCE(CScriptedMotionGOC, 0xf78649c8)

CScriptedMotionGOC::CScriptedMotionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CScriptedMotionGOC::Think)
, mPreviousTime(0.f)
, mDrivenByParent(false) {}

COMPONENT_TYPE_SOURCE(CScriptedMotionGOC, 0xf78649c8)

COMPONENT_INTERFACE_SOURCE(CScriptedMotionGOC, 0xf78649c8)

CScriptedMotionGOC::~CScriptedMotionGOC() {}

void CScriptedMotionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xb86338e:
    OnAction_Track_Reset(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xf3bdf84:
    OnAction_Control_Stop(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4699052c:
    OnAction_Control_Reset(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4e616306:
    OnAction_Track_Start(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x61181eb5:
    OnAction_Overall_ReverseDirection(mgr, msg);
    break;
  case 0x61309297:
    OnAction_Track_ReverseDirection(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x6a4b1dd8:
    OnAction_Track_SetTime(mgr, msg, PayloadOf< SLdrScriptedMotionTimestampActionPayloadWithTag >(msg));
    break;
  case 0x7e92dd74:
    OnAction_Overall_Stop(mgr, msg);
    break;
  case 0x823e1cb2:
    OnAction_Overall_Start(mgr, msg);
    break;
  case 0x837b0826:
    OnAction_Control_Start(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x907580a5:
    OnAction_Overall_SetTime(mgr, msg, PayloadOf< SLdrScriptedMotionTimestampActionPayload >(msg));
    break;
  case 0x93170ab8:
    OnAction_Track_SetDirection(mgr, msg, PayloadOf< SLdrScriptedMotionDirectionActionPayloadWithTag >(msg));
    break;
  case 0xaa066026:
    OnAction_Control_SetDirection(mgr, msg, PayloadOf< SLdrScriptedMotionDirectionActionPayloadWithTag >(msg));
    break;
  case 0xaefa9328:
    OnAction_Control_SetTime(mgr, msg, PayloadOf< SLdrScriptedMotionTimestampActionPayloadWithTag >(msg));
    break;
  case 0xc416ce84:
    OnAction_Overall_SetDirection(mgr, msg, PayloadOf< SLdrScriptedMotionDirectionActionPayload >(msg));
    break;
  case 0xda47eac2:
    OnAction_Control_ReverseDirection(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xdd0e55f0:
    OnAction_Overall_Reset(mgr, msg);
    break;
  case 0xf8e9d30f:
    OnAction_Track_Stop(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CScriptedMotionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CScriptedMotionGOC::OnAction_Overall_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    OverallStart(mgr, NScriptedMotion::kDT_Self);
  }
}

void CScriptedMotionGOC::OnAction_Overall_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    OverallStop(mgr, NScriptedMotion::kDT_Self);
  }
}

void CScriptedMotionGOC::OnAction_Overall_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    OverallReset(mgr);
  }
}

void CScriptedMotionGOC::OnAction_Overall_SetDirection(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrScriptedMotionDirectionActionPayload& payload) {
  if (IsReallyActive()) {
    OverallSetDirection(mgr, NScriptedMotion::EDirection(payload.mScriptedMotionDirection));
  }
}

void CScriptedMotionGOC::OnAction_Overall_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    OverallReverseDirection(mgr);
  }
}

void CScriptedMotionGOC::OnAction_Overall_SetTime(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrScriptedMotionTimestampActionPayload& payload) {
  if (IsReallyActive()) {
    CMotionContext context(mgr, *this);
    OverallSetTime(mgr,
                   IScriptedMotionTimestamp::EvaluateTimestamp(context, GetAbsoluteDuration(), TimestampOf(payload.x8_)));
  }
}

void CScriptedMotionGOC::OnAction_Track_Start(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && !(payload.mValue == CDataEnumValue::Invalid())) {
    TrackStart(mgr, payload.mValue, NScriptedMotion::kDT_Self);
  }
}

void CScriptedMotionGOC::OnAction_Track_Stop(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && !(payload.mValue == CDataEnumValue::Invalid())) {
    TrackStop(mgr, payload.mValue, NScriptedMotion::kDT_Self);
  }
}

void CScriptedMotionGOC::OnAction_Track_Reset(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && !(payload.mValue == CDataEnumValue::Invalid())) {
    TrackReset(mgr, payload.mValue);
  }
}

void CScriptedMotionGOC::OnAction_Track_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && !(payload.mValue == CDataEnumValue::Invalid())) {
    TrackReverseDirection(mgr, payload.mValue);
  }
}

void CScriptedMotionGOC::OnAction_Track_SetDirection(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrScriptedMotionDirectionActionPayloadWithTag& payload) {
  if (IsReallyActive() && !(payload.x8_ == CDataEnumValue::Invalid())) {
    TrackSetDirection(mgr, payload.x8_, NScriptedMotion::EDirection(payload.x10_->mScriptedMotionDirection));
  }
}

void CScriptedMotionGOC::OnAction_Track_SetTime(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrScriptedMotionTimestampActionPayloadWithTag& payload) {
  if (IsReallyActive() && !(payload.x8_ == CDataEnumValue::Invalid())) {
    TrackSetTime(mgr, payload.x8_, TimestampOf(payload.x10_->x8_));
  }
}

void CScriptedMotionGOC::OnAction_Control_Start(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && !(payload.mValue == CDataEnumValue::Invalid())) {
    ControlStart(mgr, payload.mValue, NScriptedMotion::kDT_Self);
  }
}

void CScriptedMotionGOC::OnAction_Control_Stop(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && !(payload.mValue == CDataEnumValue::Invalid())) {
    ControlStop(mgr, payload.mValue, NScriptedMotion::kDT_Self);
  }
}

void CScriptedMotionGOC::OnAction_Control_Reset(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && !(payload.mValue == CDataEnumValue::Invalid())) {
    ControlReset(mgr, payload.mValue);
  }
}

void CScriptedMotionGOC::OnAction_Control_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && !(payload.mValue == CDataEnumValue::Invalid())) {
    ControlReverseDirection(mgr, payload.mValue);
  }
}

void CScriptedMotionGOC::OnAction_Control_SetDirection(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrScriptedMotionDirectionActionPayloadWithTag& payload) {
  if (IsReallyActive() && !(payload.x8_ == CDataEnumValue::Invalid())) {
    ControlSetDirection(mgr, payload.x8_, NScriptedMotion::EDirection(payload.x10_->mScriptedMotionDirection));
  }
}

void CScriptedMotionGOC::OnAction_Control_SetTime(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrScriptedMotionTimestampActionPayloadWithTag& payload) {
  if (IsReallyActive() && !(payload.x8_ == CDataEnumValue::Invalid())) {
    ControlSetTime(mgr, payload.x8_, TimestampOf(payload.x10_->x8_));
  }
}

void CScriptedMotionGOC::Think(CStateManager& mgr, float dt) {
  CMotionContext context(mgr, *this);
  mPreviousTime = GetCurrentTime();
  Tick(context, dt);
  for (NScriptedMotion::CMovedObject& object : mMovedObjects) {
    UpdateAndApplyMotion(mgr, context, object);
  }
  PostUpdate(mgr, context);
  mThinkSignal.Emit(mgr, dt);
}

void CScriptedMotionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  ManageThinkHandle();
  if (mThinkSlot.IsActive()) {
    Think(mgr, 0.f);
  }
}

void CScriptedMotionGOC::ManageThinkHandle() {
  if (mThinkSlot.GetSignal() != nullptr) {
    mThinkSlot.SetActive(IsReallyActive() && IsMoving());
  }
}

bool CScriptedMotionGOC::OverallStart(CStateManager& mgr, NScriptedMotion::EDriveType driveType) {
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  const bool wasMoving = IsMoving();
  CMotionContext context(mgr, *this);
  const NScriptedMotion::SDriveTypeBundle drive = NScriptedMotion::SDriveTypeBundle::CreateFromDriveType(driveType);
  const NScriptedMotion::SDriveTypeBundle& decayed = NScriptedMotion::DecayDriveTypeBundle(drive);
  bool started = false;
  for (const TTrackPtr& track : mTracks) {
    started |= track->TrackStart(context, decayed);
  }
  switch (driveType) {
  case NScriptedMotion::kDT_Self:
    TellDirection(*this, mgr, before, GetDirection());
    break;
  case NScriptedMotion::kDT_Parent:
    mDrivenByParent = true;
    break;
  }
  ManageThinkHandle();
  Think(mgr, 0.f);
  if (!wasMoving && IsMoving()) {
    QueueScriptMsgs(skSE_Started, mgr);
  }
  return started;
}

rstl::optional_object< NScriptedMotion::EDirection > CScriptedMotionGOC::GetDirection() const {
  rstl::optional_object< NScriptedMotion::EDirection > direction;
  for (const TTrackPtr& track : mTracks) {
    NScriptedMotion::CombineDirections(direction, track->GetDirection());
  }
  return direction;
}

bool CScriptedMotionGOC::IsMoving() const {
  if (mDrivenByParent) {
    return true;
  }
  for (const TTrackPtr& track : mTracks) {
    if (track->IsMoving()) {
      return true;
    }
  }
  return false;
}

bool CScriptedMotionGOC::OverallStop(CStateManager& mgr, NScriptedMotion::EDriveType driveType) {
  if (!IsMoving()) {
    return false;
  }
  CMotionContext context(mgr, *this);
  const NScriptedMotion::SDriveTypeBundle drive = NScriptedMotion::SDriveTypeBundle::CreateFromDriveType(driveType);
  const NScriptedMotion::SDriveTypeBundle& decayed = NScriptedMotion::DecayDriveTypeBundle(drive);
  bool stopped = false;
  for (const TTrackPtr& track : mTracks) {
    stopped |= track->TrackStop(context, decayed);
  }
  if (driveType == NScriptedMotion::kDT_Parent) {
    mDrivenByParent = false;
  }
  ManageThinkHandle();
  if (!IsMoving()) {
    QueueScriptMsgs(skSE_Stopped, mgr);
  }
  return stopped;
}

bool CScriptedMotionGOC::OverallReset(CStateManager& mgr) {
  CMotionContext context(mgr, *this);
  const NScriptedMotion::STimingData timing = GetInitialTimingData(mgr);
  bool reset = false;
  for (const TTrackPtr& track : mTracks) {
    reset |= track->TrackReset(context, timing);
  }
  Think(mgr, 0.f);
  return reset;
}

NScriptedMotion::STimingData CScriptedMotionGOC::GetInitialTimingData(CStateManager& mgr) {
  CMotionContext context(mgr, *this);
  NScriptedMotion::STimingData timing;
  timing.mTime = IScriptedMotionTimestamp::EvaluateTimestamp(context, GetAbsoluteDuration(),
                                                             TimestampOf(Properties< SLdrScriptedMotion >().x8_));
  const SLdrScriptedMotionDirectionalityData& data = Properties< SLdrScriptedMotion >().mScriptedMotionDirectionalityData;
  timing.mForward = !data.mReverse;
  timing.mPingPong = data.mPingPong;
  timing.mLoop = data.mLoop;
  return timing;
}

bool CScriptedMotionGOC::OverallSetDirection(CStateManager& mgr, NScriptedMotion::EDirection direction) {
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  CMotionContext context(mgr, *this);
  bool changed = false;
  for (const TTrackPtr& track : mTracks) {
    changed |= track->TrackSetDirection(context, direction);
  }
  TellDirection(*this, mgr, before, GetDirection());
  return changed;
}

bool CScriptedMotionGOC::OverallReverseDirection(CStateManager& mgr) {
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  CMotionContext context(mgr, *this);
  bool changed = false;
  for (const TTrackPtr& track : mTracks) {
    changed |= track->TrackReverseDirection(context);
  }
  TellDirection(*this, mgr, before, GetDirection());
  return changed;
}

bool CScriptedMotionGOC::OverallSetTime(CStateManager& mgr, float time) {
  const float before = GetCurrentTime();
  CMotionContext context(mgr, *this);
  bool set = false;
  for (const TTrackPtr& track : mTracks) {
    set |= track->TrackSetTime(context, time);
  }
  const float now = GetCurrentTime();
  if (!IsNear(before, now)) {
    COverallTimeEvents events(mgr, *this);
    TellSetToTime(events, now);
  }
  return set;
}

// That of the longest track that moves.
float CScriptedMotionGOC::GetCurrentTime() const {
  float longest = 0.f;
  float time = 0.f;
  for (const TTrackPtr& track : mTracks) {
    if (track->IsMoving() && track->GetEffectiveDuration() > longest) {
      longest = track->GetEffectiveDuration();
      time = track->GetCurrentTime();
    }
  }
  return time;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::TrackStart(CStateManager& mgr, const CDataEnumValue& tag,
                                                              NScriptedMotion::EDriveType driveType) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  const bool wasMoving = IsMoving();
  CMotionContext context(mgr, *this);
  const NScriptedMotion::SDriveTypeBundle drive = NScriptedMotion::SDriveTypeBundle::CreateFromDriveType(driveType);
  for (const TTrackPtr& track : mTracks) {
    if (track->GetTag() == tag) {
      result.x0_ |= track->TrackStart(context, drive);
      result.x1_ = true;
    }
  }
  if (!wasMoving && IsMoving()) {
    QueueScriptMsgs(skSE_Started, mgr);
  }
  TellDirection(*this, mgr, before, GetDirection());
  if (result.x0_) {
    ManageThinkHandle();
    Think(mgr, 0.f);
  }
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::TrackStop(CStateManager& mgr, const CDataEnumValue& tag,
                                                             NScriptedMotion::EDriveType driveType) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const bool wasMoving = IsMoving();
  CMotionContext context(mgr, *this);
  const NScriptedMotion::SDriveTypeBundle drive = NScriptedMotion::SDriveTypeBundle::CreateFromDriveType(driveType);
  for (const TTrackPtr& track : mTracks) {
    if (track->GetTag() == tag) {
      result.x0_ |= track->TrackStop(context, drive);
      result.x1_ = true;
    }
  }
  if (wasMoving && !IsMoving()) {
    QueueScriptMsgs(skSE_Stopped, mgr);
  }
  if (result.x0_) {
    ManageThinkHandle();
  }
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::TrackReset(CStateManager& mgr, const CDataEnumValue& tag) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  CMotionContext context(mgr, *this);
  const NScriptedMotion::STimingData timing = GetInitialTimingData(mgr);
  for (const TTrackPtr& track : mTracks) {
    if (track->GetTag() == tag) {
      result.x0_ |= track->TrackReset(context, timing);
      result.x1_ = true;
    }
  }
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::TrackSetDirection(CStateManager& mgr, const CDataEnumValue& tag,
                                                                     NScriptedMotion::EDirection direction) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  CMotionContext context(mgr, *this);
  for (const TTrackPtr& track : mTracks) {
    if (track->GetTag() == tag) {
      result.x0_ |= track->TrackSetDirection(context, direction);
      result.x1_ = true;
    }
  }
  TellDirection(*this, mgr, before, GetDirection());
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::TrackReverseDirection(CStateManager& mgr,
                                                                         const CDataEnumValue& tag) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  CMotionContext context(mgr, *this);
  for (const TTrackPtr& track : mTracks) {
    if (track->GetTag() == tag) {
      result.x0_ |= track->TrackReverseDirection(context);
      result.x1_ = true;
    }
  }
  TellDirection(*this, mgr, before, GetDirection());
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::TrackSetTime(CStateManager& mgr, const CDataEnumValue& tag,
                                                                const SLdrIScriptedMotionTimestamp& timestamp) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  CMotionContext context(mgr, *this);
  for (const TTrackPtr& track : mTracks) {
    if (track->GetTag() == tag) {
      const float time =
          IScriptedMotionTimestamp::EvaluateTimestamp(context, track->GetAbsoluteDuration(), timestamp);
      result.x0_ |= track->TrackSetTime(context, time);
      result.x1_ = true;
    }
  }
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::ControlStart(CStateManager& mgr, const CDataEnumValue& tag,
                                                                NScriptedMotion::EDriveType driveType) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  const bool wasMoving = IsMoving();
  CMotionContext context(mgr, *this);
  const NScriptedMotion::SDriveTypeBundle drive = NScriptedMotion::SDriveTypeBundle::CreateFromDriveType(driveType);
  for (const TTrackPtr& track : mTracks) {
    result = track->ControlStart(context, tag, drive) || result;
  }
  if (!wasMoving && IsMoving()) {
    QueueScriptMsgs(skSE_Started, mgr);
  }
  TellDirection(*this, mgr, before, GetDirection());
  if (result.x0_) {
    ManageThinkHandle();
    Think(mgr, 0.f);
  }
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::ControlStop(CStateManager& mgr, const CDataEnumValue& tag,
                                                               NScriptedMotion::EDriveType driveType) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const bool wasMoving = IsMoving();
  CMotionContext context(mgr, *this);
  const NScriptedMotion::SDriveTypeBundle drive = NScriptedMotion::SDriveTypeBundle::CreateFromDriveType(driveType);
  for (const TTrackPtr& track : mTracks) {
    result = track->ControlStop(context, tag, drive) || result;
  }
  if (wasMoving && !IsMoving()) {
    QueueScriptMsgs(skSE_Stopped, mgr);
  }
  if (result.x0_) {
    ManageThinkHandle();
  }
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::ControlReset(CStateManager& mgr, const CDataEnumValue& tag) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  CMotionContext context(mgr, *this);
  const NScriptedMotion::STimingData timing = GetInitialTimingData(mgr);
  for (const TTrackPtr& track : mTracks) {
    result = track->ControlReset(context, tag, timing) || result;
  }
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::ControlSetDirection(CStateManager& mgr, const CDataEnumValue& tag,
                                                                       NScriptedMotion::EDirection direction) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  CMotionContext context(mgr, *this);
  for (const TTrackPtr& track : mTracks) {
    result = track->ControlSetDirection(context, tag, direction) || result;
  }
  TellDirection(*this, mgr, before, GetDirection());
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::ControlReverseDirection(CStateManager& mgr,
                                                                           const CDataEnumValue& tag) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< NScriptedMotion::EDirection > before = GetDirection();
  CMotionContext context(mgr, *this);
  for (const TTrackPtr& track : mTracks) {
    result = track->ControlReverseDirection(context, tag) || result;
  }
  TellDirection(*this, mgr, before, GetDirection());
  return result;
}

NScriptedMotion::SActionResult CScriptedMotionGOC::ControlSetTime(CStateManager& mgr, const CDataEnumValue& tag,
                                                                  const SLdrIScriptedMotionTimestamp& timestamp) {
  NScriptedMotion::SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  CMotionContext context(mgr, *this);
  for (const TTrackPtr& track : mTracks) {
    result = track->ControlSetTime(context, tag, timestamp) || result;
  }
  return result;
}

bool CScriptedMotionGOC::IsSelfDriven() const {
  if (mDrivenByParent) {
    return false;
  }
  for (const TTrackPtr& track : mTracks) {
    if (!track->IsDrivenByParent() && track->IsSelfDriven()) {
      return true;
    }
  }
  return false;
}

float CScriptedMotionGOC::GetEffectiveDuration() const {
  float duration = 0.f;
  for (const TTrackPtr& track : mTracks) {
    if (track->IsMoving()) {
      duration = CMath::FastMax(duration, track->GetEffectiveDuration());
    }
  }
  return duration;
}

float CScriptedMotionGOC::GetAbsoluteDuration() const {
  float duration = 0.f;
  for (const TTrackPtr& track : mTracks) {
    duration = CMath::FastMax(duration, track->GetAbsoluteDuration());
  }
  return duration;
}

void CScriptedMotionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  HookUpThink(mgr);
  ManageThinkHandle();
  RefreshMotionTracks();
  RegisterMovedObjects(mgr, kERO_Fresh);
  OverallReset(mgr);
}

// Right after another motion if there is a link to one.
void CScriptedMotionGOC::HookUpThink(CStateManager& mgr) {
  if (HasLinkedObject(mgr.GetObjectManager(), skThinkLink)) {
    const TUniqueId id = FindOneLinkedComponent(mgr.GetObjectManager(), skThinkLink, skMotionType);
    if (CScriptedMotionGOC* motion = CScriptedMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      motion->mThinkSignal.Connect(mThinkSlot);
      return;
    }
  }
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
}

void CScriptedMotionGOC::RefreshMotionTracks() {
  const SLdrScriptedMotion& properties = Properties< SLdrScriptedMotion >();
  mTracks.resize(properties.x20_.size());
  for (ulong i = 0; i < mTracks.size(); ++i) {
    NScriptedMotion::CMotionTrack::RefreshFromScriptData(mTracks[i], properties.x20_[i]);
  }
}

void CScriptedMotionGOC::RegisterMovedObjects(CStateManager& mgr, ERegisterOption option) {
  rstl::growable_reserved_vector< TUniqueId, 32 > linked;
  FindLinkedObjects(mgr.GetObjectManager(), skMovedObjectLink, linked);
  bool self = true;
  bool others = false;
  ulong count = 1;
  switch (int(Properties< SLdrScriptedMotion >().mScriptedMotionMovedObjects)) {
  case kMO_LinkedOrSelf:
    self = linked.empty();
    others = !self;
    count = self ? 1 : linked.size();
    break;
  case kMO_Self:
    break;
  case kMO_Linked:
    self = false;
    others = true;
    count = linked.size();
    break;
  case kMO_Both:
    others = true;
    count = linked.size() + 1;
    break;
  default:
    return;
  }
  rstl::vector< NScriptedMotion::CMovedObject > old;
  if (option == kERO_KeepOld) {
    old = rstl::move(mMovedObjects);
  }
  mMovedObjects.clear();
  mMovedObjects.reserve(count);
  if (self) {
    RegisterMovedObject(mgr, option, old, EntityGOC()->GetUniqueId());
  }
  if (others) {
    for (const TUniqueId& id : linked) {
      RegisterMovedObject(mgr, option, old, id);
    }
  }
}

void CScriptedMotionGOC::Tick(NScriptedMotion::IContext& context, float dt) {
  for (const TTrackPtr& track : mTracks) {
    track->Tick(context, dt);
  }
}

void CScriptedMotionGOC::UpdateAndApplyMotion(CStateManager& mgr, NScriptedMotion::IContext& context,
                                              NScriptedMotion::CMovedObject& object) {
  CGameObjectComponent* component = mgr.ObjectManager().ComponentById(object.GetId());
  if (component == nullptr) {
    return;
  }
  CEntityGOC* entity = component->EntityGOC();
  if (entity == nullptr || !entity->IsReallyActive()) {
    return;
  }
  object.SetCurrentTransform(object.GetInitialTransform());
  for (const TTrackPtr& track : mTracks) {
    track->UpdateAndApplyMotion(context, object);
  }
  entity->SetTransform(object.GetUnscaledTransform());
  entity->SetScale(object.GetScale());
}

void CScriptedMotionGOC::PostUpdate(CStateManager& mgr, NScriptedMotion::IContext& context) {
  const float time = GetCurrentTime();
  COverallTimeEvents events(mgr, *this);
  const float previous = mPreviousTime;
  const float duration = GetEffectiveDuration();
  TellMoved(previous, time, duration, GetDirection(), events);
  const bool wasMoving = IsMoving();
  for (const TTrackPtr& track : mTracks) {
    track->PostUpdate(context);
  }
  if (wasMoving && !IsMoving()) {
    QueueScriptMsgs(skSE_Stopped, mgr);
  }
}

// One that was there before keeps the place it started from.
void CScriptedMotionGOC::RegisterMovedObject(CStateManager& mgr, ERegisterOption option,
                                             rstl::vector< NScriptedMotion::CMovedObject >& old, const TUniqueId& id) {
  if (option == kERO_KeepOld) {
    rstl::vector< NScriptedMotion::CMovedObject >::iterator it = old.begin();
    while (it != old.end() && !(it->GetId() == id)) {
      ++it;
    }
    if (it != old.end()) {
      mMovedObjects.push_back(*it);
      rstl::erase_unordered(old, it);
      return;
    }
  }
  CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    mMovedObjects.emplace_back(id, component->EntityGOC()->Placement().mTransform);
  }
}

COMPONENT_CONSTRUCT(CScriptedMotionGOC)
COMPONENT_SIZE(CScriptedMotionGOC)
