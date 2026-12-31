#include "MetroidPrime/Components/CPathControlGOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CObjectFollowGOC.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealEventCriteria.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector_grow.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Arrived = {0xeffb1245};
static const NScriptMsg::EScriptEvent skSE_ArrivedAtStart = {0x926e5dc};
static const NScriptMsg::EScriptEvent skSE_ArrivedAtEnd = {0xfec38c5b};
static const NScriptMsg::EScriptEvent skSE_ReachedLength = {0x5286030f};
static const NScriptMsg::EScriptLink skSL_Waypoints = {0xa2e61bf9};
static const NScriptMsg::EScriptLink skSL_ObjectFollow = {0xfd2dc0fe};

COMPONENT_CASTS_SOURCE(CPathControlGOC, 0xf0240d23)

COMPONENT_TYPE_SOURCE(CPathControlGOC, 0xf0240d23)

COMPONENT_INTERFACE_SOURCE(CPathControlGOC, 0xf0240d23)

void CPathControlGOC::OnAction_DisableDebugDrawCollision(CStateManager& mgr, const CScriptMsg& msg) {}

void CPathControlGOC::OnAction_EnableDebugDrawCollision(CStateManager& mgr, const CScriptMsg& msg) {}

void CPathControlGOC::OnAction_DEBUG_DumpCollisionAsObj(CStateManager& mgr, const CScriptMsg& msg) {}

CPathControlGOC::CPathControlGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mObjectFollowSlot(*this, &CPathControlGOC::ObjectFollowObjectCallback)
, mThinkSlot(*this, &CPathControlGOC::Think)
, mSpline(Properties< SLdrPathControl >().x40_, 1.f,
          CMotionSpline::ESplineType(Properties< SLdrPathControl >().mSplineType))
, mBounds(CVector3f(0.f, 0.f, 0.f), 0.f)
, mPhysicsObjectId(kInvalidPhysicsObjectId)
, mSplineBuilt(false)
, mAutoRebuildForObjectFollow(false)
, mWaypointsGiven(false) {}

CPathControlGOC::~CPathControlGOC() {}

void CPathControlGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x22532a61:
    OnAction_RemoveLastPathWaypoint(mgr, msg);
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
  case 0x7eabca6d:
    OnAction_AddOriginatorWaypointToPath(mgr, msg);
    break;
  case 0x82f3e967:
    OnAction_RebuildPath(mgr, msg);
    break;
  case 0xcc311bef:
    OnAction_SetAutoRebuildForOFO(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  }
}

inline CWaypointGOC* CPathControlGOC::WaypointOf(CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return nullptr;
  }
  return static_cast< CWaypointGOC* >(mgr.GetObjectManager().GetComponentById(
      component->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xd898656d))));
}

void CPathControlGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mObjectFollowSlot.Disconnect();
  mThinkSlot.Disconnect();
  DeletePhysicsObject(mgr);
  EntityGOC()->ClearHasPathControl();
}

void CPathControlGOC::OnAction_RebuildPath(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RebuildPath(mgr);
  }
}

void CPathControlGOC::OnAction_SetAutoRebuildForOFO(CStateManager& mgr, const CScriptMsg& msg,
                                                    const SLdrBoolActionPayload& payload) {
  if (IsReallyActive()) {
    mAutoRebuildForObjectFollow = payload.x8_;
  }
}

