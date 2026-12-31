#include "MetroidPrime/CCharacterPrimitiveSet.hpp"
#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableCapsule.hpp"
#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/IPrimitiveShape.hpp"
#include "Kyoto/Physics/CPhysicsKinematicMoverCollider.hpp"
#include "Kyoto/Physics/CPhysicsPassAllFilter.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesCollisionGOC.hpp"
#include "MetroidPrime/Components/CTouchSetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTouchSet.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCappedCylinderShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCapsuleShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"

static const NScriptMsg::EScriptAction skSA_ActivateComponent = {'ACMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};

// Two functions of the file itself; their names are guesses.
static void SetMover(CPhysicsObject& object, bool canBeRidden) {
  if (object.GetType() == NPhysicsTypes::kOT_Kinematic) {
    object.State().SetMoverCollider(
        rstl::rc_ptr< IPhysicsMoverCollider >(NEW CPhysicsKinematicMoverCollider(canBeRidden ? 1 : 3)));
  }
}

// Without the attribute the compiler hands over the collidable in two halves.
__attribute__((used))
static TPhysicsObjectId CreatePhysicsObject(CPhysicsWorld& world, const CCollisionMaterial& material,
                                            const TUniqueId& scriptObjectId, const TAreaId& area,
                                            const rstl::ncrc_ptr< CCollidableObject >& collidable, const CVector3f& center,
                                            const CTransform4f& xf,
                                            CCharacterPrimitiveSet::ECollisionInteraction interaction,
                                            CCharacterPrimitiveSet::ECanBeRidden canBeRidden) {
  const TPhysicsObjectId id = world.CreatePhysicsObject(
      collidable, material, 1.f, center, CVector3f::skZeroVector, xf, scriptObjectId, area,
      rstl::rc_ptr< ICollisionFilter >(NEW CPassAllCollisionFilter()),
      rstl::rc_ptr< IPhysicsCollisionResultFilter >(NEW CPhysicsPassAllFilter()),
      interaction != CCharacterPrimitiveSet::kCI_CollisionOnly ? NPhysicsTypes::kOT_Kinematic : NPhysicsTypes::kOT_Dynamic);
  if (CPhysicsObject* const object = world.PhysicsObjectById(id)) {
    const bool ridden = canBeRidden == CCharacterPrimitiveSet::kCBR_Yes;
    SetMover(*object, ridden);
    object->State().SetCanBeRidden(ridden);
  }
  return id;
}

CCharacterPrimitiveSet::CCharacterPrimitiveSet(
    CStateManager& mgr, CEntityGOC& entity, CChar& chr, const rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > >& prims,
    ECollisionInteraction interaction, const SLdrCommonTouchData& touchData, const uchar& id, const rstl::string& name,
    ECanBeRidden canBeRidden, int scaleNode, EIgnoreListMode ignoreListMode, float ignoreOtherEntityTime,
    const rstl::optional_object< float, true >& ignoreTime)
: mIgnoreList(TIgnoreAllocator(mIgnoreMemory))
, mTargetEntityId(kInvalidUniqueId)
, mBoundsUpdated()
, mGetDamageInfo()
, mInteraction(interaction)
, mTouchSet(nullptr)
, mCollision(nullptr)
, mTouchSetId(kInvalidUniqueId)
, mCollisionId(kInvalidUniqueId)
, mId(id)
, mName(CCRC32::CalculateOnString(name.data(), 0xffffffff), name.data())
, mScaleNode(scaleNode)
, mIgnoreListMode(ignoreListMode)
, mIgnoreOtherEntityTime(ignoreOtherEntityTime)
, mIgnoreTime(ignoreTime)
, mActive(true)
, mIgnoreListEnabled(false) {
  const CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
  CPhysicsWorld& world = *mgr.PhysicsWorld();
  mPrimitives.reserve(prims.size());

  SLdrTouchSet properties;
  properties.mCommonTouchData = SLdrCommonTouchData::MakeCopy(touchData);
  CTouchSetGOC* const touchSet = CTouchSetGOC::CreateTouchSet(mgr, entity, properties);
  if (touchSet != nullptr) {
    mTouchSet = touchSet;
    mTouchSetId = touchSet->GetUniqueId();
    mTouchSetSlot = touchSet->ConnectTouchCallback(
        TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >(this, &CCharacterPrimitiveSet::Touch));
    touchSet->ConnectIsIgnoringEntityFunctor(
        TFunctorR< const bool, const TUniqueId >(this, reinterpret_cast< const bool (CCharacterPrimitiveSet::*)(TUniqueId) const >(
                                                           &CCharacterPrimitiveSet::IsInIgnoreList)));
    touchSet->ConnectRemoveEntityFromIgnoreListFunctor(
        TFunctorR< void, const TUniqueId >(this, &CCharacterPrimitiveSet::RemoveFromIgnoreList));
    touchSet->ConnectGetDamageInfoFunctor(TFunctorR< const rstl::optional_object< CDamageInfo > >(
        this, &CCharacterPrimitiveSet::GetOptionalDamageInfo));
    touchSet->ConnectGetIgnoreOtherEntityTimeFunctor(
        TFunctorR< const float >(this, reinterpret_cast< const float (CCharacterPrimitiveSet::*)() const >(
                                           &CCharacterPrimitiveSet::GetIgnoreOtherEntityTime)));
  }
  if (interaction != kCI_TouchOnly) {
    CCharacterPrimitivesCollisionGOC* const collision = CCharacterPrimitivesCollisionGOC::CreateGOC(mgr, entity);
    mCollisionId = collision->GetUniqueId();
    mCollision = collision;
  }

  for (const rstl::ncrc_ptr< CAnimCollisionPrimInst >& prim : prims) {
    if (prim.get() == nullptr) {
      continue;
    }
    prim->Update(&chr);
    const IPrimitiveShape& shape = *prim->GetShape();
    TPhysicsObjectId physicsObjectId = kInvalidPhysicsObjectId;
    switch (shape.GetShapeType()) {
    case IPrimitiveShape::kST_Sphere: {
      const CSphereShape& sphere = static_cast< const CSphereShape& >(shape);
      const CSphere local(CVector3f(0.f, 0.f, 0.f), sphere.GetRadius());
      const CVector3f center = local.GetCenter();
      const CVector3f offset = sphere.GetOffset();
      rstl::ncrc_ptr< CCollidableObject > collidable;
      const int touchShape = touchSet == nullptr ? -1
                                                 : touchSet->AddPrimitiveShape(rstl::ncrc_ptr< IPrimitiveShapeData >(
                                                       NEW CSphereShapeData(CSphere(offset, sphere.GetRadius()))));
      if (interaction != kCI_TouchOnly) {
        collidable = rstl::ncrc_ptr< CCollidableObject >(NEW CCollidableSphere(mCollisionId, material, local, CCollidableSphere::kTB_Unknown0));
        physicsObjectId = CreatePhysicsObject(world, material, mCollisionId, entity.GetAreaId(), collidable, center,
                                              CTransform4f::Translate(offset), interaction, canBeRidden);
        mCollision->SetPhysicsObjectId(physicsObjectId);
      }
      mPrimitives.push_back(SPrimitive(physicsObjectId, prim, collidable, touchShape));
      break;
    }
    case IPrimitiveShape::kST_AABox: {
      const CBoxShape& box = static_cast< const CBoxShape& >(shape);
      const CAABox local(box.GetMin(), box.GetMax());
      const CVector3f center = local.GetCenterPoint();
      const CVector3f offset = box.GetOffset();
      rstl::ncrc_ptr< CCollidableObject > collidable;
      const int touchShape = touchSet == nullptr
                                 ? -1
                                 : touchSet->AddPrimitiveShape(rstl::ncrc_ptr< IPrimitiveShapeData >(
                                       NEW CAABoxShapeData(CAABox(box.GetMin() + offset, box.GetMax() + offset))));
      if (interaction != kCI_TouchOnly) {
        collidable = rstl::ncrc_ptr< CCollidableObject >(NEW CCollidableAABox(mCollisionId, material, local));
        physicsObjectId = CreatePhysicsObject(world, material, mCollisionId, entity.GetAreaId(), collidable, center,
                                              CTransform4f::Translate(offset), interaction, canBeRidden);
        mCollision->SetPhysicsObjectId(physicsObjectId);
      }
      mPrimitives.push_back(SPrimitive(physicsObjectId, prim, collidable, touchShape));
      break;
    }
    case IPrimitiveShape::kST_OBBox: {
      const COBBox& box = static_cast< const COBBoxShape& >(shape).GetBox();
      const CTransform4f xf = box.GetTransform();
      const CVector3f center = xf.TransposeRotate(box.GetTransform().GetTranslation() - xf.GetTranslation());
      rstl::ncrc_ptr< CCollidableObject > collidable;
      const int touchShape = touchSet == nullptr ? -1
                                                 : touchSet->AddPrimitiveShape(rstl::ncrc_ptr< IPrimitiveShapeData >(
                                                       NEW COBBoxShapeData(box)));
      if (interaction != kCI_TouchOnly) {
        const COBBox local(CTransform4f::skIdentity, box.GetSize());
        collidable = rstl::ncrc_ptr< CCollidableObject >(NEW CCollidableOBBox(mCollisionId, material, local));
        physicsObjectId = CreatePhysicsObject(world, material, mCollisionId, entity.GetAreaId(), collidable, center, xf,
                                              interaction, canBeRidden);
        mCollision->SetPhysicsObjectId(physicsObjectId);
      }
      mPrimitives.push_back(SPrimitive(physicsObjectId, prim, collidable, touchShape));
      break;
    }
    case IPrimitiveShape::kST_Capsule: {
      const CCapsuleShape& capsule = static_cast< const CCapsuleShape& >(shape);
      const CVector3f center = capsule.GetCapsule().GetCenter();
      const CTransform4f xf = capsule.GetTransform();
      rstl::ncrc_ptr< CCollidableObject > collidable;
      const int touchShape = touchSet == nullptr ? -1
                                                 : touchSet->AddPrimitiveShape(rstl::ncrc_ptr< IPrimitiveShapeData >(
                                                       NEW CCapsuleShapeData(capsule)));
      if (interaction != kCI_TouchOnly) {
        collidable =
            rstl::ncrc_ptr< CCollidableObject >(NEW CCollidableCapsule(mCollisionId, material, capsule.GetCapsule(),
                                                                   CCollidableCapsule::ETransformType(0)));
        physicsObjectId = CreatePhysicsObject(world, material, mCollisionId, entity.GetAreaId(), collidable, center, xf,
                                              interaction, canBeRidden);
        mCollision->SetPhysicsObjectId(physicsObjectId);
      }
      mPrimitives.push_back(SPrimitive(physicsObjectId, prim, collidable, touchShape));
      break;
    }
    case IPrimitiveShape::kST_CappedCylinder: { // these only touch
      const int touchShape = touchSet == nullptr
                                 ? -1
                                 : touchSet->AddPrimitiveShape(rstl::ncrc_ptr< IPrimitiveShapeData >(
                                       NEW CCappedCylinderShapeData(static_cast< const CCappedCylinderShape& >(shape))));
      mPrimitives.push_back(SPrimitive(physicsObjectId, prim, rstl::ncrc_ptr< CCollidableObject >(), touchShape));
      break;
    }
    }
  }
  if (!mPrimitives.empty()) {
    rstl::sort(mPrimitives.begin(), mPrimitives.end(), SPrimitiveSortPredicate());
    if (touchSet != nullptr) {
      touchSet->RecalculatePrimitiveShapeBounds(mgr);
    }
  }
}

CCharacterPrimitiveSet::~CCharacterPrimitiveSet() {}

void CCharacterPrimitiveSet::Destroy(CStateManager& mgr) {
  CPhysicsWorld* const world = mgr.PhysicsWorld();
  for (SPrimitive& primitive : mPrimitives) {
    world->DeletePhysicsObject(primitive.mPhysicsObjectId);
    primitive.mPhysicsObjectId = kInvalidPhysicsObjectId;
  }
}

void CCharacterPrimitiveSet::SetActive(CStateManager& mgr, CChar& chr, bool active) {
  mActive = active;
  CPhysicsWorld* const world = mgr.PhysicsWorld();
  if (mTouchSet != nullptr) {
    mTouchSet->QueueScriptMsgToSelf(active ? skSA_ActivateComponent : skSA_DeactivateComponent, rstl::rc_ptr< const SLdrActionPayload >());
  }
  if (active) {
    for (SPrimitive& primitive : mPrimitives) {
      if (CPhysicsObject* const object = world->PhysicsObjectById(primitive.mPhysicsObjectId)) {
        if (object->GetState().GetActivationState() != CPhysicsState::kOAS_Active) {
          UpdatePrimitives(mgr, kCI_TouchAndCollision, chr, kPUT_Teleport);
        }
        object->State().SetActive(true);
      }
    }
  } else {
    for (SPrimitive& primitive : mPrimitives) {
      if (CPhysicsObject* const object = world->PhysicsObjectById(primitive.mPhysicsObjectId)) {
        object->State().SetActive(false);
      }
    }
  }
  if (mIgnoreListMode == kILM_WhileActive) {
    if (active) {
      ClearIgnoreList();
    }
    mIgnoreListEnabled = active;
  }
}

void CCharacterPrimitiveSet::UpdatePrimitives(CStateManager& mgr, ECollisionInteraction interaction, CChar& chr,
                                              EPositionUpdateType type) {
  CPhysicsWorld* const world = mgr.PhysicsWorld();
  CTouchSetGOC* const touchSet = mTouchSet;
  if (!mPrimitives.empty()) {
    chr.BuildPose();
    for (const SPrimitive& primitive : mPrimitives) {
      CAnimCollisionPrimInst* const inst = primitive.mInst.get();
      inst->Update(&chr);
      UpdatePrimitive(primitive, *world, touchSet, *inst->GetShape(), interaction, chr, type);
    }
  }
  if (interaction != kCI_CollisionOnly && touchSet != nullptr) {
    touchSet->RecalculatePrimitiveShapeBounds(mgr);
    if (touchSet->IsReallyActive() && mBoundsUpdated) {
      mBoundsUpdated(mgr, touchSet->GetTouchBounds(mgr));
    }
  }
}

void CCharacterPrimitiveSet::Update(CStateManager& mgr, float dt, ECollisionInteraction interaction, CChar& chr) {
  UpdatePrimitives(mgr, interaction, chr, kPUT_Move);
  if (mIgnoreTime.valid()) {
    for (TIgnoreInfos::iterator it = mIgnoreList.begin(); it != mIgnoreList.end();) {
      const TIgnoreInfos::iterator at = it;
      at->second.mTime -= dt;
      ++it;
      if (at->second.mTime <= 0.f) {
        mIgnoreList.erase(at);
      }
    }
  }
  if (mIgnoreListEnabled && !mNewlyIgnored.empty() && uint(mIgnoreList.size() + mNewlyIgnored.size()) < 100) {
    const float time = mIgnoreTime.valid() ? *mIgnoreTime : 0.f;
    for (const TUniqueId& id : mNewlyIgnored) {
      mIgnoreList[id].mTime = time;
    }
  }
  mNewlyIgnored.clear();
}

void CCharacterPrimitiveSet::PostPhysicsUpdate(CStateManager& mgr, float dt) {
  CPhysicsWorld* const world = mgr.PhysicsWorld();
  for (SPrimitive& primitive : mPrimitives) {
    const CPhysicsObject* const object = world->PhysicsObjectById(primitive.mPhysicsObjectId);
    if (object != nullptr && object->GetState().GetActivationState() == CPhysicsState::kOAS_Active) {
      const CCollisionInfoList& list = object->GetState().GetLastCollisionInfo();
      if (!list.GetInfos().empty()) {
        CollidedWith(mgr, primitive.mPhysicsObjectId, list);
      }
    }
  }
}

void CCharacterPrimitiveSet::Touch(CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other) {
  if (mActive) {
    mTouched.Send(mgr, mId, self, other);
  }
}

void CCharacterPrimitiveSet::CollidedWith(CStateManager& mgr, const TPhysicsObjectId& id, const CCollisionInfoList& list) {
  if (CTouchSetGOC* const touchSet = mTouchSet) {
    mCollidedWith.Send(mgr, mId, id, *touchSet, list);
  }
}

void CCharacterPrimitiveSet::EvaluateCollisionResolutionResponse(CStateManager& mgr, const TPhysicsObjectId& id,
                                                                 const CCollisionInfoList& list, CCollisionInfoList& out,
                                                                 const CCollisionInfo& info, ITouchableGOC& other) {
  if (CTouchSetGOC* const touchSet = mTouchSet) {
    mEvaluateResponse.Send(mgr, mId, id, list, out, info, other, *touchSet);
  }
}

void CCharacterPrimitiveSet::ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                                         const CDamageInfo& info, CDamageResult& result) {
  mApplyDamage.Send(mgr, mId, parms, info, result);
}

