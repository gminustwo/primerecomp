#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Physics/CPhysicsCapsuleGroundMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsGroundMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsPassAllFilter.hpp"
#include "Kyoto/Physics/CPhysicsPlayerJumpThroughFilter.hpp"
#include "Kyoto/Physics/CPhysicsSweptMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/CDynamicCapsule.hpp"
#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/CDynamicSphere.hpp"

static NScriptMsg::EScriptLink skToucher = {0x3dc2d34a};

static const float skMaxUpVelocity = 30000.f;

// The component when it has that interface.
template < typename T >
static inline T* InterfaceCast(CGameObjectComponent* component, uint type) {
  return component != nullptr && uint(component->GetInterfaceType()) == type ? static_cast< T* >(component) : nullptr;
}

static inline CQuaternion ConjugateOf(const CQuaternion& q) {
  return CQuaternion(q.GetScalar(), -q.AxisX(), -q.AxisY(), -q.AxisZ());
}

// A floor the object stands on, and not one that sticks out of a wall.
static inline bool StandsOn(const TPhysicsObjectId& id, const CCollisionContact& contact,
                            const CCollisionInfoList& list) {
  return NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal()) &&
         !NPhysicsUtils::is_floor_contact_behindwall(id, contact, list);
}

COMPONENT_CASTS_SOURCE(CDynamicActorCollisionGOC, 0x21c57d2b)

COMPONENT_TYPE_SOURCE(CDynamicActorCollisionGOC, 0x21c57d2b)

inline const CPhysicsObject* CDynamicActorCollisionGOC::Object(const CStateManager& mgr) const {
  return mPhysicsObjectId != kInvalidPhysicsObjectId ? mgr.PhysicsWorld()->GetPhysicsObjectById(mPhysicsObjectId)
                                                     : nullptr;
}

void CDynamicActorCollisionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xc43359a2:
    OnAction_Reset(mgr, msg);
    break;
  }
}

void CDynamicActorCollisionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mPrePhysicsUpdateSlot.Disconnect();
  mPostPhysicsUpdateSlot.Disconnect();
  mTransformChangedExternallySlot.Disconnect();
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(mPhysicsObjectId);
    mPhysicsObjectId = kInvalidPhysicsObjectId;
  }
}

void CDynamicActorCollisionGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(mPhysicsObjectId);
    mPhysicsObjectId = kInvalidPhysicsObjectId;
  }
  mColliders.clear();
  SetupPhysicsObject(mgr);
}

CDynamicActorCollisionGOC::CDynamicActorCollisionGOC(SGOComponentInfo& info)
: IPhysicsGOC(info)
, mPrePhysicsUpdateSlot(*this, &CDynamicActorCollisionGOC::PrePhysicsUpdate)
, mPostPhysicsUpdateSlot(*this, &CDynamicActorCollisionGOC::PostPhysicsUpdate)
, mTransformChangedExternallySlot(*this, &CDynamicActorCollisionGOC::TransformChangedExternally)
, mPrimitive(
      IDynamicPhysicsPrimitive::BuildFromScriptData(InterfaceOf< SLdrIDynamicPhysicsPrimitive >(GetProperties().x18_)))
, mPhysicsObjectId(kInvalidPhysicsObjectId)
, mMovementType(kMT_Unknown1)
, mTimeInMovementType(0.f)
, mOverrideAddForce()
, mGroundReaction(-1)
, mCachedFallSpeed(0.f)
, mTransformChanged(false) {}

