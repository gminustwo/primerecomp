#include "MetroidPrime/Components/CActorCollisionGOC.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsPassAllFilter.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Components/CTouchGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBounceJumpEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTouch.hpp"

static NScriptMsg::EScriptEvent skBounced = {0x9812c3c7};
static NScriptMsg::EScriptLink skToucher = {0x303a3052};

static inline CMatrix3d AsMatrix3d(const CMatrix3f& m) {
  return CMatrix3d(m.Get(0, 0), m.Get(0, 1), m.Get(0, 2), m.Get(1, 0), m.Get(1, 1), m.Get(1, 2), m.Get(2, 0),
                   m.Get(2, 1), m.Get(2, 2));
}

static inline CQuaternion ConjugateOf(const CQuaternion& q) {
  return CQuaternion(q.GetScalar(), -q.AxisX(), -q.AxisY(), -q.AxisZ());
}

static inline SGOComponentInfo& SetActive(SGOComponentInfo& info) {
  info.mActive = static_cast< const SLdrActorCollision& >(*info.mProperties).x60_;
  return info;
}

// The component when it has that interface.
template < typename T >
static inline T* InterfaceCast(CGameObjectComponent* component, uint type) {
  return component != nullptr && uint(component->GetInterfaceType()) == type ? static_cast< T* >(component) : nullptr;
}

// What touches the object is given to it without a word from the level's data.
static inline SLdrTouch MakeToucherProperties(const CStateManager& mgr) {
  SLdrTouch properties;
  properties.x110_ = false;
  properties.x111_ = false;
  properties.mCommonTouchData.x0_ = mgr.TouchManager()->GetDefaultFilters();
  properties.mCommonTouchData.x0_.TrySetBitValue(mgr.TouchManager()->GetTag2(), true);
  properties.mCommonTouchData.x68_ = mgr.TouchManager()->GetDefaultFilters();
  return properties;
}

COMPONENT_CASTS_SOURCE(CActorCollisionGOC, 0xb4361e7b)

COMPONENT_TYPE_SOURCE(CActorCollisionGOC, 0xb4361e7b)

CActorCollisionGOC::CActorCollisionGOC(SGOComponentInfo& info)
: IPhysicsGOC(SetActive(info))
, mPrePhysicsUpdateSlot(*this, &CActorCollisionGOC::PrePhysicsUpdate)
, mPostPhysicsUpdateSlot(*this, &CActorCollisionGOC::PostPhysicsUpdate)
, mTransformChangedExternallySlot(*this, &CActorCollisionGOC::TransformChangedExternally)
, mPrimitive(
      IActorPhysicsPrimitive::BuildFromScriptData(InterfaceOf< SLdrIActorPhysicsPrimitive >(GetProperties().x8_)))
, mPhysicsObjectId(kInvalidPhysicsObjectId)
, mSurfaceMaterialUnion(CCollisionMaterial::EmptyCollisionMaterial())
, mSurfaceMaterialIntersection(CCollisionMaterial::EmptyCollisionMaterial())
, mJumpMomentumOverride(IPlatformRiderJumpMomentumOverride::BuildFromScriptData(
      InterfaceOf< SLdrIPlatformRiderJumpMomentumOverride >(GetProperties().mPlatformRiderPhysicsOptions.x0_)))
, mTransformChanged(false) {}

CActorCollisionGOC::~CActorCollisionGOC() {}

void CActorCollisionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mPrePhysicsUpdateSlot.Disconnect();
  mPostPhysicsUpdateSlot.Disconnect();
  mTransformChangedExternallySlot.Disconnect();
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(mPhysicsObjectId);
    mPhysicsObjectId = kInvalidPhysicsObjectId;
  }
}

void CActorCollisionGOC::OnAction_EnableRiders(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)) {
      object->State().SetCanBeRidden(true);
    }
  }
}

void CActorCollisionGOC::OnAction_DisableRiders(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)) {
      object->State().SetCanBeRidden(false);
    }
  }
}

