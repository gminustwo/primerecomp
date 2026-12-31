#include "MetroidPrime/CPhysicsActorMP1.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CNUQuaternion.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsEulerIntegrator.hpp"
#include "Kyoto/Physics/CPhysicsGroundMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsPassAllFilter.hpp"
#include "Kyoto/Physics/CPhysicsSteppedMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsSweptMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CPhysicsGroundMoverColliderMP1.hpp"
#include "MetroidPrime/CPhysicsSteppedMoverColliderMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"

using NPhysicsTypes::kOT_Dynamic;
using NPhysicsTypes::kOT_Kinematic;
using NPhysicsTypes::kOT_Static;

const float CPhysicsActorMP1::kGravityAccel = 24.525002f;
static const float kInertiaScale = 1.f / 6.f; // a cube's with sides of length 1
static const float kMaxFallVelocity = 30000.f; // guess: the most a stepped mover goes up

// What it makes behind counted pointers. Named here for the checker, which reads no function bodies.
template < typename T >
using CBlock = rstl::rc_ptr_private::rc_ptr_emplace_control_block< T >;
CHECK_SIZEOF(CBlock< CCollidableAABox >, 0x50);
CHECK_SIZEOF(CBlock< CIncludeExcludeCollisionFilter >, 0x38);
CHECK_SIZEOF(CBlock< CIncludeExcludeCollisionFilterMP1 >, 0xa0);
CHECK_SIZEOF(CBlock< CPhysicsPassAllFilter >, 0x18);
CHECK_SIZEOF(CBlock< CPhysicsGroundMoverCollider >, 0x30);
CHECK_SIZEOF(CBlock< CPhysicsGroundMoverColliderMP1 >, 0x28);
CHECK_SIZEOF(CBlock< CPhysicsSteppedMoverCollider >, 0x68);
CHECK_SIZEOF(CBlock< CPhysicsSteppedMoverColliderMP1 >, 0x68);
CHECK_SIZEOF(CBlock< CPhysicsSweptMoverCollider >, 0x18);

// The bits of the new materials it uses. The names are guesses.
enum { kCB_Unknown4 = 0x10, kCB_Unknown8 = 0x100 };
enum { kCF_Movable = 0x10, kCF_CollisionActor = 0x40 };

static inline CVector3f DefaultInertia(float mass) {
  return CVector3f::skOneVector * kInertiaScale * mass;
}

namespace {

// Applies the inverse of an object's moment of inertia, which is along its own axes.
class CInverseInertia {
public:
  inline CInverseInertia(const CQuaternion& rotation, const CVector3f& inertia)
  : mRotation(rotation.BuildTransform())
  , mScaled(mRotation * CMatrix3f(1.f / inertia.GetX(), 0.f, 0.f, 0.f, 1.f / inertia.GetY(), 0.f,
                                  0.f, 0.f, 1.f / inertia.GetZ())) {}
  inline CAxisAngle operator*(const CVector3f& v) const {
    return CAxisAngle(mRotation.TransposeMultiply(mScaled * v));
  }

private:
  CMatrix3f mRotation;
  CMatrix3f mScaled;
};

inline bool IsZero(const CAxisAngle& v) {
  return close_enough(v, CAxisAngle::ZeroRotation(), CAxisAngle::skEpsilon);
}
inline bool IsZero(const CVector3f& v) {
  return close_enough(v, CVector3f::skZeroVector, 0.0001f);
}

// Impulses before the move, forces after it, as in the GameCube game.
class CPhysicsActorIntegrator : public CPhysicsEulerIntegrator {
public:
  void PreApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const override {
    state.SetVelocity(state.GetImpulse() * (1.f / state.GetMass()) + state.GetVelocity());
    const CAxisAngle impulse = state.GetAngularImpulse();
    if (!IsZero(impulse)) {
      const CInverseInertia inertia(state.GetRotation(), state.GetMomentOfInertia());
      state.SetAngularVelocity(CAxisAngle(inertia * impulse + state.GetAngularVelocity()));
    }
  }
  void PostApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const override {
    state.SetVelocity((state.GetConstantForce() + state.GetForce()) * (1.f / state.GetMass()) * dt +
                      state.GetVelocity());
    const CAxisAngle torque(state.GetConstantTorque() + state.GetTorque());
    if (!IsZero(torque)) {
      const CInverseInertia inertia(state.GetRotation(), state.GetMomentOfInertia());
      state.SetAngularVelocity(CAxisAngle(state.GetAngularVelocity() + inertia * torque * dt));
    }
  }
};

} // namespace

CPhysicsActorMP1::CPhysicsActorMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                   const CModelDataMP1& model, const CMaterialListMP1& material,
                                   const CAABox& box, const SMoverData& moverData,
                                   const CActorParametersMP1& params, float stepUp, float stepDown)
: CActorMP1(info, xf, model, material, params, kInvalidUniqueId)
, mPrePhysicsUpdate(info.GetOwner(), &IMP1EntityBaseGOC::PrePhysicsUpdate)
, mPostPhysicsUpdate(info.GetOwner(), &IMP1EntityBaseGOC::PostPhysicsUpdate)
, mPhysicsObjectId(kInvalidPhysicsObjectId)
, mTransformChanged(false)
, mMovementType(kMT_OffGround)
, mMoverData(moverData)
, mPhysicsActive(true)
, mAngularDisabled(false)
, mHasMass(moverData.mMass > 0.f)
, mStatic(false)
, mActiveChanged(false)
, x31d_(false)
, mInhibitPhysicsObject(false)
, x31f_(false)
, mBaseBoundingBox(box)
, mCollisionPrimitive(rstl::make_ncrc_ptr< CCollidableAABox >(
      info.GetOwner()->GetUniqueId(), TranslateMaterialList(material), box))
, mPrimitiveOffset(CVector3f::skZeroVector)
, mLastNonCollidingState(xf.GetColumn(3), CNUQuaternion::BuildFromMatrix3f(xf.BuildMatrix3f()),
                         CVector3f::skZeroVector, CAxisAngle::ZeroRotation())
, mMaxVelocityAfterCollision(1000000.f)
, mStepUpHeight(stepUp)
, mStepDownHeight(stepDown)
, mRestitutionModifier(0.f)
, mCollisionAccuracyModifier(1.f)
, mNumTicksStuck(0)
, mNumTicksPartialUpdate(0) {}

CPhysicsActorMP1::~CPhysicsActorMP1() {}