// Whoever moved the object didn't tell the physics: it gets there within the update.
void CDynamicActorCollisionGOC::PrePhysicsUpdate(CStateManager& mgr, float dt) {
  if (!mTransformChanged || !(mPhysicsObjectId != kInvalidPhysicsObjectId)) {
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  CPhysicsObject* const object = Object(mgr);
  if (object == nullptr) {
    return;
  }
  CPhysicsState& state = object->State();
  const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
  const CTransform4f& xf = entity.Placement().mTransform;
  const CVector3f offset = xf.GetColumn(3) - state.GetTranslation();
  if (!close_enough(offset, CVector3f::skZeroVector, 0.0001f)) {
    state.AddMomentumlessImpulse(perSecond * (state.GetMass() * offset));
  }
  const CQuaternion turn = CQuaternion::Multiply(CQuaternion::FromMatrix(xf), ConjugateOf(state.GetRotation()));
  if (!close_enough(turn, CQuaternion::sNoRotation, 0.001f)) {
    state.AddMomentumlessAngularImpulse(CAxisAngle(perSecond * CAxisAngle::FromQuaternion(turn)));
  }
}

void CDynamicActorCollisionGOC::PostPhysicsUpdate(CStateManager& mgr, float dt) {
  mPreUpdateSignal.Send(mgr, *this);
  if (const CPhysicsObject* const object = Object(mgr)) {
    EntityGOC()->SetTransform(object->GetTransform());
    mTransformChanged = false;
    const CPhysicsState& state = object->GetState();
    if (state.GetObjectState() == CPhysicsState::kOS_OnGround) {
      if (mMovementType == kMT_Unknown1) {
        SetMovementType(mgr, kMT_Unknown0);
      }
    } else if (state.GetObjectState() == CPhysicsState::kOS_OffGround && mMovementType == kMT_Unknown0) {
      SetMovementType(mgr, kMT_Unknown1);
    }
    if (mMovementType == kMT_Unknown1) {
      mCachedFallSpeed = -state.GetVelocity().GetY();
    }
    const CCollisionInfoList& list = state.GetLastCollisionInfo();
    if (!list.GetInfos().empty()) {
      mCollidedWithSignal.Send(mgr, *this, list);
      for (const CCollisionInfo& info : list.GetInfos()) {
        if (info.GetImpactCount() <= 0) {
          continue;
        }
        const TUniqueId other = info.GetImpact(list, 0).GetOtherContact(GetUniqueId()).GetScriptObjectId();
        IPhysicsGOC* const physics = InterfaceCast< IPhysicsGOC >(mgr.ObjectManager().ComponentById(other), 0xfbbdacd);
        if (physics == nullptr) {
          continue;
        }
        const CPhysicsObject* const otherObject = physics->GetPhysicsObject(mgr);
        if (otherObject != nullptr && otherObject->GetState().GetCollisionObject().get() != nullptr &&
            otherObject->GetState().GetCollisionFilter()->Passes(*state.GetCollisionObject(),
                                                                 state.GetCollisionMaterial())) {
          physics->SendReciprocalCollidedWith(mgr, list);
        }
      }
    }
  }
  mPostUpdateSignal.Send(mgr, *this, dt);
  mTimeInMovementType += dt;
}

void CDynamicActorCollisionGOC::TransformChangedExternally(const CEntityGOC& entity) { mTransformChanged = true; }

CDynamicActorCollisionGOC::~CDynamicActorCollisionGOC() {}

void CDynamicActorCollisionGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  SetupPhysicsObject(mgr);
}