void CCharacterPrimitiveSet::SetCollisionMaterial(CStateManager& mgr, const CCollisionMaterial& material) {
  if (mInteraction != kCI_TouchOnly) {
    CPhysicsWorld* const world = mgr.PhysicsWorld();
    for (SPrimitive& primitive : mPrimitives) {
      if (CPhysicsObject* const object = world->PhysicsObjectById(primitive.mPhysicsObjectId)) {
        object->State().SetCollisionMaterial(material);
      }
    }
  }
}

void CCharacterPrimitiveSet::SetCollisionFilter(CStateManager& mgr, const rstl::rc_ptr< ICollisionFilter >& filter) {
  if (mInteraction != kCI_TouchOnly) {
    CPhysicsWorld* const world = mgr.PhysicsWorld();
    for (SPrimitive& primitive : mPrimitives) {
      if (CPhysicsObject* const object = world->PhysicsObjectById(primitive.mPhysicsObjectId)) {
        object->State().SetCollisionFilter(filter);
      }
    }
  }
}

void CCharacterPrimitiveSet::SetCanBeRidden(CStateManager& mgr, bool canBeRidden) {
  if (mInteraction != kCI_TouchOnly) {
    CPhysicsWorld* const world = mgr.PhysicsWorld();
    for (SPrimitive& primitive : mPrimitives) {
      if (CPhysicsObject* const object = world->PhysicsObjectById(primitive.mPhysicsObjectId)) {
        SetMover(*object, canBeRidden);
        object->State().SetCanBeRidden(canBeRidden);
      }
    }
  }
}