// Whoever moved the object didn't tell the physics: it gets there within the update.
void CActorCollisionGOC::PrePhysicsUpdate(CStateManager& mgr, float dt) {
  if (!mTransformChanged || !(mPhysicsObjectId != kInvalidPhysicsObjectId)) {
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId);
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
  const CQuaternion rotation = CQuaternion::FromMatrix(xf);
  const CQuaternion oldRotation = state.GetRotation();
  if (!close_enough(rotation, oldRotation, 1.1920929e-07f)) {
    const CQuaternion turn = CQuaternion::Multiply(rotation, ConjugateOf(oldRotation));
    if (close_enough(turn, CQuaternion::sNoRotation, 0.001f)) {
      // So little that floats aren't enough.
      const CMatrix3d difference =
          AsMatrix3d(xf.BuildMatrix3f()) * AsMatrix3d(ConjugateOf(oldRotation).BuildTransform());
      state.AddMomentumlessAngularImpulse(
          CAxisAngle(perSecond * CAxisAngle::FromMatrix3d(difference.Orthonormalized())));
    } else {
      state.AddMomentumlessAngularImpulse(CAxisAngle(perSecond * CAxisAngle::FromQuaternion(turn)));
    }
  }
}

void CActorCollisionGOC::PostPhysicsUpdate(CStateManager& mgr, float dt) {
  mPreUpdateSignal.Send(mgr, *this);
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)) {
      EntityGOC()->SetTransform(object->GetTransform());
      mTransformChanged = false;
      const CPhysicsState& state = object->GetState();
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
  }
  mPostUpdateSignal.Send(mgr, *this);
}

void CActorCollisionGOC::TransformChangedExternally(const CEntityGOC& entity) {
  mTransformChanged = true;
}

void CActorCollisionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetupPhysicsObject(mgr);
}

void CActorCollisionGOC::SetupPhysicsObject(CStateManager& mgr) {
  if (mPrimitive.get() == nullptr) {
    return;
  }
  mPrimitive->Initialize(mgr, *this);
  const rstl::ncrc_ptr< CCollidableObject > collidable(mPrimitive->BuildCollidableObject(mgr, *this));
  if (collidable.get() == nullptr) {
    return;
  }
  const bool active = IsReallyActive();
  CPhysicsWorld& world = *mgr.PhysicsWorld();
  const bool isStatic = GetProperties().x61_;
  CCollisionMaterial material = NCollisionFilterUtils::build_collision_material(GetProperties().mCollisionMaterial);
  mSurfaceMaterialUnion = mPrimitive->GetSurfaceMaterialUnion(material);
  mSurfaceMaterialIntersection = mPrimitive->GetSurfaceMaterialIntersection(material);
  if (isStatic) {
    mSurfaceMaterialUnion.AddFilters(0x10);
    mSurfaceMaterialIntersection.AddFilters(0x10);
  }
  material.UnionWith(mSurfaceMaterialIntersection);
  mPhysicsObjectId = world.CreatePhysicsObject(
      collidable, material, 1.f, CVector3f::skZeroVector, CVector3f::skZeroVector, EntityGOC()->Placement().mTransform,
      GetUniqueId(), EntityGOC()->GetAreaId(), rstl::rc_ptr< ICollisionFilter >(NEW CPassAllCollisionFilter()),
      rstl::rc_ptr< IPhysicsCollisionResultFilter >(NEW CPhysicsPassAllFilter()),
      isStatic ? NPhysicsTypes::kOT_Static : NPhysicsTypes::kOT_Kinematic);
  if (!(mPhysicsObjectId != kInvalidPhysicsObjectId)) {
    return;
  }
  if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)) {
    object->State().SetActive(active);
    object->State().SetCanBeRidden(GetProperties().x63_);
    CreateToucherIfNecessary(mgr);
    const TUniqueId toucher = FindLinkedObject(mgr.ObjectManager(), skToucher);
    if (ITouchableGOC* const touchable = InterfaceCast< ITouchableGOC >(mgr.ObjectManager().ComponentById(toucher), 0x3f069be4)) {
      touchable->SetBoundingBox(object->GetState().GetCollisionObject()->GetAABox());
    }
  }
}

void CActorCollisionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  HookupCallbacks(mgr);
}

void CActorCollisionGOC::HookupCallbacks(CStateManager& mgr) {
  const bool moves = IsReallyActive() && !GetProperties().x61_;
  EntityGOC()->GetArea()->PrePhysicsUpdate().Connect(mPrePhysicsUpdateSlot);
  mPrePhysicsUpdateSlot.SetActive(moves);
  EntityGOC()->GetArea()->PostPhysicsUpdate().Connect(mPostPhysicsUpdateSlot);
  mPostPhysicsUpdateSlot.SetActive(moves);
  EntityGOC()->TransformSignal().Connect(mTransformChangedExternallySlot);
  mTransformChangedExternallySlot.SetActive(moves);
  if (moves) {
    mTransformChanged = true;
  }
}