void CDynamicActorCollisionGOC::SetupPhysicsObject(CStateManager& mgr) {
  CPhysicsWorld& world = *mgr.PhysicsWorld();
  const CEntityGOC& entity = *EntityGOC();
  const rstl::rc_ptr< ICollisionFilter > filter(NEW CPassAllCollisionFilter());
  rstl::rc_ptr< IPhysicsCollisionResultFilter > resultFilter;
  if (GetProperties().x66_) {
    resultFilter = rstl::rc_ptr< IPhysicsCollisionResultFilter >(NEW CPhysicsPlayerJumpThroughFilter());
  } else {
    resultFilter = rstl::rc_ptr< IPhysicsCollisionResultFilter >(NEW CPhysicsPassAllFilter());
  }
  int shape = -1;
  if (mPrimitive.get() != nullptr) {
    const rstl::ncrc_ptr< CCollidableObject > collidable(mPrimitive->BuildCollidableObject(mgr, *this));
    shape = collidable->GetObjectType();
    CVector3f inertia = CVector3f::skOneVector;
    if (GetProperties().x6a_) {
      inertia = NPhysicsUtils::aabox_moment_of_inertia(collidable->GetAABox(), CVector3f::skZeroVector,
                                                       GetProperties().x54_);
    }
    mPhysicsObjectId = world.CreatePhysicsObject(
        collidable, NCollisionFilterUtils::build_collision_material(GetProperties().mCollisionMaterial),
        GetProperties().x54_, CVector3f::skZeroVector, inertia, entity.Placement().mTransform, GetUniqueId(),
        EntityGOC()->GetAreaId(), filter, resultFilter, NPhysicsTypes::kOT_Dynamic);
  }
  CPhysicsObject* const object = Object(mgr);
  if (object == nullptr) {
    return;
  }
  mColliders.resize(4, rstl::rc_ptr< IPhysicsMoverCollider >());
  const SLdrGroundColliderParameters& ground = GetProperties().mGroundColliderParameters;
  if (shape == CCollidableObject::kOT_Capsule) {
    mColliders[kMT_Unknown0] = rstl::rc_ptr< IPhysicsMoverCollider >(
        NEW CPhysicsCapsuleGroundMoverCollider(ground.x0_, ground.x4_, AsReal(ground.x8_), AsReal(ground.xc_)));
  } else {
    mColliders[kMT_Unknown0] = rstl::rc_ptr< IPhysicsMoverCollider >(
        NEW CPhysicsGroundMoverCollider(ground.x0_, ground.x4_, AsReal(ground.x8_), AsReal(ground.xc_), false));
  }
  mColliders[kMT_Unknown1] = rstl::rc_ptr< IPhysicsMoverCollider >(NEW CPhysicsSteppedMoverCollider(
      CPhysicsSteppedMoverCollider::EGroundReaction(GetProperties().x69_), skMaxUpVelocity));
  mColliders[kMT_Unknown2] = rstl::rc_ptr< IPhysicsMoverCollider >(
      NEW CPhysicsSteppedMoverCollider(CPhysicsSteppedMoverCollider::kGR_Unknown1, skMaxUpVelocity));
  mColliders[kMT_Unknown3] = rstl::rc_ptr< IPhysicsMoverCollider >(NEW CPhysicsSweptMoverCollider());
  if (mGroundCheck.valid()) {
    SteppedCollider(kMT_Unknown1).SetGroundCheckCallback(*mGroundCheck);
  }
  if (mInAirImpactResponse.valid()) {
    SteppedCollider(kMT_Unknown1).SetImpactResponseCallback(*mInAirImpactResponse);
    SteppedCollider(kMT_Unknown2).SetImpactResponseCallback(*mInAirImpactResponse);
  }
  if (mGroundReaction != -1) {
    SteppedCollider(kMT_Unknown1).SetGroundReaction(CPhysicsSteppedMoverCollider::EGroundReaction(mGroundReaction));
  }
  ResetMovementType(mgr);
  ResetGravity(mgr);
  CPhysicsState& state = object->State();
  state.SetBaseCoefficientOfRestitution(AsReal(GetProperties().x5c_));
  state.SetBaseCoefficientOfKineticFriction(AsReal(GetProperties().x60_));
  state.SetCanBeRidden(GetProperties().x67_);
  state.SetActive(IsReallyActive());
  UpdateTouchableBounds(mgr, *object);
}

void CDynamicActorCollisionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CPhysicsObject* const object = Object(mgr)) {
    object->TeleportObject(EntityGOC()->Placement().mTransform, CPhysicsObject::kRP_No);
    UpdateTouchableBounds(mgr, *object);
  }
}

CPhysicsObject* CDynamicActorCollisionGOC::PhysicsObject(CStateManager& mgr) { return Object(mgr); }

void CDynamicActorCollisionGOC::UpdateTouchableBounds(CStateManager& mgr, const CPhysicsObject& object) {
  const TUniqueId toucher = FindLinkedObject(mgr.ObjectManager(), skToucher);
  if (ITouchableGOC* const touchable = InterfaceCast< ITouchableGOC >(mgr.ObjectManager().ComponentById(toucher), 0x3f069be4)) {
    touchable->SetBoundingBox(object.GetState().GetCollisionObject()->GetAABox());
  }
}

void CDynamicActorCollisionGOC::EntityLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  if (CPhysicsObject* const object = Object(mgr)) {
    object->TeleportObject(EntityGOC()->Placement().mTransform, CPhysicsObject::kRP_No);
  }
}

void CDynamicActorCollisionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->PrePhysicsUpdate().Connect(mPrePhysicsUpdateSlot);
  mPrePhysicsUpdateSlot.SetActive(active && GetProperties().x68_);
  EntityGOC()->GetArea()->PostPhysicsUpdate().Connect(mPostPhysicsUpdateSlot);
  mPostPhysicsUpdateSlot.SetActive(active);
  EntityGOC()->TransformSignal().Connect(mTransformChangedExternallySlot);
  mTransformChangedExternallySlot.SetActive(active);
}

void CDynamicActorCollisionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mPrePhysicsUpdateSlot.SetActive(active && GetProperties().x68_);
  mPostPhysicsUpdateSlot.SetActive(active);
  mTransformChangedExternallySlot.SetActive(active);
  if (CPhysicsObject* const object = Object(mgr)) {
    object->State().SetActive(active);
  }
}

NGeneration::EResetResult
CDynamicActorCollisionGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  mMovementType = kMT_Unknown1;
  mTimeInMovementType = 0.f;
  mGroundReaction = -1;
  mCachedFallSpeed = 0.f;
  mTransformChanged = false;
  if (CPhysicsObject* const object = Object(mgr)) {
    object->ForceScriptObjectIdChange(GetUniqueId());
  }
  RestoreDefaultCollisionMaterial(mgr);
  ResetMovementType(mgr);
  ResetGravity(mgr);
  EntityLoaded_SharedWithGenerationReset(mgr);
  return NGeneration::kRR_Ready;
}

void CDynamicActorCollisionGOC::RestoreDefaultCollisionMaterial(CStateManager& mgr) {
  SetCollisionMaterial(mgr, NCollisionFilterUtils::build_collision_material(GetProperties().mCollisionMaterial));
}

void CDynamicActorCollisionGOC::ResetMovementType(CStateManager& mgr) {
  SetMovementType(mgr, GetProperties().x64_ ? kMT_Unknown0 : kMT_Unknown2);
}

void CDynamicActorCollisionGOC::ResetGravity(CStateManager& mgr) {
  if (!GetProperties().x65_) {
    return;
  }
  if (CPhysicsObject* const object = Object(mgr)) {
    object->State().SetConstantForce(GetWeight());
  }
}

void CDynamicActorCollisionGOC::Reset(CStateManager& mgr) {
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(mPhysicsObjectId);
    mPhysicsObjectId = kInvalidPhysicsObjectId;
  }
  mColliders.clear();
  SetupPhysicsObject(mgr);
}

const CPhysicsObject* CDynamicActorCollisionGOC::GetPhysicsObject(const CStateManager& mgr) const {
  return Object(mgr);
}

// The object's own filter decides first which of them count.
void CDynamicActorCollisionGOC::SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) {
  if (const CPhysicsObject* const object = Object(mgr)) {
    CCollisionInfoList filtered;
    const IPhysicsCollisionResultFilter& filter = *object->GetState().GetCollisionResultFilter();
    const CPhysicsMotionState state = object->PredictMotionState(*mgr.PhysicsWorld(), 0.f);
    filter.Filter(*mgr.PhysicsWorld(), 0, state, object->GetId(), list, filtered);
    mCollidedWithSignal.Send(mgr, *this, filtered);
    return;
  }
  mCollidedWithSignal.Send(mgr, *this, list);
}

void CDynamicActorCollisionGOC::SetMovementType(CStateManager& mgr, EMovementType type) {
  if (!mColliders.empty()) {
    if (CPhysicsObject* const object = Object(mgr)) {
      object->State().SetMoverCollider(mColliders[type]);
    }
  }
  if (mMovementType != type) {
    mMovementType = type;
    mTimeInMovementType = 0.f;
    if (type == kMT_Unknown1 || type == kMT_Unknown2 || type == kMT_Unknown3) {
      mCachedFallSpeed = 0.f;
    }
    mMovementTypeChangedSignal.Send(mgr, *this);
  }
}

CVector3f CDynamicActorCollisionGOC::GetWeight() const {
  return GetProperties().x54_ * CVector3f(0.f, -1.f, 0.f) * GetProperties().x58_;
}

TUniqueId CDynamicActorCollisionGOC::GetTouchableId(const CStateManager& mgr) const {
  return FindLinkedObject(mgr.GetObjectManager(), skToucher);
}