void* CPhysicsActorMP1::TypesMatch(int type) const {
  if (type == kTI_CPhysicsActorMP1) {
    return const_cast< CPhysicsActorMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CCollisionMaterial CPhysicsActorMP1::TranslateMaterialList(const CMaterialListMP1& list) const {
  CCollisionMaterial result = NGamePhysicsUtilsMP1::TranslateMP1Material(list);
  if (list.HasMaterial(kMT_Character) && !list.HasMaterial(kMT_SolidCharacter)) {
    result.AddBehaviors(kCB_Unknown4 | kCB_Unknown8);
  }
  return result;
}

bool CPhysicsActorMP1::IsPhysicsObjectActive(const CStateManager& mgr) const {
  return (mStatic || mHasMass) && GetActive() && mPhysicsActive;
}

void CPhysicsActorMP1::SetPhysicsActive(CStateManager& mgr, bool active) {
  if (mPhysicsActive != active) {
    mPhysicsActive = active;
    SetPhysicsObjectActive(mgr, IsPhysicsObjectActive(mgr));
  }
}

void CPhysicsActorMP1::SetPhysicsObjectActive(CStateManager& mgr, bool active) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetActive(active);
    if (mPostPhysicsUpdate.GetSignal() != nullptr) {
      mPostPhysicsUpdate.GetSignal()->SetSlotActive(&mPostPhysicsUpdate, active);
    }
    if (mPrePhysicsUpdate.GetSignal() != nullptr) {
      mPrePhysicsUpdate.GetSignal()->SetSlotActive(&mPrePhysicsUpdate, active);
    }
  }
}

void CPhysicsActorMP1::InhibitPhysicsObjectCreation(bool inhibit) {
  mInhibitPhysicsObject = inhibit;
}

void CPhysicsActorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                       CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Activate:
  case kSM_Deactivate:
  case kSM_ToggleActive:
    SetPhysicsObjectActive(mgr, IsPhysicsObjectActive(mgr));
    break;
  case kSM_Registered:
    SetupPhysicsObject(mgr);
    break;
  case kSM_Deleted:
    mgr.PhysicsWorld()->DeletePhysicsObject(mPhysicsObjectId);
    mPhysicsObjectId = kInvalidPhysicsObjectId;
    mPostPhysicsUpdate.Clear();
    mPrePhysicsUpdate.Clear();
    break;
  default:
    break;
  }
}

void CPhysicsActorMP1::SetupPhysicsObject(CStateManager& mgr) {
  if (mInhibitPhysicsObject) {
    return;
  }

  const bool active = IsPhysicsObjectActive(mgr);
  mOwner->EntityGOC()->GetArea()->PostPhysicsUpdate().Connect(mPostPhysicsUpdate);
  mPostPhysicsUpdate.SetActive(active);
  mOwner->EntityGOC()->GetArea()->PrePhysicsUpdate().Connect(mPrePhysicsUpdate);
  mPrePhysicsUpdate.SetActive(active);

  CPhysicsWorld* world = mgr.PhysicsWorld();
  const float mass = mMoverData.mMass;
  const CVector3f inertia = DefaultInertia(mass);
  bool canBeRidden = false;
  NPhysicsTypes::EObjectType type;
  if (CScriptPlatformMP1* platform = TCastToPtr< CScriptPlatformMP1 >(this)) {
    canBeRidden = platform->GetCanBeRidden();
    type = kOT_Kinematic;
  } else if (TCastToPtr< CScriptActorMP1 >(this) != nullptr) {
    type = x31d_ ? kOT_Dynamic : kOT_Kinematic;
  } else if (TCastToPtr< CScriptDoorMP1 >(this) != nullptr ||
             TCastToPtr< CScriptDockMP1 >(this) != nullptr ||
             TCastToPtr< CBloodFlowerMP1 >(this) != nullptr) {
    type = kOT_Static;
  } else if (TCastToPtr< CCollisionActorMP1 >(this) != nullptr ||
             TCastToPtr< CScriptGunTurretMP1 >(this) != nullptr ||
             TCastToPtr< CElitePirateGrenadeLauncherMP1 >(this) != nullptr ||
             TCastToPtr< CMetroidPrimeMP1 >(this) != nullptr) {
    type = kOT_Kinematic;
  } else {
    type = kOT_Dynamic;
  }
  mStatic = type == kOT_Static;
  mPhysicsObjectId = world->CreatePhysicsObject(
      GetCollisionPrimitive(), GetCollisionPrimitive()->GetMaterial(), mass,
      CVector3f::skZeroVector, inertia, GetTransform(), GetUniqueId(), GetAreaId(),
      rstl::make_ncrc_ptr< CIncludeExcludeCollisionFilterMP1 >(GetMaterialFilter()),
      rstl::make_ncrc_ptr< CPhysicsPassAllFilter >(), type);

  const bool moves = type != kOT_Kinematic && type != kOT_Static;
  if (moves) {
    mMoverColliders.resize(kMT_Max, rstl::rc_ptr< IPhysicsMoverCollider >());
    if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(this)) {
      rstl::ncrc_ptr< CPhysicsSteppedMoverColliderMP1 > offGround =
          rstl::make_ncrc_ptr< CPhysicsSteppedMoverColliderMP1 >(
              CPhysicsSteppedMoverColliderMP1::kGR_Unknown0,
              player->GetMaximumPlayerPositiveVerticalVelocity(mgr));
      offGround->SetGroundCheckCallback(CPhysicsSteppedMoverColliderMP1::ground_check(
          player, &CPlayerMP1::GroundCheckForOffGroundMoverCollider));
      offGround->SetImpactResponseCallback(CPhysicsSteppedMoverColliderMP1::impact_response(
          player, &CPlayerMP1::ImpactResponseForOffGroundMoverCollider));
      mMoverColliders[kMT_OnGround] = rstl::make_ncrc_ptr< CPhysicsGroundMoverColliderMP1 >(
          mStepUpHeight, mStepDownHeight, 0.f, 0.f);
      mMoverColliders[kMT_Stepped] = rstl::make_ncrc_ptr< CPhysicsSteppedMoverColliderMP1 >(
          CPhysicsSteppedMoverColliderMP1::kGR_Unknown1, kMaxFallVelocity);
      mMoverColliders[kMT_Swept] = rstl::make_ncrc_ptr< CPhysicsSweptMoverCollider >();
      mMoverColliders[kMT_OffGround] = offGround;
      if (CPhysicsObject* object = PhysicsObject(mgr)) {
        object->State().SetCollisionFailsafeFilter(
            rstl::make_ncrc_ptr< CIncludeExcludeCollisionFilter >(
                CIncludeCollisionFilter(CCollisionFilterList(0x8000)),
                CExcludeCollisionFilter(CCollisionFilterList(0x41))));
      }
    } else {
      mMoverColliders[kMT_OnGround] = rstl::make_ncrc_ptr< CPhysicsGroundMoverCollider >(
          mStepUpHeight, mStepDownHeight, 0.f, 0.f, x31f_);
      mMoverColliders[kMT_Stepped] = rstl::make_ncrc_ptr< CPhysicsSteppedMoverCollider >(
          CPhysicsSteppedMoverCollider::kGR_Unknown1, kMaxFallVelocity);
      mMoverColliders[kMT_Swept] = rstl::make_ncrc_ptr< CPhysicsSweptMoverCollider >();
      mMoverColliders[kMT_OffGround] = rstl::make_ncrc_ptr< CPhysicsSteppedMoverCollider >(
          CPhysicsSteppedMoverCollider::kGR_Unknown0, kMaxFallVelocity);
    }
  }

  if (GetMaterialList().HasMaterial(kMT_GroundCollider)) {
    SetMovementType(mgr, kMT_OnGround);
  }
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    if (moves) {
      object->State().SetMoverCollider(mMoverColliders[mMovementType]);
    }
    SetPhysicsObjectActive(mgr, active);
    object->State().SetCanBeRidden(canBeRidden);
    object->State().SetBaseGroundVelocityDampFactor(1.f);
    object->State().SetMovementIntegrator(rstl::make_ncrc_ptr< CPhysicsActorIntegrator >());
  }
}

