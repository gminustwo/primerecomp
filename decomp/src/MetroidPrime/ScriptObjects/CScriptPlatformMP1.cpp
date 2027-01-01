#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"

#include "Collision/CCollidableOBBoxTree.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CActorModelParticlesMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CMotionStateMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/CGenericSplineControlGOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NEntityUtilsMP1.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericSplineControl.hpp"
#include "MetroidPrime/ScriptObjects/CScriptColorModulateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

static const CMaterialListMP1 skPlatformMaterials(kMT_Solid, kMT_Immovable, kMT_Platform, kMT_Occluder);
static const CMaterialListMP1 skTreeMaterials(kMT_Immovable, kMT_Platform, kMT_Occluder);

CScriptPlatformMP1::SRiders::SRiders(TUniqueId id, const CTransform4f& xf)
: mId(id), mDecayTimer(1.f / 6.f), mTransform(xf) {}

CScriptPlatformMP1::CScriptPlatformMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model, const CActorParametersMP1& actor,
    const CAABox& box, float speed, bool detectCollision, const CHealthInfoMP1& health,
    const CDamageVulnerabilityMP1& vulnerability,
    const rstl::optional_object< TLockedToken< COBBoxCollisionTree > >& dcln, float xrayAlpha,
    NActorMP1::EReceiveDecal receiveDecal, bool rainSplashes, int maxRainSplashes, int rainGenRate, float f3, bool b1,
    bool b2, bool b3, bool b4, bool b5)
: CPhysicsActorMP1(info, xf, model, skPlatformMaterials, box, SMoverData(15000.f), actor, 0.3f, 0.1f)
, mCurrentWaypoint(kInvalidUniqueId)
, mTargetWaypoint(kInvalidUniqueId)
, mCurrentSpeed(speed)
, mMoveDelay(0.f)
, mCollisionRecoverDelay(0.f)
, mFadeInTime(actor.GetFadeInTime())
, mFadeOutTime(actor.GetFadeOutTime())
, mDragDelta(0.f, 0.f, 0.f)
, mRotDelta(1.f, 0.f, 0.f, 0.f)
, mInitialHealth(health)
, mHealth(health)
, mDamageVulnerability(vulnerability)
, mTreeToken(dcln)
, mXrayAlpha(xrayAlpha)
, mMaxRainSplashes(maxRainSplashes)
, mRainGenRate(rainGenRate)
, x4d4_(kInvalidUniqueId)
, x4d8_(f3)
, x4dc_(kInvalidUniqueId)
, mDead(false)
, mControlledAnimation(false)
, mDetectCollision(detectCollision)
, mSquishedRider(false)
, mRainSplashes(rainSplashes)
, mSetXrayDrawFlags(false)
, x4e0_6_(b1)
, x4e0_7_(actor.GetFlag7())
, x4e0_8_(b2)
, x4e0_9_(b3)
, x4e0_10_(b4)
, mCannotBeRidden(b5)
, mDriverId(kInvalidUniqueId)
, mReceiveDecal(receiveDecal) {
  UpdateDecalFlags();
  if (HasAnimation()) {
    AnimationData()->SetIsAnimating(true);
  }
  if (mTreeToken.valid()) {
    const CVector3f scale = GetScale();
    if (close_enough(scale, CVector3f::skOneVector, 0.0001f)) {
      mCollisionTree.reset(
          CCollidableOBBoxTree::BuildCollidableOBBoxTree(info.GetOwner()->GetUniqueId(), *mTreeToken).release());
    } else {
      mCollisionTree.reset(CCollidableOBBoxTree::BuildCollidableOBBoxTree(
                               info.GetOwner()->GetUniqueId(),
                               (**mTreeToken)->BuildTransformedTree(CTransform4f::Scale(scale),
                                                                    COBBoxCollisionTree::kO_Unknown2))
                               .release());
    }
    mCollisionTree->SetMaterial(NGamePhysicsUtilsMP1::TranslateMP1Material(skTreeMaterials));
  }
}

CScriptPlatformMP1::~CScriptPlatformMP1() {}