rstl::single_ptr< ISlot > CDynamicActorCollisionGOC::AddCollidedWithCallback(
    TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const CCollisionInfoList& > callback) {
  return mCollidedWithSignal.Connect(callback);
}

rstl::single_ptr< ISlot > CDynamicActorCollisionGOC::AddPreUpdateCallback(
    TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC& > callback) {
  return mPreUpdateSignal.Connect(callback);
}

rstl::single_ptr< ISlot > CDynamicActorCollisionGOC::AddPostUpdateCallback(
    TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const float > callback) {
  return mPostUpdateSignal.Connect(callback);
}

rstl::single_ptr< ISlot > CDynamicActorCollisionGOC::AddMovementTypeChangedCallback(
    TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC& > callback) {
  return mMovementTypeChangedSignal.Connect(callback);
}

void CDynamicActorCollisionGOC::SetGroundCheckCallback(const CPhysicsSteppedMoverCollider::ground_check& callback) {
  mGroundCheck = callback;
  SteppedCollider(kMT_Unknown1).SetGroundCheckCallback(callback);
}

void CDynamicActorCollisionGOC::SetGroundReaction(CPhysicsSteppedMoverCollider::EGroundReaction reaction) {
  mGroundReaction = reaction;
  SteppedCollider(kMT_Unknown1).SetGroundReaction(reaction);
}

void CDynamicActorCollisionGOC::SetInAirImpactResponseCallback(CPhysicsSteppedMoverCollider::impact_response callback) {
  mInAirImpactResponse = callback;
  SteppedCollider(kMT_Unknown1).SetImpactResponseCallback(callback);
  SteppedCollider(kMT_Unknown2).SetImpactResponseCallback(callback);
}

void CDynamicActorCollisionGOC::ConnectCollisionMaterialChangedFunctor(
    const TFunctorR< void, CStateManager&, const CCollisionMaterial& >& functor) {
  MakeRoomForOne(mCollisionMaterialChanged);
  mCollisionMaterialChanged.push_back(functor);
}

void CDynamicActorCollisionGOC::ConnectCollisionFilterChangedFunctor(
    const TFunctorR< void, CStateManager&, const rstl::rc_ptr< ICollisionFilter >& >& functor) {
  MakeRoomForOne(mCollisionFilterChanged);
  mCollisionFilterChanged.push_back(functor);
}

void CDynamicActorCollisionGOC::ConnectOverrideAddForceFunctor(
    const TFunctorR< bool, CStateManager&, const CVector3f&, const TUniqueId >& functor) {
  mOverrideAddForce = functor;
}

bool CDynamicActorCollisionGOC::IsOnAnyFloorCollision(const CStateManager& mgr) const {
  if (const CPhysicsObject* const object = Object(mgr)) {
    const CCollisionInfoList& list = object->GetState().GetLastCollisionInfo();
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      if (StandsOn(mPhysicsObjectId, impact.GetOtherContact(mPhysicsObjectId), list)) {
        return true;
      }
    }
  }
  return false;
}

// 1 is a guess: the filter of something that isn't ground, such as another creature.
bool CDynamicActorCollisionGOC::IsOnGroundCollision(const CStateManager& mgr) const {
  if (const CPhysicsObject* const object = Object(mgr)) {
    const CCollisionInfoList& list = object->GetState().GetLastCollisionInfo();
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const CCollisionContact& contact = impact.GetOtherContact(mPhysicsObjectId);
      if (StandsOn(mPhysicsObjectId, contact, list) && (contact.GetMaterial().GetFilters() & 1) == 0) {
        return true;
      }
    }
  }
  return false;
}

bool CDynamicActorCollisionGOC::IsOnlyOnGroundCollision(const CStateManager& mgr) const {
  const CPhysicsObject* const object = Object(mgr);
  if (object == nullptr) {
    return false;
  }
  bool onGround = false;
  const CCollisionInfoList& list = object->GetState().GetLastCollisionInfo();
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& contact = impact.GetOtherContact(mPhysicsObjectId);
    if (StandsOn(mPhysicsObjectId, contact, list)) {
      if ((contact.GetMaterial().GetFilters() & 1) != 0) {
        return false;
      }
      onGround = true;
    }
  }
  return onGround;
}