void CPhysicsActorMP1::MaterialListChanged(CStateManager& mgr) {
  CActorMP1::MaterialListChanged(mgr);
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetCollisionMaterial(TranslateMaterialList(GetMaterialList()));
    SetPhysicsObjectActive(mgr, IsPhysicsObjectActive(mgr));
  }
}

CPhysicsObject* CPhysicsActorMP1::PhysicsObject(CStateManager& mgr) {
  return mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId);
}

void CPhysicsActorMP1::MaterialFilterChanged(CStateManager& mgr) {
  CActorMP1::MaterialFilterChanged(mgr);
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetCollisionFilter(
        rstl::make_ncrc_ptr< CIncludeExcludeCollisionFilterMP1 >(GetMaterialFilter()));
  }
}

void CPhysicsActorMP1::PreThink(float dt, CStateManager& mgr) {
  CActorMP1::PreThink(dt, mgr);
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    const bool active = IsPhysicsObjectActive(mgr);
    if (mActiveChanged ||
        active != (object->GetState().GetActivationState() == CPhysicsState::kOAS_Active)) {
      mActiveChanged = false;
      SetPhysicsObjectActive(mgr, active);
    }
  }
}

void CPhysicsActorMP1::SetActive(bool active) {
  if (GetActive() != active) {
    CActorMP1::SetActive(active);
    mActiveChanged = true;
  }
}

void CPhysicsActorMP1::SetMovementType(CStateManager& mgr, EMovementType type) {
  if (!mMoverColliders.empty()) {
    CPhysicsObject* object = PhysicsObject(mgr);
    if (object != nullptr && object->GetType() != kOT_Kinematic &&
        object->GetType() != kOT_Static) {
      object->State().SetMoverCollider(mMoverColliders[type]);
    }
  }
  if (mMovementType != type) {
    mMovementType = type;
    switch (type) {
    case kMT_OnGround:
      AcceptScriptMsg(kSM_OnFloor, GetUniqueId(), mgr);
      AddMaterial(kMT_GroundCollider, mgr);
      break;
    case kMT_OffGround:
      AcceptScriptMsg(kSM_Falling, GetUniqueId(), mgr);
      RemoveMaterial(kMT_GroundCollider, mgr);
      break;
    default:
      break;
    }
  }
}

void CPhysicsActorMP1::EntityGOCTransformChangedCallback(const CEntityGOC& entity) {
  CActorMP1::EntityGOCTransformChangedCallback(entity);
  mTransformChanged = true;
}

CTransform4f CPhysicsActorMP1::GetAudioEmitterTransform() const {
  return mOwner->EntityGOC()->Placement().mTransform.WithTranslation(
      GetBoundingBox().GetCenterPoint());
}

CAABox CPhysicsActorMP1::GetBoundingBox() const {
  const CVector3f position = GetTransform().GetColumn(3) + mPrimitiveOffset;
  return CAABox(position + mBaseBoundingBox.GetMinPoint(),
                position + mBaseBoundingBox.GetMaxPoint());
}

void CPhysicsActorMP1::PrePhysicsUpdate(CStateManager& mgr, float dt) {
  if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(this)) {
    if (!mMoverColliders.empty()) {
      // Not the player's class, but its method does the same.
      CPhysicsSteppedMoverCollider* collider =
          static_cast< CPhysicsSteppedMoverCollider* >(mMoverColliders[kMT_OffGround].get());
      if (collider != nullptr) {
        collider->SetMaximumPositiveVerticalVelocity(
            player->GetMaximumPlayerPositiveVerticalVelocity(mgr));
      }
    }
  }
  if (mTransformChanged) {
    if (CPhysicsObject* object = PhysicsObject(mgr)) {
      const CEntityGOC* entity = mOwner->EntityGOC();
      object->TeleportObject((CTransform4f::Translate(mPrimitiveOffset) *
                              entity->Placement().mTransform)
                                 .AsOrthonormalized(),
                             CPhysicsObject::kRP_No);
    }
  }
  // Someone may have changed the material behind the movement type's back.
  if (GetMaterialList().HasMaterial(kMT_GroundCollider)) {
    if (mMovementType == kMT_OffGround) {
      SetMovementType(mgr, kMT_OnGround);
    }
  } else if (mMovementType == kMT_OnGround) {
    SetMovementType(mgr, kMT_OffGround);
  }
}

void CPhysicsActorMP1::PostPhysicsUpdate(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& gameLogic = static_cast< CStateManagerGameLogicMP1& >(*mgr.GameLogic());
  CPhysicsObject* object = PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }

  CEntityGOC* entity = mOwner->EntityGOC();
  const CCollisionInfoList& collisions = object->GetState().GetLastCollisionInfo();
  if (!collisions.GetInfos().empty()) {
    for (CCollisionInfoList::infos::const_iterator it = collisions.GetInfos().begin(),
                                                   end = collisions.GetInfos().end();
         it != end; ++it) {
      const CCollisionContact& contact =
          it->GetImpact(collisions, 0).GetOtherContact(GetUniqueId());
      CPhysicsActorMP1* other =
          TCastToPtr< CPhysicsActorMP1 >(gameLogic.ObjectById(contact.GetScriptObjectId()));
      if (other == nullptr || !Ship1_ShouldResolveCollisionForObject(*other)) {
        continue;
      }

      CVector3f normal = contact.GetNormal();
      float depth = contact.GetDepth();
      for (int i = 1; i < it->GetImpactCount(); ++i) {
        const CCollisionContact& next =
            it->GetImpact(collisions, i).GetOtherContact(GetUniqueId());
        if (next.GetDepth() < depth) {
          depth = next.GetDepth();
          normal = next.GetNormal();
        }
      }

      const CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(this);
      if (player != nullptr && player->GetPlayerMovementState() == NPlayer::kMS_ApplyJump &&
          (contact.GetMaterial().GetFilters() & kCF_CollisionActor) != 0 &&
          (contact.GetMaterial().GetBehaviors() & kCB_Unknown8) != 0) {
        CCollisionActorMP1* part =
            TCastToPtr< CCollisionActorMP1 >(gameLogic.ObjectById(contact.GetScriptObjectId()));
        if (part != nullptr) {
          part->Touch(*this, mgr);
          const CActorMP1* owner = TCastToConstPtr< CActorMP1 >(
              gameLogic.GetObjectById(part->GetOwnerId()));
          if (owner != nullptr) {
            const CTransform4f& xf = GetTransform();
            const float x = xf.Get(0, 3);
            const float z = xf.Get(2, 3);
            const CTransform4f& ownerXf = owner->GetTransform();
            CVector3f away(x - ownerXf.Get(0, 3), 0.f, z - ownerXf.Get(2, 3));
            if (IsZero(away)) {
              away = GetTransform().GetColumn(2);
            }
            normal = CUnitVector3f(away);
          }
        }
      }

      float limit = 0.f;
      if (!other->GetMaterialList().HasMaterial(kMT_CollisionActor)) {
        const CPhysicsState& state = object->GetState();
        limit = state.GetMass() *
                __builtin_fabsf(
                    CVector3f::Dot(state.GetVelocity() - state.GetPreviousVelocity(), normal));
      }
      Ship1_ResolveCollisionVsObject(object->GetState().GetPreviousVelocity(), *other, normal, mgr,
                                     limit);
    }
    CollidedWithNew(mgr, collisions);
    TranslateToOldCollidedWith(mgr, collisions);
  }

  if (__builtin_fabsf(object->GetState().GetMass()) < 0.00001f) {
    return;
  }
  entity->SetTransform(CTransform4f::Translate(-mPrimitiveOffset) * object->GetTransform());
  mTransformChanged = false;
  switch (object->GetState().GetObjectState()) {
  case CPhysicsState::kOS_OnGround:
    if (mMovementType == kMT_OffGround) {
      SetMovementType(mgr, kMT_OnGround);
    } else {
      AcceptScriptMsg(kSM_OnFloor, GetUniqueId(), mgr);
    }
    break;
  case CPhysicsState::kOS_OffGround:
    if (mMovementType == kMT_OnGround) {
      SetMovementType(mgr, kMT_OffGround);
    } else {
      AcceptScriptMsg(kSM_Falling, GetUniqueId(), mgr);
    }
    break;
  default:
    break;
  }
}