bool CCharacterPrimitiveSet::IsInIgnoreList(TUniqueId id) const {
  if (mTargetEntityId != id && mTargetEntityId != kInvalidUniqueId) {
    return true;
  }
  return mIgnoreList.find(id) != mIgnoreList.end();
}

void CCharacterPrimitiveSet::AddToIgnoreList(TUniqueId id) {
  if (!IsInIgnoreList(id) && mNewlyIgnored.size() < 100 &&
      rstl::find(mNewlyIgnored.begin(), mNewlyIgnored.end(), id) == mNewlyIgnored.end()) {
    mNewlyIgnored.push_back(id);
  }
}

void CCharacterPrimitiveSet::RemoveFromIgnoreList(TUniqueId id) { mIgnoreList.erase(id); }

float CCharacterPrimitiveSet::GetIgnoreOtherEntityTime() const { return mIgnoreOtherEntityTime; }

const rstl::optional_object< CDamageInfo > CCharacterPrimitiveSet::GetOptionalDamageInfo() const {
  if (mGetDamageInfo) {
    return mGetDamageInfo(mId);
  }
  return rstl::optional_object< CDamageInfo >();
}

const CPhysicsObject* CCharacterPrimitiveSet::GetPhysicsObject(const CStateManager& mgr) const {
  const CPhysicsWorld* const world = mgr.PhysicsWorld();
  for (const SPrimitive& primitive : mPrimitives) {
    if (const CPhysicsObject* const object = world->GetPhysicsObjectById(primitive.mPhysicsObjectId)) {
      return object;
    }
  }
  return nullptr;
}