void CScriptPlatformMP1::UpdateDecalFlags() {
  if (HasModelData()) {
    const bool platform = GetMaterialList().HasMaterial(kMT_Platform);
    const bool valid = (NSimpleShadow::get_invalid_materials().GetValue() & GetMaterialList().GetValue()) < 2;
    const bool receive = platform && valid;
    ModelData()->SetReceiveDecals(receive);
    ModelData()->SetReceiveShadowDynamicDecals(receive);
    ModelData()->SetReceiveWeaponDecals(receive);
  }
}

void* CScriptPlatformMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptPlatformMP1) {
    return const_cast< CScriptPlatformMP1* >(this);
  }
  return CPhysicsActorMP1::TypesMatch(type);
}

bool CScriptPlatformMP1::RS14_ForceFailCanDamageTest() const { return x4e0_10_; }

CActorMP1::EDecalClassification CScriptPlatformMP1::GetDecalClassification() const {
  return EDecalClassification(mReceiveDecal);
}

rstl::optional_object< CAABox > CScriptPlatformMP1::GetTouchBounds() const {
  if (GetActive()) {
    if (mCollisionTree.get() != nullptr) {
      return mCollisionTree->GetTransformedAABox(GetTransform());
    }
    return GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

TUniqueId CScriptPlatformMP1::GetWaypoint(CStateManager& mgr) {
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (it->mAction == NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, *it, kSM_Follow, false)) {
      return GameLogicMP1(mgr).GetIdForScript(it->GetTarget());
    }
  }
  return kInvalidUniqueId;
}

TUniqueId CScriptPlatformMP1::GetNext(TUniqueId id, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CScriptWaypointMP1* const waypoint = TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(id));
  if (waypoint == nullptr) {
    return GetWaypoint(mgr);
  }
  const TUniqueId next = waypoint->NextWaypoint(mgr);
  if (const CScriptWaypointMP1* const nextWaypoint =
          TCastToConstPtr< CScriptWaypointMP1 >(logic.GetObjectById(next))) {
    mCurrentSpeed = nextWaypoint->GetSpeed();
  }
  return next;
}

void CScriptPlatformMP1::AddRider(rstl::vector< SRiders >& riders, TUniqueId rider, const CPhysicsActorMP1* ridee,
                                  CStateManager& mgr) {
  const rstl::vector< SRiders >::iterator it = rstl::find(riders.begin(), riders.end(), rider);
  if (it != riders.end()) {
    it->mDecayTimer = 1.f / 6.f;
    return;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  SRiders added(rider, CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f));
  if (CPhysicsActorMP1* const actor = TCastToPtr< CPhysicsActorMP1 >(logic.ObjectById(rider))) {
    const CVector3f offset = actor->GetTranslation() - ridee->GetTranslation();
    added.mTransform.SetTranslation(ridee->GetTransform().TransposeRotate(offset));
    logic.DeliverScriptMsg(actor, ridee->GetUniqueId(), kSM_AddPlatformRider);
  }
  riders.reserve_back(1);
  riders.push_back(added);
}

CScriptPlatformMP1::TIdList CScriptPlatformMP1::BuildNearListFromRiders(CStateManager& mgr,
                                                                        const rstl::vector< SRiders >& riders) {
  TIdList result;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (rstl::vector< SRiders >::const_iterator it = riders.begin(); it != riders.end(); ++it) {
    if (const CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->mId))) {
      result.push_back(actor->GetUniqueId());
    }
  }
  return result;
}

void CScriptPlatformMP1::DecayRiders(rstl::vector< SRiders >& riders, float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  rstl::vector< SRiders >::iterator it = riders.begin();
  while (it != riders.end()) {
    it->mDecayTimer -= dt;
    if (it->mDecayTimer <= 0.f) {
      logic.DeliverScriptMsg(it->mId, kInvalidUniqueId, kSM_AddPlatformRider);
      it = riders.erase(it);
    } else {
      ++it;
    }
  }
}

// The surface of the two that is the other object's; the name is a guess, as are those of the next two.
static inline const CCollisionContact& OtherContact(const CCollisionImpact& impact, TPhysicsObjectId id) {
  return impact.GetFirst().GetPhysicsObjectId() == id ? impact.GetSecond() : impact.GetFirst();
}