bool CPhysicsActorMP1::Ship1_ShouldResolveCollisionForObject(const CPhysicsActorMP1& other) const {
  if (const CPlayerMP1* player = TCastToConstPtr< CPlayerMP1 >(this)) {
    if (TCastToConstPtr< CScriptPlatformMP1 >(&other) != nullptr) {
      return false;
    }
    if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
      return true;
    }
  } else if (TCastToConstPtr< CPlayerMP1 >(other) == nullptr) {
    return false;
  }
  return !GetMaterialList().HasMaterial(kMT_GroundCollider);
}

void CPhysicsActorMP1::Ship1_ResolveCollisionVsObject(const CVector3f& previousVelocity,
                                                      CPhysicsActorMP1& other,
                                                      const CVector3f& normal, CStateManager& mgr,
                                                      float limit) {
  const float restitution = mRestitutionModifier;
  const CVector3f otherVelocity = other.GetVelocityWR(mgr);
  const float velNormDot = CVector3f::Dot(previousVelocity - otherVelocity, normal);
  const float mass0 = GetMass(mgr);
  const float mass1 = other.GetMass(mgr);

  const float speed0 = previousVelocity.Magnitude();
  const float maxVel0 =
      mMaxVelocityAfterCollision < speed0 ? speed0 : mMaxVelocityAfterCollision;
  const float speed1 = otherVelocity.Magnitude();
  const float maxVel1 =
      other.mMaxVelocityAfterCollision < speed1 ? speed1 : other.mMaxVelocityAfterCollision;

  const bool immovable0 = GetMaterialList().HasMaterial(kMT_Immovable) || mass0 == 0.f;
  const bool immovable1 = other.GetMaterialList().HasMaterial(kMT_Immovable) || mass1 == 0.f;

  if (velNormDot < -0.0001f) {
    if (!immovable0) {
      if (!immovable1) {
        ApplyImpulseWR(mgr,
                       normal * Ship1_CollisionImpulseFiniteVsFinite(mass0, mass1, velNormDot,
                                                                     restitution, limit),
                       CAxisAngle::ZeroRotation());
        other.ApplyImpulseWR(mgr,
                             -normal * Ship1_CollisionImpulseFiniteVsFinite(
                                           mass0, mass1, velNormDot, restitution, 0.f),
                             CAxisAngle::ZeroRotation());
      } else {
        ApplyImpulseWR(mgr,
                       normal * Ship1_CollisionImpulseFiniteVsInfinite(mass0, velNormDot,
                                                                       restitution, limit),
                       CAxisAngle::ZeroRotation());
      }
    } else if (!immovable1) {
      other.ApplyImpulseWR(mgr,
                           -normal * Ship1_CollisionImpulseFiniteVsInfinite(mass1, velNormDot,
                                                                            restitution, 0.f),
                           CAxisAngle::ZeroRotation());
    } else {
      SetVelocityWR(mgr, CVector3f::skZeroVector);
      other.SetVelocityWR(mgr, CVector3f::skZeroVector);
    }
    UseCollisionImpulses(mgr);
    other.UseCollisionImpulses(mgr);
  } else if (velNormDot < 0.1f) {
    if (!immovable0) {
      ApplyImpulseWR(mgr, normal * (mass0 * 0.05f), CAxisAngle::ZeroRotation());
      UseCollisionImpulses(mgr);
    }
    if (!immovable1) {
      other.ApplyImpulseWR(mgr, normal * (mass1 * -0.05f), CAxisAngle::ZeroRotation());
      other.UseCollisionImpulses(mgr);
    }
  }

  const float newSpeed0 = GetVelocityWR(mgr).Magnitude();
  if (newSpeed0 > maxVel0) {
    SetVelocityWR(mgr, GetVelocityWR(mgr) / newSpeed0 * maxVel0);
  }
  const float newSpeed1 = other.GetVelocityWR(mgr).Magnitude();
  if (newSpeed1 > maxVel1) {
    other.SetVelocityWR(mgr, other.GetVelocityWR(mgr) / newSpeed1 * maxVel1);
  }
}