bool CCharacterPrimitiveSet::HasPhysicsObjectId(const TPhysicsObjectId& id) const {
  return rstl::binary_find(mPrimitives.begin(), mPrimitives.end(), id, SPrimitiveSortPredicate()) != mPrimitives.end();
}

bool CCharacterPrimitiveSet::HasUniqueId(TUniqueId id) const {
  if (kInvalidUniqueId == id) {
    return false;
  }
  return mTouchSetId == id || mCollisionId == id;
}

void CCharacterPrimitiveSet::SetBoundsUpdatedCallback(const TFunctorR< void, CStateManager&, const CAABox& >& callback) {
  mBoundsUpdated = callback;
}

void CCharacterPrimitiveSet::ConnectTouchCallback(
    const TFunctorR< void, CStateManager&, const uchar, ITouchableGOC&, ITouchableGOC& >& callback) {
  mTouchedSlot = mTouched.Connect(callback);
}

void CCharacterPrimitiveSet::ConnectCollidedWithCallback(
    const TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&, ITouchableGOC&, const CCollisionInfoList& >&
        callback) {
  mCollidedWithSlot = mCollidedWith.Connect(callback);
}

void CCharacterPrimitiveSet::ConnectApplyDamageCallback(
    const TFunctorR< void, CStateManager&, const uchar, const NDamageUtil::SDamageParameters&, const CDamageInfo&,
                     CDamageResult& >& callback) {
  mApplyDamageSlot = mApplyDamage.Connect(callback);
}