static inline CVector3f FindWall(CStateManager& mgr, const CPhysicsActorMP1& actor) {
  CCollisionInfoList list;
  if (NCollisionMP1::DetectStaticCollision(mgr, actor.GetCollisionPrimitive(), actor.GetPrimitiveTransform(),
                                           CIncludeExcludeCollisionFilterMP1(actor.GetMaterialFilter()), list) &&
      list.GetCount() != 0) {
    const TPhysicsObjectId id = actor.GetCollisionPrimitive()->GetPhysicsObjectId();
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const CCollisionContact& contact = OtherContact(impact, id);
      if (NCollisionUtils::is_wall(contact.GetMaterial(), contact.GetNormal())) {
        return contact.GetNormal();
      }
    }
  }
  return CVector3f(0.f, 0.f, 0.f);
}

static inline bool TouchesWorld(CStateManager& mgr, const CPhysicsActorMP1& actor) {
  return NCollisionMP1::DetectStaticCollisionBoolean(mgr, actor.GetCollisionPrimitive(), actor.GetPrimitiveTransform(),
                                                     CIncludeExcludeCollisionFilterMP1(actor.GetMaterialFilter()));
}

[[gnu::weak]] void CScriptPlatformMP1::MoveRiders(CStateManager& mgr, float, bool active,
                                                  rstl::vector< SRiders >& riders, rstl::vector< SRiders >& collided,
                                                  const CTransform4f& oldXf, const CTransform4f& newXf,
                                                  const CVector3f& dragDelta, CQuaternion, bool b) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  rstl::vector< SRiders >::iterator it = riders.begin();
  while (it != riders.end()) {
    if (!active) {
      ++it;
      continue;
    }
    CPhysicsActorMP1* const actor = TCastToPtr< CPhysicsActorMP1 >(logic.ObjectById(it->mId));
    if (actor == nullptr || !actor->GetActive()) {
      ++it;
      continue;
    }

    CVector3f turned = newXf.Rotate(it->mTransform.GetTranslation()) - oldXf.Rotate(it->mTransform.GetTranslation());
    turned.SetY(0.f);
    const CVector3f delta = turned + dragDelta;
    actor->GetTranslation(); // the GameCube game moved it there
    actor->MoveCollisionPrimitive(mgr, delta);
    bool collision = TouchesWorld(mgr, *actor);
    if (collision && b) {
      // New: a wall it only grazes doesn't stop it.
      CVector3f normal = FindWall(mgr, *actor);
      if (normal.IsNormalizable() && normal.GetY() < 0.001f) {
        normal.SetY(0.f);
        normal = normal.AsNormalized();
        actor->MoveCollisionPrimitive(mgr, delta + normal * 0.002f);
        collision = TouchesWorld(mgr, *actor);
      }
    }
    actor->MoveCollisionPrimitive(mgr, CVector3f::skZeroVector);
    if (collision) {
      AddRider(collided, actor->GetUniqueId(), actor, mgr);
      it = riders.erase(it);
    } else {
      ++it;
    }
  }
}