void CPhysicsActorMP1::TranslateToOldCollidedWith(CStateManager& mgr,
                                                  const CCollisionInfoList& list) {
  CCollisionInfoListMP1 fixed; // what can't move, in one call or with each of the others
  bool anyMovable = false;
  for (CCollisionInfoList::impacts::const_iterator it = list.GetImpacts().begin();
       it != list.GetImpacts().end(); ++it) {
    const CCollisionContact& other = it->GetOtherContact(mOwner->GetUniqueId());
    if ((other.GetMaterial().GetFilters() & kCF_Movable) == 0) {
      anyMovable = true;
    } else {
      fixed.Add(NGamePhysicsUtilsMP1::TranslateCollisionContacts(
          it->GetContact(mOwner->GetUniqueId()), other, list));
    }
  }

  if (!anyMovable) {
    CollidedWith(kInvalidUniqueId, fixed, mgr);
    return;
  }
  for (CCollisionInfoList::infos::const_iterator it = list.GetInfos().begin();
       it != list.GetInfos().end(); ++it) {
    TUniqueId id = kInvalidUniqueId;
    CCollisionInfoListMP1 all = fixed;
    for (int i = 0; i < it->GetImpactCount(); ++i) {
      const CCollisionImpact& impact = it->GetImpact(list, i);
      const CCollisionContact& other = impact.GetOtherContact(mOwner->GetUniqueId());
      if ((other.GetMaterial().GetFilters() & kCF_Movable) == 0) {
        all.Add(NGamePhysicsUtilsMP1::TranslateCollisionContacts(
            impact.GetContact(mOwner->GetUniqueId()), other, list));
        id = other.GetScriptObjectId();
      }
    }
    if (id != kInvalidUniqueId) {
      CollidedWith(id, all, mgr);
      CStateManagerGameLogicMP1& gameLogic =
          static_cast< CStateManagerGameLogicMP1& >(*mgr.GameLogic());
      if (CPhysicsActorMP1* other = TCastToPtr< CPhysicsActorMP1 >(gameLogic.ObjectById(id))) {
        other->CollidedWith(GetUniqueId(), all, mgr);
      }
    }
  }
}

const CPhysicsObject* CPhysicsActorMP1::GetPhysicsObject(const CStateManager& mgr) const {
  const CPhysicsWorld* world = mgr.PhysicsWorld();
  return world->GetPhysicsObjectById(mPhysicsObjectId);
}

CCollisionMaterial CPhysicsActorMP1::GetCollisionMaterial(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    return object->GetState().GetCollisionMaterial();
  }
  return CCollisionMaterial::EmptyCollisionMaterial();
}

void CPhysicsActorMP1::SetCollisionMaterial(CStateManager& mgr,
                                            const CCollisionMaterial& material) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetCollisionMaterial(material);
  }
}

rstl::ncrc_ptr< CCollidableObject >
CPhysicsActorMP1::GetCollisionObject(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    return object->GetState().GetCollisionObject();
  }
  return rstl::ncrc_ptr< CCollidableObject >();
}

void CPhysicsActorMP1::SetCollisionObject(CStateManager& mgr,
                                          const rstl::ncrc_ptr< CCollidableObject >& object) {
  if (CPhysicsObject* physicsObject = PhysicsObject(mgr)) {
    physicsObject->SetCollisionObject(object);
  }
  mCollisionPrimitive = object;
}

void CPhysicsActorMP1::ApplyImpulseWR(CStateManager& mgr, const CVector3f& impulse,
                                      const CAxisAngle& angularImpulse) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddImpulse(impulse);
    object->State().AddAngularImpulse(angularImpulse);
  }
}

void CPhysicsActorMP1::ApplyAngularImpulseWR(CStateManager& mgr,
                                             const CAxisAngle& angularImpulse) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddAngularImpulse(angularImpulse);
  }
}

void CPhysicsActorMP1::ApplyTorqueWR(CStateManager& mgr, const CVector3f& torque) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddTorque(CAxisAngle(torque));
  }
}

void CPhysicsActorMP1::ApplyTorqueOR(CStateManager& mgr, const CVector3f& torque) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddTorque(CAxisAngle(GetTransform().Rotate(torque)));
  }
}

void CPhysicsActorMP1::ApplyForceWR(CStateManager& mgr, const CVector3f& force,
                                    const CAxisAngle& torque) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddForce(force);
    object->State().AddTorque(CAxisAngle(torque));
  }
}

void CPhysicsActorMP1::ApplyImpulseOR(CStateManager& mgr, const CVector3f& impulse,
                                      const CAxisAngle& angularImpulse) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddImpulse(GetTransform().Rotate(impulse));
    object->State().AddAngularImpulse(CAxisAngle(GetTransform().Rotate(angularImpulse)));
  }
}

void CPhysicsActorMP1::ApplyForceOR(CStateManager& mgr, const CVector3f& force,
                                    const CAxisAngle& torque) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddForce(GetTransform().Rotate(force));
    object->State().AddTorque(CAxisAngle(GetTransform().Rotate(torque)));
  }
}

CPhysicsStateMP1 CPhysicsActorMP1::GetPhysicsState(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    const CPhysicsState& state = object->GetState();
    return CPhysicsStateMP1(state.GetTranslation(), state.GetRotation(),
                            state.GetVelocity() * state.GetMass(), state.GetAngularVelocity(),
                            state.GetConstantForce(), state.GetForce(), state.GetImpulse(),
                            state.GetTorque(), state.GetAngularImpulse());
  }
  return CPhysicsStateMP1(CVector3f::skZeroVector, CQuaternion::sNoRotation,
                          CVector3f::skZeroVector, CAxisAngle::ZeroRotation(),
                          CVector3f::skZeroVector, CVector3f::skZeroVector,
                          CVector3f::skZeroVector, CAxisAngle::ZeroRotation(),
                          CAxisAngle::ZeroRotation());
}

void CPhysicsActorMP1::SetPhysicsState(CStateManager& mgr, const CPhysicsStateMP1& state) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->TeleportObject(state.GetTranslation(), state.GetOrientation(), CPhysicsObject::kRP_No);
    object->State().SetVelocity(state.GetMomentumWR() / object->GetState().GetMass());
    object->State().SetAngularVelocity(state.GetAngularVelocityWR());
    object->State().SetConstantForce(state.GetConstantForceWR());
    object->State().SetForce(state.GetForceWR());
    object->State().SetImpulse(state.GetImpulseWR());
    object->State().SetTorque(state.GetTorqueWR());
    object->State().SetAngularImpulse(object->GetState().GetAngularImpulse()); // not state's
  }
}

CVector3f
CPhysicsActorMP1::CalculateNewVelocityWR_UsingImpulses(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    const CPhysicsState& state = object->GetState();
    return state.GetVelocity() +
           (state.GetImpulse() + state.GetMomentumlessImpulse()) / state.GetMass();
  }
  return CVector3f::skZeroVector;
}

CMotionStateMP1 CPhysicsActorMP1::PredictMotion(const CStateManager& mgr, float dt) const {
  const CMotionStateMP1 linear = PredictLinearMotion(mgr, dt);
  const CMotionStateMP1 angular = PredictAngularMotion(mgr, dt);
  return CMotionStateMP1(linear.GetTranslation(), angular.GetOrientation(), linear.GetVelocity(),
                         angular.GetAngularMomentum());
}

CMotionStateMP1 CPhysicsActorMP1::PredictLinearMotion(const CStateManager& mgr, float dt) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    const CVector3f velocity = CalculateNewVelocityWR_UsingImpulses(mgr);
    const CVector3f force = object->GetState().GetForce() + GetConstantForceWR(mgr);
    return CMotionStateMP1(velocity * dt, CNUQuaternion(0.f, CVector3f::skZeroVector),
                           force * dt + object->GetState().GetImpulse(),
                           CAxisAngle::ZeroRotation());
  }
  return CMotionStateMP1(CVector3f::skZeroVector, CNUQuaternion(0.f, CVector3f::skZeroVector),
                         CVector3f::skZeroVector, CAxisAngle::ZeroRotation());
}