void CPathControlGOC::OnAction_AddOriginatorWaypointToPath(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  CWaypointGOC* waypoint = WaypointOf(mgr, msg.GetOriginator().mId);
  if (waypoint == nullptr) {
    waypoint = WaypointOf(mgr, msg.GetSender());
    if (waypoint == nullptr) {
      return;
    }
  }
  const uint knots = mSpline.GetKnotCount();
  if (knots != 0 && close_enough(waypoint->EntityGOC()->Placement().mTranslation, mSpline.GetKnotPosition(knots - 1),
                                 Properties< SLdrPathControl >().x3c_)) {
    return;
  }
  if (!mWaypointIds.empty()) {
    if (CWaypointGOC* const last = WaypointOf(mgr, mWaypointIds[mWaypointIds.size() - 1])) {
      if (last->GetUniqueId() == waypoint->GetUniqueId()) {
        return;
      }
      last->AddNextWaypointLink(*waypoint);
    }
  }
  rstl::make_room(mWaypointIds);
  mWaypointIds.push_back(waypoint->GetUniqueId());
  mWaypointsGiven = true;
  RebuildPath(mgr);
}

void CPathControlGOC::OnAction_RemoveLastPathWaypoint(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mWaypointIds.empty()) {
    const TUniqueId removed = mWaypointIds[mWaypointIds.size() - 1];
    mWaypointIds.pop_back();
    if (!mWaypointIds.empty()) {
      if (CWaypointGOC* const last = WaypointOf(mgr, mWaypointIds[mWaypointIds.size() - 1])) {
        last->RemoveNextWaypointLink(mgr.GetObjectManager(), removed);
      }
    }
    mWaypointsGiven = true;
    RebuildPath(mgr);
  }
}

void CPathControlGOC::ObjectFollowObjectCallback(CStateManager& mgr, float dt,
                                                 const NObjectFollow::EMovedObject moved) {
  if (IsReallyActive() && mAutoRebuildForObjectFollow) {
    RebuildPath(mgr);
  }
}

void CPathControlGOC::Think(CStateManager& mgr, float dt) {
  if (Properties< SLdrPathControl >().x41_ && CheckPathControlPointsDirty(mgr)) {
    RebuildPath(mgr);
  }
}

void CPathControlGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->SetHasPathControl();
  ConstructSplineData(mgr);
}

inline void CPathControlGOC::UpdateBounds(const CAABox& box) {
  if (!box.Invalid()) {
    const float radius = (box.GetMaxPoint() - box.GetCenterPoint()).Magnitude();
    mBounds = CSphere(box.GetCenterPoint(), radius);
  }
}

void CPathControlGOC::ConstructSplineData(CStateManager& mgr) {
  if (mSplineBuilt) {
    return;
  }
  rstl::vector< CVector3f > positions;
  NGameSpline::calculate_knots(mgr, *this, skSL_Waypoints, &positions, nullptr, &mWaypointIds,
                               NGameSpline::ECalculateKnots(mWaypointsGiven));
  if (!positions.empty()) {
    const SLdrPathControl& properties = Properties< SLdrPathControl >();
    mSpline.SetType(CMotionSpline::ESplineType(properties.mSplineType));
    mSpline.SetClosed(properties.x40_);
    mSpline.Initialise(positions);
    mSpline.SetTransform(EntityGOC()->Placement().mTransform * EntityGOC()->GetAreaTransform().GetInverse());
    CAABox box = CAABox::skInvertedBox;
    for (const CVector3f& position : positions) {
      box.AccumulateBounds(position);
    }
    UpdateBounds(box);
    for (const TUniqueId& id : mWaypointIds) {
      if (CWaypointGOC* const waypoint = CWaypointGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
        waypoint->AddPathControl(GetUniqueId());
      }
    }
  }
  mSplineBuilt = true;
}

bool CPathControlGOC::ShouldThink() const {
  return IsReallyActive() && Properties< SLdrPathControl >().x41_;
}

void CPathControlGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkStatus(mgr);
}

void CPathControlGOC::UpdateThinkStatus(CStateManager& mgr) {
  mThinkSlot.SetActive(ShouldThink());
}

void CPathControlGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (CGameObjectComponent* const follow = mgr.ObjectManager().ComponentById(
          FindLinkedComponent(mgr.GetObjectManager(), skSL_ObjectFollow, EComponentInterfaceType(0x10ea9ec8)))) {
    static_cast< CObjectFollowGOC* >(follow)->ConnectAfterUpdateCallback(mObjectFollowSlot);
  }
  RebuildCollisionMesh(mgr);
  TrySendReachedLengthEvent(mgr);
}