// Nothing is bouncy in this game: what looked at the object's collisions is gone.
bool CDynamicActorCollisionGOC::IsOnBouncyFloorCollision(const CStateManager& mgr) const {
  Object(mgr);
  return false;
}

bool CDynamicActorCollisionGOC::TryGetOnBouncyFloorCollision(const CStateManager& mgr, TUniqueId& id) const {
  Object(mgr);
  id = kInvalidUniqueId;
  return false;
}

bool CDynamicActorCollisionGOC::IsOnAnyWallCollision(const CStateManager& mgr) const {
  if (const CPhysicsObject* const object = Object(mgr)) {
    for (const CCollisionImpact& impact : object->GetState().GetLastCollisionInfo().GetImpacts()) {
      const CCollisionContact& contact = impact.GetOtherContact(mPhysicsObjectId);
      if (NCollisionUtils::is_wall(contact.GetMaterial(), contact.GetNormal())) {
        return true;
      }
    }
  }
  return false;
}

int CDynamicActorCollisionGOC::GetSurfaceMovementBehavior(CStateManager& mgr) const { return 0; }

TPhysicsObjectId
CDynamicActorCollisionGOC::GetFirstOnGroundCollisionForObjectType(CStateManager& mgr,
                                                                  NPhysicsTypes::EObjectType type) const {
  if (const CPhysicsObject* const object = Object(mgr)) {
    CPhysicsWorld& world = *mgr.PhysicsWorld();
    for (const CCollisionImpact& impact : object->GetState().GetLastCollisionInfo().GetImpacts()) {
      const CCollisionContact& contact = impact.GetOtherContact(mPhysicsObjectId);
      if (NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal())) {
        const CPhysicsObject* const other = world.PhysicsObjectById(contact.GetPhysicsObjectId());
        if (other != nullptr && other->GetType() == type) {
          return contact.GetPhysicsObjectId();
        }
      }
    }
  }
  return kInvalidPhysicsObjectId;
}

void CDynamicActorCollisionGOC::MoveInOneFrameWR(CStateManager& mgr, const CVector3f& position) {
  if (CPhysicsObject* const object = Object(mgr)) {
    CPhysicsState& state = object->State();
    const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
    state.AddMomentumlessImpulse((position - state.GetTranslation()) * state.GetMass() * perSecond);
  }
}

void CDynamicActorCollisionGOC::MoveToWR_OverrideVelocity(CStateManager& mgr, const CVector3f& position) {
  if (CPhysicsObject* const object = Object(mgr)) {
    CPhysicsState& state = object->State();
    const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
    state.SetVelocity((position - state.GetTranslation()) * perSecond);
  }
}

void CDynamicActorCollisionGOC::RotateInOneFrameWR(CStateManager& mgr, const CQuaternion& rotation) {
  if (CPhysicsObject* const object = Object(mgr)) {
    const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
    const CAxisAngle velocity(CAxisAngle::FromQuaternion(rotation) * perSecond);
    object->State().AddMomentumlessAngularImpulse(
        CAxisAngle(NPhysicsUtils::get_angular_inertia_from_velocity(*object, velocity)));
  }
}

void CDynamicActorCollisionGOC::RotateInOneFrameOR(CStateManager& mgr, const CQuaternion& rotation) {
  if (CPhysicsObject* const object = Object(mgr)) {
    const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
    const CVector3f velocity = CAxisAngle::FromQuaternion(rotation) * perSecond;
    const CAxisAngle turned(object->GetState().GetRotation().Transform(velocity));
    object->State().AddMomentumlessAngularImpulse(
        CAxisAngle(NPhysicsUtils::get_angular_inertia_from_velocity(*object, turned)));
  }
}

void CDynamicActorCollisionGOC::ScaleCollider(float scale) {}

void CDynamicActorCollisionGOC::AddMomentumlessImpulse(CStateManager& mgr, const CVector3f& impulse) {
  if (CPhysicsObject* const object = Object(mgr)) {
    object->State().AddMomentumlessImpulse(impulse);
  }
}

void CDynamicActorCollisionGOC::AddForce(CStateManager& mgr, const CVector3f& force, TUniqueId from) {
  if (mOverrideAddForce && mOverrideAddForce(mgr, force, from)) {
    return;
  }
  if (CPhysicsObject* const object = Object(mgr)) {
    object->State().AddForce(force);
  }
}