void CScriptPlatformMP1::PreThink(float dt, CStateManager& mgr) {
  CPhysicsActorMP1::PreThink(dt, mgr);
  DecayRiders(mRiders, dt, mgr);
  mCollisionRecoverDelay -= dt;
  mMoveDelay -= dt;
  if (mMoveDelay > 0.f) {
    return;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mDragDelta = CVector3f(0.f, 0.f, 0.f);
  const CTransform4f oldXf = GetTransform();
  CVector3f moved(0.f, 0.f, 0.f);
  const CMotionStateMP1 state = GetMotionState(mgr);
  const TUniqueId oldTarget = mTargetWaypoint;
  if (GetActive()) {
    for (rstl::vector< SRiders >::iterator it = mRiders.begin(); it != mRiders.end(); ++it) {
      if (const CPhysicsActorMP1* const actor = TCastToPtr< CPhysicsActorMP1 >(logic.ObjectById(it->mId))) {
        const CVector3f offset = actor->GetTranslation() - GetTranslation();
        it->mTransform.SetTranslation(GetTransform().TransposeRotate(offset));
      }
    }
    mRotDelta = MovePlatform(dt, mgr, moved);
  }

  CTransform4f newXf = GetTransform();
  newXf.AddTranslation(moved);
  mDragDelta = moved;
  rstl::vector< SRiders > collided;
  MoveRiders(mgr, dt, GetActive(), mRiders, collided, oldXf, newXf, mDragDelta, mRotDelta, x4e0_9_);
  mSquishedRider = false;
  if (collided.empty()) {
    return;
  }

  const TIdList nearList = BuildNearListFromRiders(mgr, collided);
  CTransform4f xf = GetPrimitiveTransform();
  xf.AddTranslation(moved);
  if (!NCollisionMP1::DetectDynamicCollisionBoolean(GetCollisionPrimitive(), xf, nearList, mgr)) {
    return;
  }
  SetMotionState(mgr, state);
  Stop(mgr);
  mMoveDelay = 0.035f;
  MoveRiders(mgr, dt, GetActive(), mRiders, collided, newXf, oldXf, -mDragDelta,
             CQuaternion(mRotDelta.GetScalar(), -mRotDelta.GetVector()), x4e0_9_);
  mDragDelta = CVector3f(0.f, 0.f, 0.f);
  SendScriptMsgs(kSS_Modify, mgr, kSM_None);
  mSquishedRider = true;
  if (mDetectCollision) {
    for (rstl::vector< SRiders >::const_iterator it = collided.begin(); it != collided.end(); ++it) {
      if (it->mId == logic.GetPlayer()->GetUniqueId()) {
        const TUniqueId next = GetNext(mTargetWaypoint, mgr);
        if (oldTarget != next) {
          mTargetWaypoint = next;
        }
        break;
      }
    }
  }
}

void CScriptPlatformMP1::BuildSlaveList(CStateManager& mgr) {
  mSlavesStatic.reserve(GetConnectionList().size());
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
      if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(logic.GetIdForScript(it->GetTarget())))) {
        actor->AddMaterial(kMT_PlatformSlave, mgr);
        CTransform4f xf = actor->GetTransform();
        xf.SetTranslation(actor->GetTranslation() - GetTranslation());
        mSlavesStatic.push_back(SRiders(actor->GetUniqueId(), xf));
      }
    } else if (IsMP1Connection(mgr, *it, kSS_InheritBounds, kSM_Activate, true)) {
      CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->GetTarget());
      while (ids.HasNext()) {
        const TUniqueId id = ids.GetNext();
        if (TCastToConstPtr< CScriptTriggerMP1 >(logic.GetObjectById(id))) {
          x4d4_ = id;
        }
      }
    }
  }
}

void CScriptPlatformMP1::DragSlave(CStateManager& mgr, TIdList& moved, CActorMP1* actor, const CVector3f& delta) {
  if (IsInMovedList(actor->GetUniqueId(), moved)) {
    return;
  }
  moved.push_back(actor->GetUniqueId());
  CTransform4f xf = actor->GetTransform();
  xf.AddTranslation(delta);
  actor->SetTransform(xf);
  if (CScriptPlatformMP1* const platform = TCastToPtr< CScriptPlatformMP1 >(actor)) {
    platform->DragSlaves(mgr, moved, delta);
  }
}

bool CScriptPlatformMP1::IsInMovedList(TUniqueId id, const TIdList& moved) {
  for (TIdList::const_iterator it = moved.begin(); it != moved.end(); ++it) {
    if (*it == id) {
      return true;
    }
  }
  return false;
}

void CScriptPlatformMP1::DragSlaves(CStateManager& mgr, TIdList& moved, const CVector3f& delta) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (rstl::vector< SRiders >::iterator it = mSlavesStatic.begin(); it != mSlavesStatic.end(); ++it) {
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->mId))) {
      DragSlave(mgr, moved, actor, delta);
    }
  }
  rstl::vector< SRiders >::iterator it = mSlavesDynamic.begin();
  while (it != mSlavesDynamic.end()) {
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->mId))) {
      DragSlave(mgr, moved, actor, delta);
      ++it;
    } else {
      it = mSlavesDynamic.erase(it);
    }
  }
}

void CScriptPlatformMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (HasAnimation()) {
    if (!mControlledAnimation) {
      UpdateAnimation(dt, mgr, true);
    }
    if (mRainSplashes) {
      CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      const CEnvFxManagerMP1* const envFx = logic.GetEnvFxManager();
      if (envFx->IsEffectActive(NGameAreaMP1::kEFX_Rain) && HasModelData() && envFx->GetRainMagnitude() > 0.f) {
        logic.GetActorModelParticles()->StartRainSplashes(*this, mgr, mMaxRainSplashes, mRainGenRate, 0.f);
      }
    }
  }
  if (!mSlavesStatic.empty() || !mSlavesDynamic.empty()) {
    TIdList moved;
    DragSlaves(mgr, moved, mDragDelta);
  }
  if (!mDead && HealthInfo(mgr)->GetHP() <= 0.f) {
    mDead = true;
    SendScriptMsgs(kSS_Dead, mgr, kSM_None);
  }
}

CHealthInfoMP1* CScriptPlatformMP1::HealthInfo(CStateManager&) { return &mHealth; }

const CDamageVulnerabilityMP1* CScriptPlatformMP1::GetDamageVulnerability() const { return &mDamageVulnerability; }

void CScriptPlatformMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) {
  switch (msg) {
  case kSM_Decrement:
    if (CGenericSplineControlGOC* const spline =
            CGenericSplineControlGOC::CastToPtr(mgr.ObjectManager().GetComponentById(mDriverId))) {
      spline->SetTime(mgr, static_cast< const SLdrGenericSplineControl& >(spline->GetProperties()).mSpline.GetMaxTime());
      spline->SetDeltaTimeScalar(FastReciprocalF(mFadeOutTime));
      spline->SetDirection(CTimePlaybackManager::kD_Backward);
      spline->Start();
    } else {
      x4dc_ = CScriptColorModulateMP1::FadeOutHelper(mgr, GetUniqueId(), x4dc_, mFadeOutTime, x4e0_7_);
    }
    break;
  case kSM_Increment:
    if (!GetActive()) {
      GameLogicMP1(mgr).DeliverScriptMsg(this, GetUniqueId(), kSM_Activate);
    }
    if (CGenericSplineControlGOC* const spline =
            CGenericSplineControlGOC::CastToPtr(mgr.ObjectManager().GetComponentById(mDriverId))) {
      spline->SetTime(mgr, 0.f);
      spline->SetDeltaTimeScalar(FastReciprocalF(mFadeInTime));
      spline->SetDirection(CTimePlaybackManager::kD_Forward);
      spline->Start();
    } else {
      x4dc_ = CScriptColorModulateMP1::FadeInHelper(mgr, GetUniqueId(), x4dc_, mFadeInTime, x4e0_7_);
    }
    break;
  case kSM_Next: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    mTargetWaypoint = GetNext(mCurrentWaypoint, mgr);
    if (mTargetWaypoint == kInvalidUniqueId) {
      logic.DeliverScriptMsg(this, GetUniqueId(), kSM_Stop);
    } else if (CScriptWaypointMP1* const waypoint =
                   TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(mTargetWaypoint))) {
      mCurrentSpeed = 0.f;
      Stop(mgr);
      mDragDelta = waypoint->GetTranslation() - GetTranslation();
      SetTranslation(waypoint->GetTranslation());
      mCurrentWaypoint = mTargetWaypoint;
      mTargetWaypoint = GetNext(mCurrentWaypoint, mgr);
      logic.DeliverScriptMsg(waypoint, GetUniqueId(), kSM_Arrived);
      if (!mSlavesStatic.empty() || !mSlavesDynamic.empty()) {
        TIdList moved;
        DragSlaves(mgr, moved, mDragDelta);
      }
      mDragDelta = CVector3f(0.f, 0.f, 0.f);
    }
    break;
  }
  case kSM_Reset:
    mDead = false;
    mHealth = mInitialHealth;
    break;
  case kSM_Start: {
    mTargetWaypoint = GetNext(mCurrentWaypoint, mgr);
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (mTargetWaypoint == kInvalidUniqueId) {
      logic.DeliverScriptMsg(this, GetUniqueId(), kSM_Stop);
    } else if (const CScriptWaypointMP1* const waypoint =
                   TCastToConstPtr< CScriptWaypointMP1 >(logic.GetObjectById(mTargetWaypoint))) {
      mCurrentSpeed = waypoint->GetSpeed();
    }
    break;
  }
  case kSM_Stop:
    mCurrentSpeed = 0.f;
    Stop(mgr);
    break;
  case kSM_AddPlatformRider:
    AddRider(mRiders, id, this, mgr);
    break;
  case kSM_Registered:
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                               CMaterialListMP1(kMT_Solid),
                               CMaterialListMP1(kMT_NoStaticCollision, kMT_NoPlatformCollision, kMT_Platform)));
    break;
  case kSM_Deleted:
    DecayRiders(mRiders, 1.66666675f, mgr);
    break;
  case kSM_InitializedInArea:
    BuildSlaveList(mgr);
    break;
  default:
    break;
  }
  CPhysicsActorMP1::AcceptScriptMsg(msg, id, mgr);
}