void CCharacterPrimitiveSet::ConnectEvaluateCollisionResolutionResponseCallback(
    const TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&, const CCollisionInfoList&, CCollisionInfoList&,
                     const CCollisionInfo&, ITouchableGOC&, ITouchableGOC& >& callback) {
  mEvaluateResponseSlot = mEvaluateResponse.Connect(callback);
}

void CCharacterPrimitiveSet::ConnectGetDamageInfoFunctor(
    const TFunctorR< const rstl::optional_object< CDamageInfo >, const uint >& functor) {
  mGetDamageInfo = functor;
}

void CCharacterPrimitiveSet::UpdatePrimitive(const SPrimitive& primitive, CPhysicsWorld& world, CTouchSetGOC* touchSet,
                                             const IPrimitiveShape& shape, ECollisionInteraction interaction, CChar& chr,
                                             EPositionUpdateType type) {
  CTransform4f xf;
  CVector3f center;
  switch (shape.GetShapeType()) {
  case IPrimitiveShape::kST_Sphere: {
    const CVector3f& offset = static_cast< const CSphereShape& >(shape).GetOffset();
    xf = CTransform4f::Translate(offset);
    center = offset;
    break;
  }
  case IPrimitiveShape::kST_AABox: {
    const CAABox bounds = shape.BuildBounds();
    xf = CTransform4f::Translate(static_cast< const CBoxShape& >(shape).GetOffset());
    center = bounds.GetCenterPoint();
    break;
  }
  case IPrimitiveShape::kST_OBBox:
    xf = static_cast< const COBBoxShape& >(shape).GetBox().GetTransform();
    center = xf.GetTranslation();
    break;
  case IPrimitiveShape::kST_Capsule:
    xf = static_cast< const CCapsuleShape& >(shape).GetTransform();
    center = xf.GetTranslation();
    break;
  case IPrimitiveShape::kST_CappedCylinder:
    xf = static_cast< const CCappedCylinderShape& >(shape).GetTransform();
    center = xf.GetTranslation();
    break;
  default:
    return;
  }

  const float scale = GetPrimitiveScale(chr, mScaleNode, primitive, shape);
  if (interaction == kCI_TouchAndCollision || interaction == kCI_CollisionOnly) {
    if (interaction == kCI_CollisionOnly && shape.GetShapeType() == IPrimitiveShape::kST_Sphere) {
      CCollidableSphere* const collidable = static_cast< CCollidableSphere* >(primitive.mCollidable.get());
      const float radius = static_cast< const CSphereShape& >(shape).GetRadius();
      if (collidable != nullptr && collidable->GetSphere().GetRadius() != radius) {
        collidable->SetSphere(CSphere(collidable->GetSphere().GetCenter(), radius));
      }
    }
    if (CPhysicsObject* const object = world.PhysicsObjectById(primitive.mPhysicsObjectId)) {
      if (type == kPUT_Teleport) {
        object->TeleportObject(xf, CPhysicsObject::kRP_No);
      } else {
        const float perSecond = 1.f / world.GetScaledTimeStep();
        const CVector3f distance = xf.GetTranslation() - object->GetState().GetTranslation();
        object->State().AddMomentumlessImpulse(perSecond * (distance * object->GetState().GetMass()));
        const CQuaternion target = CQuaternion::FromMatrix(xf.AsOrthonormalized().GetRotation());
        const CQuaternion& rotation = object->GetState().GetRotation();
        const CQuaternion delta =
            CQuaternion::Multiply(target, CQuaternion(rotation.GetScalar(), -rotation.GetVector()));
        if (!close_enough(delta, CQuaternion::sNoRotation, 0.001f)) {
          const CAxisAngle turn = CAxisAngle::FromQuaternion(delta);
          object->State().AddMomentumlessAngularImpulse(CAxisAngle(perSecond * turn));
        }
      }
    }
  }
  if (touchSet != nullptr && interaction != kCI_CollisionOnly && primitive.mTouchShape != -1) {
    touchSet->MovePrimitiveShape(primitive.mTouchShape, center, scale, shape);
  }
}

float CCharacterPrimitiveSet::GetPrimitiveScale(const CChar& chr, int node, const SPrimitive& primitive,
                                                const IPrimitiveShape& shape) const {
  if (node != -1 && shape.GetShapeType() == IPrimitiveShape::kST_Sphere) {
    return chr.GetTransform(node).GetRow(0).Magnitude();
  }
  return 1.f;
}