CCollisionMaterial CDynamicActorCollisionGOC::GetCollisionMaterial(const CStateManager& mgr) const {
  if (const CPhysicsObject* const object = Object(mgr)) {
    return object->GetState().GetCollisionMaterial();
  }
  return CCollisionMaterial::DefaultCollisionMaterial();
}

void CDynamicActorCollisionGOC::SetCollisionMaterial(CStateManager& mgr, const CCollisionMaterial& material) {
  CPhysicsObject* const object = Object(mgr);
  if (object != nullptr && object->GetState().GetCollisionMaterial() != material) {
    object->State().SetCollisionMaterial(material);
    for (const TFunctorR< void, CStateManager&, const CCollisionMaterial& >& functor : mCollisionMaterialChanged) {
      functor(mgr, material);
    }
  }
}

const ICollisionFilter* CDynamicActorCollisionGOC::GetCollisionFilter(const CStateManager& mgr) const {
  if (const CPhysicsObject* const object = Object(mgr)) {
    return object->GetState().GetCollisionFilter().get();
  }
  [[clang::no_destroy]] static const CPassAllCollisionFilter skPassAll;
  return &skPassAll;
}

rstl::rc_ptr< const ICollisionFilter >
CDynamicActorCollisionGOC::GetCollisionFilterConstPtr(const CStateManager& mgr) const {
  if (const CPhysicsObject* const object = Object(mgr)) {
    return object->GetState().GetCollisionFilter();
  }
  return rstl::rc_ptr< const ICollisionFilter >();
}

void CDynamicActorCollisionGOC::SetCollisionFilter(CStateManager& mgr, const rstl::rc_ptr< ICollisionFilter >& filter) {
  CPhysicsObject* const object = Object(mgr);
  if (object != nullptr && object->GetState().GetCollisionFilter().get() != filter.get()) {
    object->State().SetCollisionFilter(filter);
    for (const TFunctorR< void, CStateManager&, const rstl::rc_ptr< ICollisionFilter >& >& functor :
         mCollisionFilterChanged) {
      functor(mgr, filter);
    }
  }
}

void CDynamicActorCollisionGOC::SetCollisionObject(CStateManager& mgr, rstl::ncrc_ptr< CCollidableObject > collidable) {
  if (CPhysicsObject* const object = Object(mgr)) {
    object->SetCollisionObject(collidable);
    UpdateTouchableBounds(mgr, *object);
  }
}

float CDynamicActorCollisionGOC::GetGravitationalAcceleration() const { return GetProperties().x58_; }

float CDynamicActorCollisionGOC::GetMass() const { return GetProperties().x54_; }

float CDynamicActorCollisionGOC::GetStepUpDistance() const { return GetProperties().mGroundColliderParameters.x0_; }

float CDynamicActorCollisionGOC::GetStepDownDistance() const { return GetProperties().mGroundColliderParameters.x4_; }

TAreaId CDynamicActorCollisionGOC::GetLastCollidedArea(const CStateManager& mgr) const {
  if (const CPhysicsObject* const object = Object(mgr)) {
    for (const CCollisionImpact& impact : object->GetState().GetLastCollisionInfo().GetImpacts()) {
      const TUniqueId other = impact.GetOtherContact(mPhysicsObjectId).GetScriptObjectId();
      if (const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(other)) {
        return component->EntityGOC()->GetAreaId();
      }
    }
  }
  return kInvalidAreaUniqueId;
}

float CDynamicActorCollisionGOC::GetCachedFallSpeed() const { return mCachedFallSpeed; }

float CDynamicActorCollisionGOC::GetPrimitiveShapeRadius() const {
  if (mPrimitive.get() != nullptr) {
    switch (uint(mPrimitive->GetTypedefInterfaceType())) {
    case 0x29be1666:
      return static_cast< const CDynamicSphere& >(*mPrimitive).GetRadius();
    case 0x3e5d2d22:
      return static_cast< const CDynamicCapsule& >(*mPrimitive).GetRadius();
    }
  }
  return 0.f;
}

COMPONENT_CONSTRUCT(CDynamicActorCollisionGOC)
COMPONENT_SIZE(CDynamicActorCollisionGOC)