void CScriptPlatformMP1::MaterialListChanged(CStateManager& mgr) {
  UpdateDecalFlags();
  CPhysicsObject* const object = PhysicsObject(mgr);
  if (object == nullptr) {
    CPhysicsActorMP1::MaterialListChanged(mgr);
    return;
  }
  const CCollisionMaterial& material = object->GetState().GetCollisionMaterial();
  const CMaterialListMP1 before = NGamePhysicsUtilsMP1::TranslateCollisionMaterial(material);
  CPhysicsActorMP1::MaterialListChanged(mgr);
  const CMaterialListMP1 after = NGamePhysicsUtilsMP1::TranslateCollisionMaterial(material);
  if (!before.HasMaterial(kMT_Solid) && after.HasMaterial(kMT_Solid) && x4e0_6_) {
    CCollisionMaterial changed = material;
    changed.RemoveFilters(0x36000);
    object->State().SetCollisionMaterial(changed);
  }
}

rstl::ncrc_ptr< CCollidableObject > CScriptPlatformMP1::GetCollisionPrimitive() const {
  if (mCollisionTree.get() == nullptr) {
    return CPhysicsActorMP1::GetCollisionPrimitive();
  }
  return mCollisionTree;
}

CTransform4f CScriptPlatformMP1::GetPrimitiveTransform() const {
  CTransform4f xf = GetTransform();
  xf.AddTranslation(GetPrimitiveOffset());
  return xf;
}

void CScriptPlatformMP1::SplashThink(const CAABox&, const CFluidPlaneMP1&, float, CStateManager&) const {}

void CScriptPlatformMP1::AddSlave(TUniqueId id, CStateManager& mgr) {
  if (rstl::find(mSlavesDynamic.begin(), mSlavesDynamic.end(), id) != mSlavesDynamic.end()) {
    return;
  }
  if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
    actor->AddMaterial(kMT_PlatformSlave, mgr);
    const CTransform4f xf = GetTransform().GetQuickInverse() * actor->GetTransform();
    mSlavesDynamic.reserve_back(1);
    mSlavesDynamic.push_back(SRiders(id, xf));
  }
}

void CScriptPlatformMP1::RemoveSlave(TUniqueId id, CStateManager& mgr) {
  const rstl::vector< SRiders >::iterator it = rstl::find(mSlavesDynamic.begin(), mSlavesDynamic.end(), id);
  if (it != mSlavesDynamic.end()) {
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(it->mId))) {
      actor->RemoveMaterial(kMT_PlatformSlave, mgr);
    }
    mSlavesDynamic.erase(it);
  }
}

bool CScriptPlatformMP1::IsRider(TUniqueId id) const {
  return rstl::find(mRiders.begin(), mRiders.end(), id) != mRiders.end();
}

bool CScriptPlatformMP1::IsSlave(TUniqueId id) const {
  return rstl::find(mSlavesStatic.begin(), mSlavesStatic.end(), id) != mSlavesStatic.end() ||
         rstl::find(mSlavesDynamic.begin(), mSlavesDynamic.end(), id) != mSlavesDynamic.end();
}