CMotionStateMP1 CPhysicsActorMP1::PredictAngularMotion(const CStateManager& mgr, float dt) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    const CPhysicsState& state = object->GetState();
    const CAxisAngle torque(state.GetConstantTorque() + state.GetTorque());
    const CAxisAngle momentumlessImpulse = state.GetMomentumlessAngularImpulse();
    const CAxisAngle impulse = state.GetAngularImpulse();
    CAxisAngle fromTorque = CAxisAngle::ZeroRotation();
    CAxisAngle fromMomentumless = CAxisAngle::ZeroRotation();
    CAxisAngle fromImpulse = CAxisAngle::ZeroRotation();
    if (!IsZero(torque) || !IsZero(momentumlessImpulse) || !IsZero(impulse)) {
      const CInverseInertia inertia(state.GetRotation(), state.GetMomentOfInertia());
      fromTorque = inertia * torque;
      fromMomentumless = inertia * momentumlessImpulse;
      fromImpulse = inertia * impulse;
    }
    const CAxisAngle velocity(fromImpulse + (fromTorque * dt + state.GetAngularVelocity()));
    const CNUQuaternion extra = CNUQuaternion::BuildFromAxisAngle(CAxisAngle(fromMomentumless * dt));
    return CMotionStateMP1(CVector3f::skZeroVector,
                           extra * CNUQuaternion::BuildFromAxisAngle(CAxisAngle(velocity * dt)),
                           CVector3f::skZeroVector, velocity);
  }
  return CMotionStateMP1(CVector3f::skZeroVector, CNUQuaternion(0.f, CVector3f::skZeroVector),
                         CVector3f::skZeroVector, CAxisAngle::ZeroRotation());
}

CMotionStateMP1 CPhysicsActorMP1::PredictMotion_Internal(const CStateManager& mgr,
                                                         float dt) const {
  return mAngularDisabled ? PredictLinearMotion(mgr, dt) : PredictMotion(mgr, dt);
}

CMotionStateMP1 CPhysicsActorMP1::GetMotionState(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  if (object == nullptr) {
    return CMotionStateMP1(CVector3f::skZeroVector, CNUQuaternion(0.f, CVector3f::skZeroVector),
                           CVector3f::skZeroVector, CAxisAngle::ZeroRotation());
  }
  const CVector3f translation = GetTransform().GetColumn(3);
  const CNUQuaternion orientation =
      CNUQuaternion::BuildFromQuaternion(CQuaternion::FromMatrix(GetTransform()));
  const CPhysicsState& state = object->GetState();
  return CMotionStateMP1(translation, orientation, state.GetVelocity() * state.GetMass(),
                         state.GetAngularVelocity());
}

void CPhysicsActorMP1::SetMotionState(CStateManager& mgr, const CMotionStateMP1& state) {
  const CQuaternion orientation = CQuaternion::FromNUQuaternion(state.GetOrientation());
  SetTransform(orientation.BuildTransform4f(GetTransform().GetColumn(3)));
  SetTranslation(state.GetTranslation());
  SetMomentumWR(mgr, state.GetVelocity());
  SetAngularMomentumWR(mgr, state.GetAngularMomentum());
}

void CPhysicsActorMP1::SetMomentumWR(CStateManager& mgr, const CVector3f& momentum) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetVelocity(momentum / object->GetState().GetMass());
  }
}

void CPhysicsActorMP1::SetAngularMomentumWR(CStateManager& mgr, const CAxisAngle& momentum) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    const CVector3f inertia = GetMomentOfInertiaWR(mgr);
    object->State().SetAngularVelocity(CAxisAngle(CVector3f(momentum.GetX() / inertia.GetX(),
                                                            momentum.GetY() / inertia.GetY(),
                                                            momentum.GetZ() / inertia.GetZ())));
  }
}

void CPhysicsActorMP1::AddMotionState(CStateManager& mgr, const CMotionStateMP1& state) {
  const CQuaternion change = CQuaternion::FromNUQuaternion(state.GetOrientation());
  const CQuaternion orientation =
      CQuaternion::Multiply(change, CQuaternion::FromMatrix(GetTransform())).BuildNormalized();
  SetTransform(orientation.BuildTransform4f(GetTransform().GetColumn(3)));
  SetTranslation(GetTransform().GetColumn(3) + state.GetTranslation());
  SetMomentumWR(mgr, GetMomentumWR(mgr) + state.GetVelocity());
  SetAngularMomentumWR(mgr, CAxisAngle(GetAngularMomentumWR(mgr) + state.GetAngularMomentum()));
}

CVector3f CPhysicsActorMP1::GetMomentumWR(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    return object->GetState().GetVelocity() * object->GetState().GetMass();
  }
  return CVector3f::skZeroVector;
}

CAxisAngle CPhysicsActorMP1::GetAngularMomentumWR(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    return CAxisAngle(CVector3f::ByElementMultiply(GetMomentOfInertiaWR(mgr),
                                                   object->GetState().GetAngularVelocity()));
  }
  return CAxisAngle::ZeroRotation();
}

bool CPhysicsActorMP1::WillMove(const CStateManager& mgr) {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  if (object == nullptr) {
    return false;
  }
  const CPhysicsState& state = object->GetState();
  return !IsZero(state.GetVelocity()) || !IsZero(state.GetImpulse()) ||
         !IsZero(state.GetTorque()) || !IsZero(state.GetMomentumlessImpulse()) ||
         !IsZero(state.GetAngularVelocity()) || !IsZero(state.GetAngularImpulse()) ||
         !IsZero(state.GetMomentumlessAngularImpulse()) || !IsZero(GetTotalForceWR(mgr));
}

CVector3f CPhysicsActorMP1::GetTotalForceWR(const CStateManager& mgr) const {
  const CVector3f& force = GetForceWR(mgr);
  return force + GetConstantForceWR(mgr);
}

void CPhysicsActorMP1::Stop(CStateManager& mgr) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->Stop();
  }
}

void CPhysicsActorMP1::ClearForcesAndTorques(CStateManager& mgr) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().ClearForcesAndImpulses();
  }
}

void CPhysicsActorMP1::ClearImpulses(CStateManager& mgr) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().ClearImpulses();
  }
}

void CPhysicsActorMP1::UseCollisionImpulses(CStateManager& mgr) {
  const float mass = GetMass(mgr);
  const float inverseMass = mass > 0.f ? 1.f / mass : 1.f;
  const CVector3f& velocity = GetVelocityWR(mgr);
  SetVelocityWR(mgr, GetImpulseWR(mgr) * inverseMass + velocity);
  const CAxisAngle impulse = GetAngularImpulseWR(mgr);
  if (!IsZero(impulse)) {
    const CInverseInertia inertia(CQuaternion::FromMatrix(GetTransform()), DefaultInertia(mass));
    const CAxisAngle change = inertia * impulse;
    SetAngularVelocityWR(mgr, CAxisAngle(change + GetAngularVelocityWR(mgr)));
  }
  SetImpulseWR(mgr, CVector3f::skZeroVector);
  SetAngularImpulseWR(mgr, CAxisAngle::ZeroRotation());
}