void CActorCollisionGOC::CreateToucherIfNecessary(CStateManager& mgr) {
  if ((mSurfaceMaterialUnion.GetBehaviors() & 0x20) == 0) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  if (kInvalidUniqueId !=
      EntityGOC()->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x3f069be4))) {
    return;
  }
  CEntityGOC& entity = *EntityGOC();
  const TUniqueId id = objects.AllocateUniqueId();
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  static const SLdrTouch skProperties = MakeToucherProperties(mgr);
  // Not its own: the pointer doesn't delete it.
  SGOComponentInfo info(id, kInvalidEditorId, entity.GetAreaAssetId(), SGOComponentInfo::kAOC_Yes,
                        rstl::move(connections), rstl::move(links),
                        rstl::auto_ptr< const SGOComponentProperties >(&skProperties, false));
  CTouchGOC* const touch = NEW CTouchGOC(info);
  objects.RegisterComponent(*touch);
  entity.AddComponentRequest(mgr, *touch);
  const SConnectionTarget target(kInvalidEditorId, id);
  SScriptLinkList& own = LinkListOwnedCopy();
  for (SScriptLink& link : own) {
    if (link.mLink == skToucher) {
      link.mTarget = target;
      return;
    }
  }
  MakeRoomForOne(own);
  own.push_back(SScriptLink(skToucher, target, false, true));
}

void CActorCollisionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mPostPhysicsUpdateSlot.SetActive(active);
  HookupCallbacks(mgr);
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)) {
      object->State().SetActive(active);
    }
  }
  if (active) {
    TeleportTo(mgr, EntityGOC()->Placement().mTransform);
  }
}

CPhysicsObject* CActorCollisionGOC::PhysicsObject(CStateManager& mgr) {
  return mPhysicsObjectId != kInvalidPhysicsObjectId ? mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)
                                                     : nullptr;
}

const CPhysicsObject* CActorCollisionGOC::GetPhysicsObject(const CStateManager& mgr) const {
  return mPhysicsObjectId != kInvalidPhysicsObjectId ? mgr.PhysicsWorld()->GetPhysicsObjectById(mPhysicsObjectId)
                                                     : nullptr;
}

void CActorCollisionGOC::AreaMoved(CStateManager& mgr, const CVector3f& offset) {
  CGameObjectComponent::AreaMoved(mgr, offset);
  TeleportTo(mgr, EntityGOC()->Placement().mTransform);
}

void CActorCollisionGOC::SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) {
  mCollidedWithSignal.Send(mgr, *this, list);
}

const IPlatformRiderJumpMomentumOverride* CActorCollisionGOC::GetPlatformRiderJumpMomentumOverride() const {
  return mJumpMomentumOverride.get();
}

rstl::single_ptr< ISlot > CActorCollisionGOC::AddCollidedWithCallback(TCollidedWithCallback callback) {
  return mCollidedWithSignal.Connect(callback);
}

rstl::single_ptr< ISlot > CActorCollisionGOC::AddPreUpdateCallback(TUpdateCallback callback) {
  return mPreUpdateSignal.Connect(callback);
}

rstl::single_ptr< ISlot > CActorCollisionGOC::AddPostUpdateCallback(TUpdateCallback callback) {
  return mPostUpdateSignal.Connect(callback);
}

void CActorCollisionGOC::TeleportTo(CStateManager& mgr, const CTransform4f& xf) {
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)) {
      object->TeleportObject(xf, CPhysicsObject::kRP_No);
    }
  }
}

void CActorCollisionGOC::OnPlayerBounce(CStateManager& mgr, NPlayerShared::EBounceJumpType type) {
  const SConnectionRange connections = GetConnectionRange(skBounced, ETypedefInterfaceType(-0x1e24b8d1));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    const int wanted = static_cast< const SLdrBounceJumpEventCriteria& >(*connection->mCriteria).mBounceJumpType;
    if (wanted == 0 || wanted == type) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                       OriginatorOf(*this));
    }
  }
}

void CActorCollisionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xb4de48c0:
    OnAction_EnableRiders(mgr, msg);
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
  case 0x5265abe3:
    OnAction_DisableRiders(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

COMPONENT_CONSTRUCT(CActorCollisionGOC)
COMPONENT_SIZE(CActorCollisionGOC)