// Where to push the player: away from what of the platform faces the way it moves the most. No direction when they
// stand on a face of it. The name is a guess.
static inline CVector3f PushDirection(const CCollisionInfoList& list, const CVector3f& moved, TPhysicsObjectId player,
                                      TUniqueId platform) {
  const CVector3f direction = moved.AsNormalizedOrZero();
  const CVector3f back = -direction;
  CVector3f best = direction;
  bool found = false;
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& contact = OtherContact(impact, player);
    if (contact.GetScriptObjectId() != platform) {
      continue;
    }
    if (NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal())) {
      if (contact.GetType() == CCollisionContact::kCT_Face) {
        return CVector3f(0.f, 0.f, 0.f);
      }
    } else {
      const CVector3f normal = -contact.GetNormal();
      if (CVector3f::Dot(back, normal) > CVector3f::Dot(back, best)) {
        best = normal;
        found = true;
      }
    }
  }
  return found ? best : back;
}

CQuaternion CScriptPlatformMP1::MovePlatform(float dt, CStateManager& mgr, CVector3f& moved) {
  TUniqueId nextWaypoint = mTargetWaypoint;
  moved = CVector3f::skZeroVector;
  if (nextWaypoint == kInvalidUniqueId) {
    nextWaypoint = GetNext(mCurrentWaypoint, mgr);
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CScriptWaypointMP1* const next = TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(nextWaypoint));
  if (next != nullptr && mCurrentWaypoint != kInvalidUniqueId && !next->GetActive()) {
    nextWaypoint = GetNext(mCurrentWaypoint, mgr);
    if (nextWaypoint == kInvalidUniqueId) {
      const CScriptWaypointMP1* const current = TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(mCurrentWaypoint));
      if (current != nullptr && current->GetActive()) {
        nextWaypoint = mCurrentWaypoint;
      }
    }
  }
  if (nextWaypoint == kInvalidUniqueId) {
    return CQuaternion::sNoRotation;
  }

  const float rate = 1.f / dt;
  while (nextWaypoint != kInvalidUniqueId) {
    CScriptWaypointMP1* const waypoint = TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(nextWaypoint));
    if (waypoint == nullptr) {
      nextWaypoint = kInvalidUniqueId;
      break;
    }
    const CVector3f delta = waypoint->GetTranslation() - GetTranslation();
    if (close_enough(delta, CVector3f::skZeroVector, 0.02f)) {
      mCurrentWaypoint = nextWaypoint;
      logic.DeliverScriptMsg(waypoint, GetUniqueId(), kSM_Arrived);
      const bool stopped = close_enough(mCurrentSpeed, 0.f, 0.02f);
      nextWaypoint = GetNext(mCurrentWaypoint, mgr);
      if (stopped) {
        mCurrentSpeed = 0.f;
        Stop(mgr);
      }
      if (nextWaypoint != kInvalidUniqueId) {
        continue;
      }
      logic.DeliverScriptMsg(this, GetUniqueId(), kSM_Stop);
    }

    if (close_enough(delta, CVector3f::skZeroVector, 0.02f)) {
      mDragDelta = waypoint->GetTranslation() - GetTranslation();
      moved = mDragDelta;
      MoveToWR(mgr, GetTranslation(), dt);
    } else {
      const CVector3f step = mCurrentSpeed * delta.AsNormalized() * dt;
      if (step.MagSquared() > delta.MagSquared()) {
        mDragDelta = waypoint->GetTranslation() - GetTranslation();
        moved = mDragDelta;
        MoveToWR(mgr, waypoint->GetTranslation(), dt);
      } else {
        mDragDelta = step;
        moved = mDragDelta;
        MoveToWR(mgr, step + GetTranslation(), dt);
      }
    }

    CPlayerMP1* const player = logic.GetPlayer();
    TIdList nearList;
    logic.BuildColliderList(nearList, *this, GetMotionVolume(mgr, dt));
    TIdList others;
    bool playerNear = false;
    bool pushPlayer = false;
    for (TIdList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
      if (!IsRider(*it) && !IsSlave(*it)) {
        others.push_back(*it);
        if (*it == player->GetUniqueId()) {
          pushPlayer = Ship1_ShouldResolveCollisionForObject(*player);
          playerNear = true;
        }
      }
    }
    if (others.empty() || !(playerNear || mDetectCollision)) {
      break;
    }

    const CMotionStateMP1 state = PredictMotion(mgr, dt);
    moved = state.GetTranslation();
    CCollisionInfoList list;
    const CPassAllCollisionFilter filter;
    MoveCollisionPrimitive(mgr, state.GetTranslation());
    const bool collision =
        NCollisionMP1::DetectDynamicCollisionBoolean(GetCollisionPrimitive(), GetPrimitiveTransform(), others, mgr);
    bool hitsPlayer = false;
    if (playerNear && collision) {
      hitsPlayer = CCollidableObject::GetCollision(*player->GetCollisionPrimitive(), player->GetTransform(),
                                                   *GetCollisionPrimitive(), GetPrimitiveTransform(), filter, list);
    }
    MoveCollisionPrimitive(mgr, CVector3f::skZeroVector);
    if (!collision && !mSquishedRider) {
      break;
    }

    if (pushPlayer && hitsPlayer && list.GetImpacts().size() > 0) {
      const CVector3f direction = PushDirection(list, moved, player->GetPhysicsObjectId(), GetUniqueId());
      if (direction.IsNonZero()) {
        Ship1_ResolveCollisionVsObject(rate * moved, *player, direction, mgr, 0.f);
      }
    }
    if (!mDetectCollision) {
      if (!x4e0_8_) {
        SetVelocityWR(mgr, CVector3f::skZeroVector);
        moved = CVector3f::skZeroVector;
      }
      break;
    }
    SetVelocityWR(mgr, CVector3f::skZeroVector);
    moved = CVector3f::skZeroVector;
    if (mCollisionRecoverDelay <= 0.f && !mSquishedRider) {
      mCollisionRecoverDelay = 0.035f;
      break;
    }
    mSquishedRider = false;
    const TUniqueId previous = nextWaypoint;
    nextWaypoint = GetNext(nextWaypoint, mgr);
    if (mTargetWaypoint == nextWaypoint || previous == mTargetWaypoint) {
      mMoveDelay = 0.035f;
      break;
    }
  }
  mTargetWaypoint = nextWaypoint;
  return CQuaternion::sNoRotation;
}

void CScriptPlatformMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CActorMP1::PreRender(mgr, frustum);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!GetPreRenderClipped() && !close_enough(mXrayAlpha, 1.f)) {
    if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay && !mSetXrayDrawFlags) {
      SetAlpha(mXrayAlpha);
    } else {
      ClearAlpha();
    }
  }
  if (logic.GetObjectById(x4d4_) == nullptr) {
    x4d4_ = kInvalidUniqueId;
  }
}

void CScriptPlatformMP1::SetDamageVulnerability(const CDamageVulnerabilityMP1& vulnerability) {
  mDamageVulnerability = vulnerability;
}

CVector3f CScriptPlatformMP1::GetOrbitPosition(const CStateManager& mgr) const { return GetAimPosition(mgr, 0.f); }

CVector3f CScriptPlatformMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (GetTouchBounds().valid()) {
    return GetTouchBounds()->GetCenterPoint();
  }
  return CPhysicsActorMP1::GetAimPosition(mgr, dt);
}

CAABox CScriptPlatformMP1::GetSortingBounds(const CStateManager& mgr) const {
  if (x4d4_ == kInvalidUniqueId) {
    if (!close_enough(x4d8_, 1.f)) {
      const CAABox bounds = CActorMP1::GetSortingBounds(mgr);
      const CVector3f center = bounds.GetCenterPoint();
      const CVector3f half = x4d8_ * 0.5f * (bounds.GetMaxPoint() - bounds.GetMinPoint());
      return CAABox(center - half, center + half);
    }
  } else if (const CEntityMP1* const trigger = GameLogicMP1(mgr).GetObjectById(x4d4_)) {
    return static_cast< const CScriptTriggerMP1* >(trigger)->GetTriggerBoundsWR();
  }
  return CActorMP1::GetSortingBounds(mgr);
}

void CScriptPlatformMP1::Render(const CStateManager& mgr) const { CPhysicsActorMP1::Render(mgr); }