void CPathControlGOC::RebuildCollisionMesh(CStateManager& mgr) {
  DeletePhysicsObject(mgr);
  mCollisionGeneration = IMotionSplineCollisionGeneration::BuildFromScriptData(
      InterfaceOf< SLdrIMotionSplineCollisionGeneration >(Properties< SLdrPathControl >().x18_));
  if (mCollisionGeneration.get() != nullptr && mSpline.GetLength() > 0.f) {
    mPhysicsObjectId = mCollisionGeneration->BuildCollisionForSpline(mgr, *this, mSpline);
  }
}

void CPathControlGOC::TrySendReachedLengthEvent(CStateManager& mgr) {
  if (!IsReallyActive()) {
    return;
  }
  const SConnectionRange connections = GetConnectionRange(skSE_ReachedLength, ETypedefInterfaceType(0x72268f18));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const rstl::vector< ushort >::iterator told = rstl::find(mReachedLengths.begin(), mReachedLengths.end(), it->x1c_);
    const float length = AsReal(static_cast< const SLdrRealEventCriteria& >(*it->mCriteria).x8_);
    if (length <= mSpline.GetLength()) {
      if (told == mReachedLengths.end()) {
        const CVector3f position = mSpline.GetInterpolatedSplinePointByLength(length);
        const CTransform4f xf = CTransform4f::LookAt(position, position + mSpline.GetTangentByLength(length),
                                                     CVector3f::skUpVector, 1.9073486e-6f);
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                         NScriptMsg::SOriginator(GetUniqueId(), xf));
        rstl::make_room(mReachedLengths);
        mReachedLengths.push_back(it->x1c_);
      }
    } else if (told != mReachedLengths.end()) {
      mReachedLengths.erase(told);
    }
  }
}

void CPathControlGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (active) {
    ConstructSplineData(mgr);
  }
  UpdateThinkStatus(mgr);
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)) {
      object->State().SetActive(active);
    }
  }
  TrySendReachedLengthEvent(mgr);
}

void CPathControlGOC::PostAreaMoved(CStateManager& mgr, const CVector3f& offset) {
  CGameObjectComponent::PostAreaMoved(mgr, offset);
  RebuildPath(mgr);
}

void CPathControlGOC::RebuildPath(CStateManager& mgr) {
  mSplineBuilt = false;
  if (IsReallyActive()) {
    ConstructSplineData(mgr);
    RebuildCollisionMesh(mgr);
    mPathRebuilt.Send(mgr);
    TrySendReachedLengthEvent(mgr);
  }
}

NGeneration::EResetResult CPathControlGOC::ResetForGeneration(CStateManager& mgr,
                                                              const NGeneration::SGenerateOptions& options) {
  mSplineBuilt = false;
  ConstructSplineData(mgr);
  return NGeneration::kRR_Ready;
}

void CPathControlGOC::DeletePhysicsObject(CStateManager& mgr) {
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(mPhysicsObjectId);
    mPhysicsObjectId = kInvalidPhysicsObjectId;
    mCollisionGeneration = rstl::auto_ptr< IMotionSplineCollisionGeneration >();
  }
}

void CPathControlGOC::SetSplineTransform(CStateManager& mgr, const CTransform4f& xf) {
  const CTransform4f world = EntityGOC()->GetAreaTransform() * xf;
  if (close_enough(EntityGOC()->Placement().mTransform, world, 0.001f)) {
    return;
  }
  mSpline.SetTransform(xf);
  EntityGOC()->SetTransform(world);
  RebuildCollisionMesh(mgr);
  mSplineTransformUpdated.Send(mgr);
  CAABox box = CAABox::skInvertedBox;
  for (uint i = 0; i < mSpline.GetKnotCount(); ++i) {
    box.AccumulateBounds(mSpline.GetKnotPosition(i));
  }
  UpdateBounds(box);
}