float CPhysicsActorMP1::GetMass(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    return object->GetState().GetMass();
  }
  return 0.f;
}

const CVector3f& CPhysicsActorMP1::GetVelocityWR(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  return object != nullptr ? object->GetState().GetVelocity() : CVector3f::skZeroVector;
}

const CVector3f& CPhysicsActorMP1::GetImpulseWR(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  return object != nullptr ? object->GetState().GetImpulse() : CVector3f::skZeroVector;
}

void CPhysicsActorMP1::SetVelocityWR(CStateManager& mgr, const CVector3f& velocity) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetVelocity(velocity);
  }
}

const CAxisAngle& CPhysicsActorMP1::GetAngularImpulseWR(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  return object != nullptr ? object->GetState().GetAngularImpulse() : CAxisAngle::ZeroRotation();
}

const CAxisAngle& CPhysicsActorMP1::GetAngularVelocityWR(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  return object != nullptr ? object->GetState().GetAngularVelocity() : CAxisAngle::ZeroRotation();
}

void CPhysicsActorMP1::SetAngularVelocityWR(CStateManager& mgr, const CAxisAngle& velocity) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetAngularVelocity(velocity);
  }
}

void CPhysicsActorMP1::SetImpulseWR(CStateManager& mgr, const CVector3f& impulse) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetImpulse(impulse);
  }
}

void CPhysicsActorMP1::SetAngularImpulseWR(CStateManager& mgr, const CAxisAngle& impulse) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetAngularImpulse(impulse);
  }
}

CVector3f CPhysicsActorMP1::CalculateNextFrameVelocityWR(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    const CPhysicsState& state = object->GetState();
    return state.GetImpulse() / state.GetMass() + state.GetVelocity();
  }
  return CVector3f::skZeroVector;
}

void CPhysicsActorMP1::MoveToWR(CStateManager& mgr, const CVector3f& position, float dt) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetVelocity((position - GetTransform().GetColumn(3)) / dt);
  }
}

void CPhysicsActorMP1::MoveInOneFrameWR(CStateManager& mgr, const CVector3f& position, float dt) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    const CVector3f offset = position - GetTransform().GetColumn(3);
    object->State().AddMomentumlessImpulse(offset * GetMass(mgr) / dt);
  }
}

CVector3f CPhysicsActorMP1::GetMoveToORImpulseWR(const CStateManager& mgr, const CVector3f& offset,
                                                 float dt) const {
  const CVector3f offsetWR = GetTransform().Rotate(offset);
  return offsetWR * GetMass(mgr) / dt;
}

CAxisAngle CPhysicsActorMP1::GetRotateToORAngularMomentumWR(const CStateManager& mgr,
                                                            const CQuaternion& rotation,
                                                            float dt) const {
  if (rotation.GetScalar() > 0.99999976f) {
    return CAxisAngle::ZeroRotation();
  }
  const CQuaternion rotationWR(rotation.GetScalar(), GetTransform().Rotate(rotation.GetVector()));
  const float halfAngle = acos(rotationWR.GetScalar());
  const float speed = 1.f / dt * (halfAngle + halfAngle);
  const CVector3f velocity = rotationWR.GetVector().AsNormalized() * speed;
  return CAxisAngle(velocity * GetMass(mgr) * kInertiaScale);
}

void CPhysicsActorMP1::MoveToOR(CStateManager& mgr, const CVector3f& offset, float dt) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    const CVector3f impulse = GetMoveToORImpulseWR(mgr, offset, dt);
    object->State().SetVelocity(impulse / GetMass(mgr));
  }
}

void CPhysicsActorMP1::RotateToOR(CStateManager& mgr, const CQuaternion& rotation, float dt) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddMomentumlessAngularImpulse(
        GetRotateToORAngularMomentumWR(mgr, rotation, dt));
  }
}

void CPhysicsActorMP1::MoveInOneFrameOR(CStateManager& mgr, const CVector3f& offset, float dt) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddMomentumlessImpulse(GetMoveToORImpulseWR(mgr, offset, dt));
  }
}

void CPhysicsActorMP1::RotateInOneFrameOR(CStateManager& mgr, const CQuaternion& rotation,
                                          float dt) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().AddMomentumlessAngularImpulse(
        GetRotateToORAngularMomentumWR(mgr, rotation, dt));
  }
}

void CPhysicsActorMP1::SetVelocityOR(CStateManager& mgr, const CVector3f& velocity) {
  SetVelocityWR(mgr, GetTransform().Rotate(velocity));
}

const CVector3f& CPhysicsActorMP1::GetForceWR(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  return object != nullptr ? object->GetState().GetForce() : CVector3f::skZeroVector;
}

CAxisAngle CPhysicsActorMP1::GetTorqueOR(const CStateManager& mgr) const {
  const CAxisAngle& torque = GetTorqueWR(mgr);
  return CAxisAngle(GetTransform().TransposeRotate(torque));
}

const CAxisAngle& CPhysicsActorMP1::GetTorqueWR(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  return object != nullptr ? object->GetState().GetTorque() : CAxisAngle::ZeroRotation();
}

void CPhysicsActorMP1::SetTorqueOR(CStateManager& mgr, const CAxisAngle& torque) {
  SetTorqueWR(mgr, CAxisAngle(GetTransform().Rotate(torque)));
}

void CPhysicsActorMP1::SetTorqueWR(CStateManager& mgr, const CAxisAngle& torque) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetTorque(torque);
  }
}

CAxisAngle CPhysicsActorMP1::GetAngularMomentumOR(const CStateManager& mgr) const {
  const CAxisAngle momentum = GetAngularMomentumWR(mgr);
  return CAxisAngle(GetTransform().TransposeRotate(momentum));
}

void CPhysicsActorMP1::SetAngularMomentumOR(CStateManager& mgr, const CAxisAngle& momentum) {
  SetAngularMomentumWR(mgr, CAxisAngle(GetTransform().Rotate(momentum)));
}

CAxisAngle CPhysicsActorMP1::GetAngularImpulseOR(const CStateManager& mgr) const {
  const CAxisAngle& impulse = GetAngularImpulseWR(mgr);
  return CAxisAngle(GetTransform().TransposeRotate(impulse));
}

void CPhysicsActorMP1::SetAngularImpulseOR(CStateManager& mgr, const CAxisAngle& impulse) {
  SetAngularImpulseWR(mgr, CAxisAngle(GetTransform().Rotate(impulse)));
}

CAxisAngle CPhysicsActorMP1::GetAngularVelocityOR(const CStateManager& mgr) const {
  const CAxisAngle& velocity = GetAngularVelocityWR(mgr);
  return CAxisAngle(GetTransform().TransposeRotate(velocity));
}

void CPhysicsActorMP1::SetAngularVelocityOR(CStateManager& mgr, const CAxisAngle& velocity) {
  if (PhysicsObject(mgr) != nullptr) {
    SetAngularVelocityWR(mgr, CAxisAngle(GetTransform().Rotate(velocity)));
  }
}

void CPhysicsActorMP1::SetMass(CStateManager& mgr, float mass) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetMass(mass);
    object->State().SetMomentOfInertia(DefaultInertia(mass));
    mHasMass = mass > 0.f;
    SetPhysicsObjectActive(mgr, IsPhysicsObjectActive(mgr));
  }
}

void CPhysicsActorMP1::SetInertiaTensorScalar(CStateManager& mgr, float inertia) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetMomentOfInertia(CVector3f::skOneVector * inertia);
  }
}

rstl::ncrc_ptr< CCollidableObject > CPhysicsActorMP1::GetCollisionPrimitive() const {
  return mCollisionPrimitive;
}

void CPhysicsActorMP1::MoveCollisionPrimitive(CStateManager& mgr, const CVector3f& offset) {
  SetPrimitiveOffset(offset);
}

CTransform4f CPhysicsActorMP1::GetPrimitiveTransform() const {
  return CTransform4f::Translate(GetTransform().GetColumn(3) + mPrimitiveOffset);
}

void CPhysicsActorMP1::CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                                    CStateManager& mgr) {}

void CPhysicsActorMP1::CollidedWithNew(CStateManager& mgr, const CCollisionInfoList& list) {}

const CAABox& CPhysicsActorMP1::GetBaseBoundingBox() const { return mBaseBoundingBox; }

CAABox CPhysicsActorMP1::GetMotionVolume(const CStateManager& mgr, float dt) const {
  CAABox volume = GetCollisionPrimitive()->GetTransformedAABox(GetPrimitiveTransform());
  const CVector3f move = CalculateNewVelocityWR_UsingImpulses(mgr) * dt;
  volume.AccumulateBounds(volume.GetMaxPoint() + move);
  volume.AccumulateBounds(volume.GetMinPoint() + move);
  const float up = __builtin_fmaxf(GetStepUpHeight(), 0.f) + 1.f;
  volume.AccumulateBounds(volume.GetMaxPoint() + CVector3f(-0.5f, up, 0.5f));
  const float down = __builtin_fmaxf(GetStepDownHeight(), 0.f) + 1.5f;
  volume.AccumulateBounds(volume.GetMinPoint() + CVector3f(0.5f, -down, -0.5f));
  return volume;
}

void CPhysicsActorMP1::SetBoundingBox(CStateManager& mgr, const CAABox& box) {
  mBaseBoundingBox = box;
  MoveCollisionPrimitive(mgr, CVector3f::skZeroVector);
}

float CPhysicsActorMP1::GetWeight(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    return object->GetState().GetMass() * kGravityAccel;
  }
  return 0.f;
}

CVector3f CPhysicsActorMP1::GetPrimitiveOffset() const { return mPrimitiveOffset; }

void CPhysicsActorMP1::SetPrimitiveOffset(const CVector3f& offset) { mPrimitiveOffset = offset; }

void CPhysicsActorMP1::SetStepDownHeight(float height) { mStepDownHeight = height; }

float CPhysicsActorMP1::GetStepDownHeight() const { return mStepDownHeight; }

void CPhysicsActorMP1::SetStepUpHeight(float height) { mStepUpHeight = height; }

float CPhysicsActorMP1::GetStepUpHeight() const { return mStepUpHeight; }

CVector3f CPhysicsActorMP1::GetOrbitPosition(const CStateManager& mgr) const {
  return GetBoundingBox().GetCenterPoint();
}

CVector3f CPhysicsActorMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (dt > 0.f) {
    const CMotionStateMP1 motion = PredictMotion(mgr, dt);
    return motion.GetTranslation() + GetBoundingBox().GetCenterPoint();
  }
  return GetBoundingBox().GetCenterPoint();
}

void CPhysicsActorMP1::SetCoefficientOfRestitutionModifier(float modifier) {
  mRestitutionModifier = modifier;
}

float CPhysicsActorMP1::GetCoefficientOfRestitutionModifier() const {
  return mRestitutionModifier;
}

void CPhysicsActorMP1::SetCollisionAccuracyModifier(float modifier) {
  mCollisionAccuracyModifier = modifier;
}

float CPhysicsActorMP1::GetCollisionAccuracyModifier() const { return mCollisionAccuracyModifier; }

void CPhysicsActorMP1::SetMaxVelocityAfterCollision(float velocity) {
  mMaxVelocityAfterCollision = velocity;
}

float CPhysicsActorMP1::GetMaxVelocityAfterCollision() const { return mMaxVelocityAfterCollision; }

CVector3f CPhysicsActorMP1::GetMomentOfInertiaWR(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  return object != nullptr ? object->GetState().GetMomentOfInertia() : CVector3f::skZeroVector;
}

const CVector3f& CPhysicsActorMP1::GetConstantForceWR(const CStateManager& mgr) const {
  const CPhysicsObject* object = GetPhysicsObject(mgr);
  return object != nullptr ? object->GetState().GetConstantForce() : CVector3f::skZeroVector;
}

void CPhysicsActorMP1::SetConstantForceWR(CStateManager& mgr, const CVector3f& force) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetConstantForce(force);
  }
}

float CPhysicsActorMP1::GetSpeed(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    return object->GetState().GetVelocity().Magnitude();
  }
  return 0.f;
}

CVector3f CPhysicsActorMP1::GetPreviousMomentumWR(const CStateManager& mgr) const {
  if (const CPhysicsObject* object = GetPhysicsObject(mgr)) {
    return object->GetState().GetPreviousVelocity() * object->GetState().GetMass();
  }
  return CVector3f::skZeroVector;
}

void CPhysicsActorMP1::SetForceWR(CStateManager& mgr, const CVector3f& force) {
  if (CPhysicsObject* object = PhysicsObject(mgr)) {
    object->State().SetForce(force);
  }
}

// An impulse that isn't more than the limit is nothing, others lose that much.
static inline float ReduceImpulse(float impulse, float limit) {
  return __builtin_fabsf(impulse) > limit ? impulse + (impulse > 0.f ? -limit : limit) : 0.f;
}

float CPhysicsActorMP1::Ship1_CollisionImpulseFiniteVsFinite(float mass0, float mass1,
                                                             float velNormDot, float restitution,
                                                             float limit) {
  return ReduceImpulse(-(restitution + 1.f) * velNormDot / (1.f / mass0 + 1.f / mass1), limit);
}

float CPhysicsActorMP1::Ship1_CollisionImpulseFiniteVsInfinite(float mass, float velNormDot,
                                                               float restitution, float limit) {
  return ReduceImpulse(-(restitution + 1.f) * velNormDot * mass, limit);
}