rstl::single_ptr< ISlot >
CPathControlGOC::ConnectSplineTransformUpdatedNotification(const TFunctorR< void, CStateManager& >& callback) {
  return mSplineTransformUpdated.Connect(callback);
}

rstl::single_ptr< ISlot >
CPathControlGOC::ConnectRebuildPathNotification(const TFunctorR< void, CStateManager& >& callback) {
  return mPathRebuilt.Connect(callback);
}

rstl::single_ptr< ISlot > CPathControlGOC::ConnectArrivedAtWaypoint(
    const TFunctorR< void, CStateManager&, const TUniqueId, const CTransform4f&, const TUniqueId >& callback) {
  return mArrivedAtWaypoint.Connect(callback);
}

void CPathControlGOC::SetWaypointIds(rstl::vector< TUniqueId >& ids) {
  mWaypointsGiven = true;
  mWaypointIds = ids;
}

int CPathControlGOC::GetWaypointIndexByLength(const CStateManager& mgr, float length) const {
  if (mWaypointIds.size() < 1) {
    return 0;
  }
  switch (Properties< SLdrPathControl >().mSplineType) {
  case 0:
  case 2:
  case 4:
    return mSpline.GetKnotIndexByLength(length);
  case 1:
  case 3: {
    // It stops at the first waypoint behind that length, but then takes the last one all the same.
    float at = 0.f;
    for (const TUniqueId& id : mWaypointIds) {
      if (const CWaypointGOC* const waypoint = WaypointOf(const_cast< CStateManager& >(mgr), id)) {
        at = mSpline.FindClosestLengthOnSpline(at, waypoint->EntityGOC()->Placement().mTranslation);
        if (at > length) {
          break;
        }
      }
    }
    return mWaypointIds.size() - 1;
  }
  default:
    return 0;
  }
}

void CPathControlGOC::WaypointArrived(CStateManager& mgr, const TUniqueId& waypoint, const CTransform4f& xf,
                                      const TUniqueId& originator) {
  if (!IsReallyActive() || waypoint == kInvalidUniqueId) {
    return;
  }
  mArrivedAtWaypoint.Send(mgr, waypoint, xf, originator);
  if (waypoint == mWaypointIds[0]) {
    QueueScriptMsgs(skSE_ArrivedAtStart, mgr, NScriptMsg::SOriginator(originator, xf));
  } else if (waypoint == mWaypointIds[mWaypointIds.size() - 1]) {
    QueueScriptMsgs(skSE_ArrivedAtEnd, mgr, NScriptMsg::SOriginator(originator, xf));
  }
  QueueScriptMsgs(skSE_Arrived, mgr, NScriptMsg::SOriginator(originator, xf));
}

void CPathControlGOC::NotifyPathComplete(CStateManager& mgr, const CTransform4f& xf, const TUniqueId& originator) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_ArrivedAtEnd, mgr, NScriptMsg::SOriginator(originator, xf));
  }
}

bool CPathControlGOC::CheckPathControlPointsDirty(const CStateManager& mgr) const {
  rstl::vector< CVector3f > positions;
  rstl::vector< TUniqueId > waypoints;
  NGameSpline::calculate_knots(mgr, *this, skSL_Waypoints, &positions, nullptr, &waypoints,
                               NGameSpline::ECalculateKnots(mWaypointsGiven));
  if (mSpline.GetOriginalControlPointCount() != uint(positions.size())) {
    return true;
  }
  for (int i = 0; i < positions.size(); ++i) {
    if (!close_enough(mSpline.GetOriginalControlPoint(i), positions[i], 0.0001f)) {
      return true;
    }
  }
  return false;
}

COMPONENT_CONSTRUCT(CPathControlGOC)
COMPONENT_SIZE(CPathControlGOC)
