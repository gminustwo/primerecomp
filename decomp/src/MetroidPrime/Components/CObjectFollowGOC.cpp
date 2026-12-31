#include "MetroidPrime/Components/CObjectFollowGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/CDrivableGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CPickupGOC.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/IGameObjectComponentVisitorNc.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectFollow.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"
#include "rstl/vector_grow.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Driver = {0x42ab73f3};
static const NScriptMsg::EScriptLink skSL_Driven = {0x13cb2cbb};
static const NScriptMsg::EScriptLink skSL_InitialTransformDriver = {0x41b82cad};
static const NScriptMsg::EScriptLink skSL_DriverOrientation = {0xd351c3b4};
static const NScriptMsg::EScriptLink skSL_UpdateAfter = {0x96e0a329};
static const NScriptMsg::EScriptLink skSL_Volume = {0x813d3bf6};
static const NScriptMsg::EScriptLink skSL_UnwindingPath = {0x4269246c};
static const EComponentInterfaceType skObjectFollow = EComponentInterfaceType(0x10ea9ec8);
static const EComponentInterfaceType skDynamicActorCollision = EComponentInterfaceType(0xfbbdacd);
static const EComponentInterfaceType skPickup = EComponentInterfaceType(0x481ea5af);
static const EComponentInterfaceType skDrivable = EComponentInterfaceType(0x244019eb);
static const EComponentInterfaceType skPathControl = EComponentInterfaceType(-0xfdbf2dd);

// Gives the objects that can be driven the ids of what moves and turns them.
class CObjectFollowGOC::CSetDriverVisitor : public IGameObjectComponentVisitorNc {
public:
  CSetDriverVisitor(TUniqueId driver, TUniqueId orientation);
  void Visit(CStateManager& mgr, CGameObjectComponent& component) override;

private:
  TUniqueId mDriver;
  TUniqueId mOrientation;
};

// Moves the splines of an object instead of the object.
class CObjectFollowGOC::CMoverVisitor : public IGameObjectComponentVisitorNc {
public:
  CMoverVisitor(CObjectFollowGOC& follow, const CTransform4f& xf);
  void Visit(CStateManager& mgr, CGameObjectComponent& component) override;

private:
  CObjectFollowGOC& mFollow;
  const CTransform4f& mTransform;
  bool mMoved;
};

static inline CTransform4f IdentityTransform() {
  return CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
}

static inline CQuaternion Conjugate(const CQuaternion& q) {
  return CQuaternion(q.GetScalar(), -q.GetVector());
}

// An active one goes first.
static inline TUniqueId FindPreferred(const CGameObjectComponent& component, const CStateManager& mgr,
                                      NScriptMsg::EScriptLink link, TUniqueId given = kInvalidUniqueId) {
  TUniqueId id = given;
  if (kInvalidUniqueId == id) {
    id = component.FindLinkedObject_if(mgr.GetObjectManager(), link, NGOCUtils::CIsActiveGOCPredicate());
  }
  if (kInvalidUniqueId == id) {
    id = component.FindLinkedObject(mgr.GetObjectManager(), link);
  }
  return id;
}

static inline CEntityGOC* EntityOf(const CGameObjectComponent* component) {
  return component != nullptr ? component->GetEntityGOC() : nullptr;
}

static inline TUniqueId OriginatorEntityId(const CStateManager& mgr, const CScriptMsg& msg) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  return component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId;
}

static inline CEulerAngles EulerFromDegrees(const CVector3f& degrees) {
  return CEulerAngles::FromXYZ(CRelAngle::FromDegrees(degrees.GetX()), CRelAngle::FromDegrees(degrees.GetY()),
                               CRelAngle::FromDegrees(degrees.GetZ()), CEulerAngles::kRO_PitchYawRoll);
}

// Turns it around one axis only.
static inline void KeepAxis(CTransform4f& xf, ELdrObjectFollowOrientationAxis axis) {
  if (int(axis) == 0) {
    return;
  }
  CVector3f direction = xf.GetColumn(2);
  CVector3f up = CVector3f::skUpVector;
  switch (int(axis)) {
  case 1:
    direction.SetY(0.f);
    break;
  case 2:
    direction.SetZ(0.f);
    up = CVector3f::skForwardVector;
    break;
  case 3:
    direction.SetX(-0.f);
    up = CVector3f::skRightVector;
    break;
  }
  if (direction.IsNormalizable()) {
    const CVector3f position = xf.GetColumn(3);
    xf = CTransform4f::LookAt(position, position + direction, up, 1.9073486e-06f);
  }
}

COMPONENT_CASTS_SOURCE(CObjectFollowGOC, 0x10ea9ec8)

COMPONENT_TYPE_SOURCE(CObjectFollowGOC, 0x10ea9ec8)

COMPONENT_INTERFACE_SOURCE(CObjectFollowGOC, 0x10ea9ec8)

void CObjectFollowGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1ef8da78:
    OnAction_ClearDynamicDriver(mgr, msg);
    break;
  case 0x1f022f49:
    OnAction_DisableDebugDraw(mgr, msg);
    break;
  case 0x358db76c:
    OnAction_AddOriginatorAsDynamicFollower(mgr, msg);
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
  case 0x4ab04430:
    OnAction_RemoveOriginatorAsDynamicDriver(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x8bbb074d:
    OnAction_ForceUpdate(mgr, msg);
    break;
  case 0xbe07f6b4:
    OnAction_SetOriginatorAsDynamicDriver(mgr, msg);
    break;
  case 0xc928eb2a:
    OnAction_RemoveOriginatorAsDynamicFollower(mgr, msg);
    break;
  case 0xca1cd315:
    OnAction_ClearDynamicFollowers(mgr, msg);
    break;
  case 0xe3336f37:
    OnAction_ReInitialize(mgr, msg);
    break;
  case 0xe565a043:
    OnAction_EnableDebugDraw(mgr, msg);
    break;
  }
}

CObjectFollowGOC::CObjectFollowGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mObjectFollowJointCallbackSlot1(*this, &CObjectFollowGOC::ObjectFollowJointCallback)
, mObjectFollowJointCallbackSlot2(*this, &CObjectFollowGOC::ObjectFollowJointCallback)
, mAfterUpdateDisplayManagerObjectFollowCameraSlot(*this,
                                                   &CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowCamera)
, mTransformChangedExternallySlot(*this, &CObjectFollowGOC::TransformChangedExternally)
, mJoint(-1)
, mInitialBase(IdentityTransform())
, mInitialBaseInverse(IdentityTransform())
, mInitial(IdentityTransform())
, mInitialInverse(IdentityTransform())
, mLast(IdentityTransform())
, mLastDirection(0.f, 0.f, 0.f)
, mDriverMoved(false)
, mShapesGiven(false)
, mDebugDraw(false)
, mFollowGenerated(false)
, mDynamicDriver(kInvalidUniqueId)
, mUpdate()
, mAfterUpdateSlot(*this, &CObjectFollowGOC::AfterUpdateSignalNoOp)
, mUnwindingPhase(0.f) {}

CObjectFollowGOC::~CObjectFollowGOC() {}

void CObjectFollowGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mObjectFollowJointCallbackSlot1.Disconnect();
  mObjectFollowJointCallbackSlot2.Disconnect();
  mAfterUpdateDisplayManagerObjectFollowCameraSlot.Disconnect();
  mAfterUpdateSlot.Disconnect();
  mTransformChangedExternallySlot.Disconnect();
  mPickupSlots.clear();
  mUpdate = TFunctorR< void, CStateManager&, float >();
  mAfterUpdateSignal.DisconnectAll();
  mEntitiesGeneratedSlot.reset();
}

void CObjectFollowGOC::OnAction_ForceUpdate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive() && HasDrivenObjects(mgr) && mUpdate) {
    mUpdate(mgr, 0.f);
  }
}

void CObjectFollowGOC::OnAction_ReInitialize(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    ConnectFunctors(mgr);
  }
}

void CObjectFollowGOC::OnAction_AddOriginatorAsDynamicFollower(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    AddDynamicFollower(mgr, OriginatorEntityId(mgr, msg));
  }
}

void CObjectFollowGOC::OnAction_RemoveOriginatorAsDynamicFollower(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    RemoveDynamicFollower(mgr, OriginatorEntityId(mgr, msg));
  }
}

void CObjectFollowGOC::OnAction_ClearDynamicFollowers(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive() && !mDynamicFollowers.empty()) {
    mDynamicFollowers.clear();
    DynamicDriverOrFollowerChange(mgr);
  }
}

void CObjectFollowGOC::OnAction_SetOriginatorAsDynamicDriver(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    SetDynamicDriverById(mgr, OriginatorEntityId(mgr, msg));
  }
}

void CObjectFollowGOC::OnAction_RemoveOriginatorAsDynamicDriver(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive() && OriginatorEntityId(mgr, msg) == mDynamicDriver) {
    SetDynamicDriverById(mgr, kInvalidUniqueId);
  }
}

void CObjectFollowGOC::OnAction_ClearDynamicDriver(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    SetDynamicDriverById(mgr, kInvalidUniqueId);
  }
}

void CObjectFollowGOC::OnAction_EnableDebugDraw(CStateManager& mgr, const CScriptMsg& msg) {
  mDebugDraw = true;
}

void CObjectFollowGOC::OnAction_DisableDebugDraw(CStateManager& mgr, const CScriptMsg& msg) {
  mDebugDraw = false;
}

inline void CObjectFollowGOC::ApplyOverrideOrientation(const CStateManager& mgr, CTransform4f& xf) const {
  if (const CEntityGOC* const orientation = GetOverrideDriverOrientationEntity(mgr)) {
    xf.SetRotation(orientation->Placement().mTransform.GetRotation());
  }
}

inline void CObjectFollowGOC::ApplyDriverOrientation(const CStateManager& mgr, CTransform4f& xf) {
  if (const CEntityGOC* const orientation = GetOverrideDriverOrientationEntity(mgr)) {
    xf.SetRotation(orientation->Placement().mTransform.GetRotation());
  } else if (int(Properties< SLdrObjectFollow >().mObjectFollowOrientation) == 5) {
    xf = GetTransformFromMovementDirection(xf);
    mLastDirection = xf.GetColumn(2);
  }
}

inline void CObjectFollowGOC::Follow(CStateManager& mgr, const CTransform4f& xf) {
  DoFollowTransform(mgr, xf, rstl::optional_object< rstl::vector< TUniqueId > >());
  mLast = xf;
}

void CObjectFollowGOC::ObjectFollowJointCallback(CStateManager& mgr, float dt) {
  CTransform4f xf = GetJointTransform(mgr, mJoint);
  ApplyOverrideOrientation(mgr, xf);
  Follow(mgr, xf);
  mAfterUpdateSignal.Emit(mgr, dt, NObjectFollow::kMO_Yes);
}

void CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowCamera(CStateManager& mgr, float dt) {
  CTransform4f xf = mgr.DisplayManager()->GetCurrentCameraTransformWithShake(mgr);
  ApplyDriverOrientation(mgr, xf);
  Follow(mgr, xf);
  mAfterUpdateSignal.Emit(mgr, dt, NObjectFollow::kMO_Yes);
}

void CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowAudioListener(CStateManager& mgr, float dt) {
  CTransform4f xf = CAudioManager::GetListenerTransform();
  ApplyDriverOrientation(mgr, xf);
  Follow(mgr, xf);
  mAfterUpdateSignal.Emit(mgr, dt, NObjectFollow::kMO_Yes);
}

void CObjectFollowGOC::ObjectFollowObjectCallback(CStateManager& mgr, float dt) {
  NObjectFollow::EMovedObject moved = NObjectFollow::kMO_No;
  if (!Properties< SLdrObjectFollow >().x89_ || mTransformChangedExternallySlot.GetSignal() == nullptr ||
      mDriverMoved) {
    if (const CEntityGOC* const driver = GetDriverEntity(mgr, kRP_Yes)) {
      CTransform4f xf = driver->Placement().mTransform;
      ApplyDriverOrientation(mgr, xf);
      Follow(mgr, xf);
    }
    moved = NObjectFollow::kMO_Yes;
    mDriverMoved = false;
  }
  mAfterUpdateSignal.Emit(mgr, dt, moved);
}

void CObjectFollowGOC::ObjectFollowJointCallbackAdapter(CStateManager& mgr, float dt,
                                                        NObjectFollow::EMovedObject moved) {
  ObjectFollowJointCallback(mgr, dt);
}

void CObjectFollowGOC::ObjectFollowObjectCallbackAdapter(CStateManager& mgr, float dt,
                                                         NObjectFollow::EMovedObject moved) {
  ObjectFollowObjectCallback(mgr, dt);
}

void CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowCameraAdapter(CStateManager& mgr, float dt,
                                                                          NObjectFollow::EMovedObject moved) {
  AfterUpdateDisplayManagerObjectFollowCamera(mgr, dt);
}

void CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowAudioListenerAdapter(CStateManager& mgr, float dt,
                                                                                 NObjectFollow::EMovedObject moved) {
  AfterUpdateDisplayManagerObjectFollowAudioListener(mgr, dt);
}

void CObjectFollowGOC::AfterUpdateSignalNoOp(CStateManager& mgr, float dt, NObjectFollow::EMovedObject moved) {}

void CObjectFollowGOC::TransformChangedExternally(const CEntityGOC& entity) {
  mDriverMoved = true;
}

void CObjectFollowGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  ConnectFunctors(mgr);
}

void CObjectFollowGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  ConnectFunctors(mgr);
}

void CObjectFollowGOC::PostAreaMoved(CStateManager& mgr, const CVector3f& offset) {
  CGameObjectComponent::PostAreaMoved(mgr, offset);
  ConnectFunctors(mgr);
}

void CObjectFollowGOC::DynamicDriverOrFollowerChange(CStateManager& mgr) {
  ConnectFunctors(mgr);
}

void CObjectFollowGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  GatherVolumes(mgr);
}

NGeneration::EResetResult CObjectFollowGOC::ResetForGeneration(CStateManager& mgr,
                                                               const NGeneration::SGenerateOptions& options) {
  GatherVolumes(mgr);
  mDynamicFollowers.clear();
  mDynamicDriver = kInvalidUniqueId;
  return NGeneration::EResetResult(0);
}

inline void CObjectFollowGOC::CacheInitialTransform(const CTransform4f& base, const CTransform4f& xf) {
  mInitialBase = base;
  mInitialBaseInverse = mInitialBase.GetInverse();
  mInitial = xf;
  mInitialInverse = mInitial.GetInverse();
}

inline void CObjectFollowGOC::ConnectUpdate(CObjectFollowGOC* other, TFrameSignal& signal, TFrameSignal::slot& slot,
                                            void (CObjectFollowGOC::*update)(CStateManager&, float),
                                            void (CObjectFollowGOC::*adapter)(CStateManager&, float,
                                                                              NObjectFollow::EMovedObject)) {
  mUpdate = TFunctorR< void, CStateManager&, float >(this, update);
  if (other != nullptr) {
    mAfterUpdateSlot.SetMethod(adapter);
    other->ConnectAfterUpdateCallback(mAfterUpdateSlot);
  } else if (!Properties< SLdrObjectFollow >().x88_) {
    signal.Connect(slot);
    slot.SetMethod(update);
    slot.SetActive(true);
  }
}

void CObjectFollowGOC::ConnectFunctors(CStateManager& mgr) {
  mTransformChangedExternallySlot.Disconnect();
  mObjectFollowJointCallbackSlot1.SetActive(false);
  mObjectFollowJointCallbackSlot2.SetActive(false);
  mAfterUpdateDisplayManagerObjectFollowCameraSlot.SetActive(false);
  mAfterUpdateSlot.Disconnect();
  mPickupSlots.clear();
  mUpdate = TFunctorR< void, CStateManager&, float >();
  if (!IsActive() || !HasPotentialDrivenObjects()) {
    return;
  }
  CObjectFollowGOC* const other = static_cast< CObjectFollowGOC* >(
      mgr.ObjectManager().ComponentById(FindLinkedComponent(mgr.GetObjectManager(), skSL_UpdateAfter, skObjectFollow)));
  switch (int(GetObjectFollowType())) {
  case 0:
  case 4: {
    if (!TryCacheInitialTransformFromInitialTransformDriverOverride(mgr)) {
      if (const CEntityGOC* const driver = GetDriverEntity(mgr, kRP_No)) {
        mInitialBase = driver->GetAreaTransform();
        mInitial = driver->Placement().mTransform;
        if (const CEntityGOC* const orientation = GetOverrideDriverOrientationEntity(mgr)) {
          mInitialBase.SetRotation(orientation->GetAreaTransform());
          mInitial.SetRotation(orientation->Placement().mTransform);
        }
        mInitialBaseInverse = mInitialBase.GetInverse();
        mInitialInverse = mInitial.GetInverse();
      }
    }
    if (const CEntityGOC* const driver = GetDriverEntity(mgr, kRP_Yes)) {
      mLast = driver->Placement().mTransform;
      ApplyOverrideOrientation(mgr, mLast);
    }
    if (DoesDriverHaveDynamicPhysics(mgr)) {
      ConnectUpdate(other, GetEntityGOC()->GetArea()->AfterPhysics(), mObjectFollowJointCallbackSlot1,
                    &CObjectFollowGOC::ObjectFollowObjectCallback,
                    &CObjectFollowGOC::ObjectFollowObjectCallbackAdapter);
    } else {
      ConnectUpdate(other, GetEntityGOC()->GetArea()->AfterThink(), mObjectFollowJointCallbackSlot2,
                    &CObjectFollowGOC::ObjectFollowObjectCallback,
                    &CObjectFollowGOC::ObjectFollowObjectCallbackAdapter);
    }
    if (mUpdate && BuildLinkedEditorIdCount(skSL_Driver) == 1) {
      if (CEntityGOC* const driver = DriverEntity(mgr)) {
        driver->TransformSignal().Connect(mTransformChangedExternallySlot);
        mDriverMoved = true;
      }
    }
    break;
  }
  case 1:
  case 2:
    TryCacheInitialTransformFromInitialTransformDriverOverride(mgr);
    mLast = mgr.DisplayManager()->GetCurrentCameraTransform(mgr);
    ConnectUpdate(other, GetEntityGOC()->GetArea()->AfterUpdateDisplayManager(),
                  mAfterUpdateDisplayManagerObjectFollowCameraSlot,
                  &CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowCamera,
                  &CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowCameraAdapter);
    break;
  case 3:
  case 5:
    mJoint = GetJointSegId(mgr, Properties< SLdrObjectFollow >().x18_);
    if (mJoint == -1) {
      break;
    }
    if (!TryCacheInitialTransformFromInitialTransformDriverOverride(mgr)) {
      mInitialBase = GetJointBaseTransform(mgr, mJoint);
      mInitial = GetJointTransform(mgr, mJoint);
      if (const CEntityGOC* const orientation = GetOverrideDriverOrientationEntity(mgr)) {
        mInitialBase.SetRotation(orientation->GetAreaTransform());
        mInitial.SetRotation(orientation->Placement().mTransform);
      }
      mInitialBaseInverse = mInitialBase.GetInverse();
      mInitialInverse = mInitial.GetInverse();
    }
    mLast = GetJointTransform(mgr, mJoint);
    ApplyOverrideOrientation(mgr, mLast);
    if (DoesDriverHaveDynamicPhysics(mgr)) {
      ConnectUpdate(other, GetEntityGOC()->GetArea()->AfterPhysics(), mObjectFollowJointCallbackSlot1,
                    &CObjectFollowGOC::ObjectFollowJointCallback, &CObjectFollowGOC::ObjectFollowJointCallbackAdapter);
    } else {
      ConnectUpdate(other, GetEntityGOC()->GetArea()->AfterThink(), mObjectFollowJointCallbackSlot2,
                    &CObjectFollowGOC::ObjectFollowJointCallback, &CObjectFollowGOC::ObjectFollowJointCallbackAdapter);
    }
    break;
  case 6:
    TryCacheInitialTransformFromInitialTransformDriverOverride(mgr);
    mLast = CAudioManager::GetListenerTransform();
    ConnectUpdate(other, GetEntityGOC()->GetArea()->AfterUpdateDisplayManager(),
                  mAfterUpdateDisplayManagerObjectFollowCameraSlot,
                  &CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowAudioListener,
                  &CObjectFollowGOC::AfterUpdateDisplayManagerObjectFollowAudioListenerAdapter);
    break;
  }
  for (int i = 0; i < GetLinks().size(); ++i) {
    const SScriptLink& link = GetLinks()[i];
    if (link.mLink != skSL_Driven) {
      continue;
    }
    if (!link.mResolve) {
      mFollowGenerated = true;
      mEntitiesGeneratedSlot = GetEntityGOC()->GetArea()->ConnectEntitiesGeneratedCallback(
          CGameArea::TEntitiesGeneratedCallback(this, &CObjectFollowGOC::EntitiesGeneratedCallback));
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(link.mTarget);
    while (ids.HasNext()) {
      const TUniqueId id = ids.GetNext();
      const CEntityGOC* const entity = NGOCUtils::RepresentativeEntity(id, mgr);
      if (entity == nullptr) {
        continue;
      }
      const TUniqueId pickupId = entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPickup);
      if (kInvalidUniqueId == pickupId) {
        continue;
      }
      if (CPickupGOC* const pickup = CPickupGOC::CastToPtr(mgr.ObjectManager().ComponentById(pickupId))) {
        rstl::single_ptr< ISlot > slot = pickup->AddStartedMovementSignal(
            TFunctorR< void, const TUniqueId& >(this, &CObjectFollowGOC::StopDrivingEntity));
        rstl::make_room(mPickupSlots);
        mPickupSlots.push_back(rstl::pair< TUniqueId, rstl::single_ptr< ISlot > >(id, rstl::move(slot)));
      }
    }
  }
}

void CObjectFollowGOC::GatherVolumes(CStateManager& mgr) {
  FindLinkedObjects(mgr.GetObjectManager(), skSL_Volume, mVolumes);
  if (mShapesGiven) {
    return;
  }
  mShapes.clear();
  mShapes.reserve(Properties< SLdrObjectFollow >().x40_.size());
  for (const auto& data : Properties< SLdrObjectFollow >().x40_) {
    rstl::auto_ptr< IPrimitiveShapeData > shape = IPrimitiveShapeData::BuildFromScriptData(data);
    mShapes.push_back(shape.owns() ? rstl::ncrc_ptr< IPrimitiveShapeData >(shape.release())
                                   : rstl::ncrc_ptr< IPrimitiveShapeData >());
  }
}

void CObjectFollowGOC::MovePathControlObject(CStateManager& mgr, CPathControlGOC& path, const CTransform4f& xf) {
  const CVector3f origin = path.GetSpline().GetOriginalOffset();
  CVector3f offset(0.f, 0.f, 0.f);
  switch (int(Properties< SLdrObjectFollow >().mObjectFollowInitialOffsetSpace)) {
  case 1:
    offset = mInitial.Rotate(Properties< SLdrObjectFollow >().x8_);
    break;
  case 2:
    offset = Properties< SLdrObjectFollow >().x8_;
    break;
  case 3:
    offset = origin - mInitial.GetColumn(3);
    break;
  case 4:
    offset = origin - mInitialBase.GetColumn(3);
    break;
  }
  CTransform4f result = IdentityTransform();
  switch (int(Properties< SLdrObjectFollow >().mObjectFollowRelativeTranslation)) {
  case 0:
    result.SetTranslation(offset);
    break;
  case 1:
    result.SetTranslation(xf.GetColumn(3) + offset - origin);
    break;
  case 2:
    result.SetTranslation(xf * mInitial.TransposeRotate(offset) - origin);
    break;
  case 3:
    result.SetTranslation(xf * mLast.TransposeRotate(path.GetSpline().GetOffset() - mLast.GetColumn(3)) - origin);
    break;
  }
  const CEulerAngles angles = EulerFromDegrees(Properties< SLdrObjectFollow >().x30_);
  const bool turned = !small_enough(angles, 0.005f);
  const SLdrObjectFollow& properties = Properties< SLdrObjectFollow >();
  if ((turned || int(properties.mObjectFollowOrientation) != 0) && int(properties.mObjectFollowApplyOrientation) != 0) {
    CTransform4f rotation = IdentityTransform();
    switch (int(properties.mObjectFollowOrientation)) {
    case 0:
      rotation = CEulerAngles::ToTransform4f(angles, CVector3f::skZeroVector);
      break;
    case 1:
      rotation = xf * mInitialBaseInverse;
      break;
    case 2:
      rotation = xf * mInitialInverse;
      break;
    case 3:
    case 5:
      rotation = xf * CEulerAngles::ToTransform4f(angles, CVector3f::skZeroVector);
      break;
    case 4:
      rotation = CEulerAngles::ToTransform4f(angles, CVector3f::skZeroVector) * xf;
      break;
    }
    rotation.SetTranslation(CVector3f(0.f, 0.f, 0.f));
    KeepAxis(rotation, Properties< SLdrObjectFollow >().mObjectFollowOrientationAxis);
    result = result * CTransform4f::Translate(origin) * rotation * CTransform4f::Translate(-origin);
  }
  if (int(Properties< SLdrObjectFollow >().mObjectFollowApplyOrientation) == 0) {
    result.SetRotation(CTransform4f::skIdentity);
  }
  NTouchableUtils::ConstrainTransformToVolumes(mgr.GetObjectManager(), *GetEntityGOC(), mVolumes, mShapes, result);
  path.SetSplineTransform(mgr, result);
}

CObjectFollowGOC::CMoverVisitor::CMoverVisitor(CObjectFollowGOC& follow, const CTransform4f& xf)
: mFollow(follow)
, mTransform(xf)
, mMoved(false) {}

void CObjectFollowGOC::CMoverVisitor::Visit(CStateManager& mgr, CGameObjectComponent& component) {
  if (CPathControlGOC* const path = CPathControlGOC::CastToPtr(component)) {
    mMoved = true;
    mFollow.MovePathControlObject(mgr, *path, mTransform);
  }
}

CObjectFollowGOC::CSetDriverVisitor::CSetDriverVisitor(TUniqueId driver, TUniqueId orientation)
: mDriver(driver)
, mOrientation(orientation) {}

void CObjectFollowGOC::CSetDriverVisitor::Visit(CStateManager& mgr, CGameObjectComponent& component) {
  static_cast< CDrivableGOC& >(component).SetDriver(mDriver, mOrientation);
}

bool CObjectFollowGOC::HasPotentialDrivenObjects() const {
  return HasLink(skSL_Driven) || !mDynamicFollowers.empty();
}

bool CObjectFollowGOC::HasDrivenObjects(const CStateManager& mgr) const {
  return HasLinkedObject(mgr.GetObjectManager(), skSL_Driven) || !mDynamicFollowers.empty();
}

// With an object given as its driver, the camera and the listener don't count.
ELdrObjectFollowType CObjectFollowGOC::GetObjectFollowType() const {
  const ELdrObjectFollowType type = Properties< SLdrObjectFollow >().mObjectFollowType;
  if (mDynamicDriver != kInvalidUniqueId) {
    switch (int(type)) {
    case 1:
    case 2:
    case 6:
      return ELdrObjectFollowType(0);
    }
  }
  return type;
}

int CObjectFollowGOC::GetJointSegId(const CStateManager& mgr, const rstl::string& name) const {
  if (const CEntityGOC* const driver = GetDriverEntity(mgr, kRP_Yes)) {
    if (const CChar* const character = NEntityUtils::GetCharacterFromEntity(mgr, *driver)) {
      return character->GetNodeId(name, NAnim::kAS_Any);
    }
  }
  return -1;
}

bool CObjectFollowGOC::TryCacheInitialTransformFromInitialTransformDriverOverride(CStateManager& mgr) {
  TUniqueId id = FindLinkedObject(mgr.GetObjectManager(), skSL_InitialTransformDriver);
  if (mDynamicDriver != kInvalidUniqueId) {
    id = mDynamicDriver;
  }
  if (const CEntityGOC* const entity = CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
    CacheInitialTransform(entity->GetAreaTransform(), entity->Placement().mTransform);
    return true;
  }
  return false;
}

CTransform4f CObjectFollowGOC::GetJointBaseTransform(const CStateManager& mgr, int joint) const {
  if (const CEntityGOC* const driver = GetDriverEntity(mgr, kRP_Yes)) {
    if (const CChar* const character = NEntityUtils::GetCharacterFromEntity(mgr, *driver)) {
      CTransform4f pose = IdentityTransform();
      if (character->GetLocalBindPoseTransform(&pose, joint)) {
        const CTransform4f& xf = driver->GetAreaTransform();
        const CVector3f& scale = driver->GetAreaScale();
        const CVector3f x = xf.GetColumn(0) * scale.GetX();
        const CVector3f y = xf.GetColumn(1) * scale.GetY();
        const CVector3f z = xf.GetColumn(2) * scale.GetZ();
        const CTransform4f scaled(x.GetX(), y.GetX(), z.GetX(), xf.Get(0, 3), x.GetY(), y.GetY(), z.GetY(),
                                  xf.Get(1, 3), x.GetZ(), y.GetZ(), z.GetZ(), xf.Get(2, 3));
        return (scaled * pose).AsOrthonormalized();
      }
    }
  }
  return IdentityTransform();
}

CTransform4f CObjectFollowGOC::GetJointTransform(CStateManager& mgr, int joint) const {
  if (const CEntityGOC* const driver = GetDriverEntity(mgr, kRP_Yes)) {
    if (CChar* const character = NEntityUtils::CharacterFromEntity(mgr, *driver)) {
      character->BuildPose();
      return character->GetTransform(joint).AsOrthonormalized();
    }
  }
  return IdentityTransform();
}

const CEntityGOC* CObjectFollowGOC::GetOverrideDriverOrientationEntity(const CStateManager& mgr) const {
  return EntityOf(mgr.GetObjectManager().GetComponentById(FindPreferred(*this, mgr, skSL_DriverOrientation)));
}

CEntityGOC* CObjectFollowGOC::OverrideDriverOrientationEntity(CStateManager& mgr) const {
  return EntityOf(mgr.GetObjectManager().GetComponentById(FindPreferred(*this, mgr, skSL_DriverOrientation)));
}

bool CObjectFollowGOC::DoesDriverHaveDynamicPhysics(const CStateManager& mgr) const {
  if (const CEntityGOC* const driver = GetDriverEntity(mgr, kRP_Yes)) {
    return CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(
               driver->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skDynamicActorCollision))) != nullptr;
  }
  return false;
}

void CObjectFollowGOC::ConnectAfterUpdateCallback(NObjectFollow::TMovedSignal::slot& slot) {
  mAfterUpdateSignal.Connect(slot);
}

TUniqueId CObjectFollowGOC::GetDriverId(const CStateManager& mgr) const {
  return FindPreferred(*this, mgr, skSL_Driver, mDynamicDriver);
}

const CEntityGOC* CObjectFollowGOC::GetDriverEntity(const CStateManager& mgr, const EResolveProxyType& resolve) const {
  const ELdrObjectFollowType type = GetObjectFollowType();
  if (int(type) == 4 || int(type) == 5) {
    return mgr.GameData()->GetPlayer();
  }
  const TUniqueId id = GetDriverId(mgr);
  if (resolve == kRP_No) {
    return EntityOf(mgr.GetObjectManager().GetComponentById(id));
  }
  return NGOCUtils::GetRepresentativeEntity(id, mgr);
}

CEntityGOC* CObjectFollowGOC::DriverEntity(CStateManager& mgr) const {
  return const_cast< CEntityGOC* >(GetDriverEntity(mgr, kRP_Yes));
}

void CObjectFollowGOC::EntitiesGeneratedCallback(CStateManager& mgr, const TGeneratedIds& ids) {
  if (!mFollowGenerated) {
    return;
  }
  const CEntityGOC* const driver = GetDriverEntity(mgr, kRP_Yes);
  if (driver == nullptr) {
    return;
  }
  CTransform4f xf = driver->Placement().mTransform;
  ApplyDriverOrientation(mgr, xf);
  rstl::vector< TUniqueId > only;
  only.reserve(ids.size());
  only.insert_into(only.end(), ids.size(), ids.begin());
  DoFollowTransform(mgr, xf, only);
  mLast = xf;
}

void CObjectFollowGOC::StopDrivingEntity(const TUniqueId& id) {
  if (kInvalidUniqueId == id) {
    return;
  }
  for (auto it = mPickupSlots.begin(); it != mPickupSlots.end(); ++it) {
    if (it->first == id) {
      rstl::erase_unordered(mPickupSlots, it);
      break;
    }
  }
  SScriptLinkList& links = LinkListOwnedCopy();
  for (auto it = links.begin(); it != links.end(); ++it) {
    if (it->mTarget.mUniqueId == id) {
      *it = LinkListOwnedCopy().back();
      LinkListOwnedCopy().pop_back();
      break;
    }
  }
}

CTransform4f CObjectFollowGOC::GetTransformFromMovementDirection(const CTransform4f& xf) const {
  CTransform4f result = mLast;
  CVector3f direction = xf.GetColumn(3) - mLast.GetColumn(3);
  CVector3f up = mLast.GetColumn(1);
  switch (int(Properties< SLdrObjectFollow >().mObjectFollowMovementDirectionPlaneConstraint)) {
  case 1:
    direction.SetZ(0.f);
    up = CVector3f::skForwardVector;
    break;
  case 2:
    direction.SetY(0.f);
    up = CVector3f::skUpVector;
    break;
  case 3:
    direction.SetX(-0.f);
    up = CVector3f::skRightVector;
    break;
  }
  if (!direction.IsNormalizable()) {
    direction = mLastDirection.IsNormalizable() ? mLastDirection : mLast.GetColumn(2);
  }
  const CVector3f position = xf.GetColumn(3);
  result = CTransform4f::LookAt(position, position + direction, up, 1.9073486e-06f);
  return result;
}

void CObjectFollowGOC::DoFollowTransform(CStateManager& mgr, const CTransform4f& xf,
                                         rstl::optional_object< rstl::vector< TUniqueId > > only) {
  const TUniqueId driver = GetDriverId(mgr);
  const TUniqueId orientation = FindPreferred(*this, mgr, skSL_DriverOrientation);
  CSetDriverVisitor setDriver(driver, orientation);
  for (auto it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (it->mLink != skSL_Driven) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->mTarget);
    while (ids.HasNext()) {
      const TUniqueId id = ids.GetNext();
      if (only.valid() && rstl::find(only->begin(), only->end(), id) == only->end()) {
        continue;
      }
      if (CEntityGOC* const entity = NGOCUtils::RepresentativeEntity(id, mgr)) {
        if (entity->HasAnyFlag(0x400)) {
          entity->VisitComponentsByInterfaceType(mgr, skDrivable, setDriver);
        }
        if (entity->HasAnyFlag(0x40)) {
          CMoverVisitor mover(*this, xf);
          entity->VisitComponentsByInterfaceType(mgr, skPathControl, mover);
        } else {
          MoveScriptObject(mgr, *entity, xf);
        }
      }
    }
  }
  for (auto it = mDynamicFollowers.begin(); it != mDynamicFollowers.end(); ++it) {
    if (CEntityGOC* const entity = NGOCUtils::RepresentativeEntity(*it, mgr)) {
      MoveScriptObject(mgr, *entity, xf);
    }
  }
}

inline bool CObjectFollowGOC::IsDynamicFollower(TUniqueId id) const {
  return rstl::find(mDynamicFollowers.begin(), mDynamicFollowers.end(), id) != mDynamicFollowers.end();
}

void CObjectFollowGOC::AddDynamicFollower(CStateManager& mgr, TUniqueId id) {
  if (kInvalidUniqueId == id || IsDynamicFollower(id)) {
    return;
  }
  if (mDynamicFollowers.size() == mDynamicFollowers.capacity()) {
    mDynamicFollowers.reserve(mDynamicFollowers.size() + 1);
  }
  mDynamicFollowers.push_back(id);
  DynamicDriverOrFollowerChange(mgr);
}

void CObjectFollowGOC::RemoveDynamicFollower(CStateManager& mgr, TUniqueId id) {
  const auto it = rstl::find(mDynamicFollowers.begin(), mDynamicFollowers.end(), id);
  if (it != mDynamicFollowers.end()) {
    rstl::erase_unordered(mDynamicFollowers, it);
    DynamicDriverOrFollowerChange(mgr);
  }
}

void CObjectFollowGOC::SetDynamicDriverById(CStateManager& mgr, TUniqueId id) {
  if (mDynamicDriver == id) {
    return;
  }
  mDynamicDriver = id;
  DynamicDriverOrFollowerChange(mgr);
}

void CObjectFollowGOC::MoveScriptObject(const CStateManager& mgr, CEntityGOC& entity, const CTransform4f& xf) {
  CVector3f offset(0.f, 0.f, 0.f);
  switch (int(Properties< SLdrObjectFollow >().mObjectFollowInitialOffsetSpace)) {
  case 1:
    offset = mInitial.Rotate(Properties< SLdrObjectFollow >().x8_);
    break;
  case 2:
    offset = Properties< SLdrObjectFollow >().x8_;
    break;
  case 3:
    offset = entity.GetAreaTransform().GetColumn(3) - mInitial.GetColumn(3);
    break;
  case 4:
    offset = entity.GetAreaTransform().GetColumn(3) - mInitialBase.GetColumn(3);
    break;
  }
  CTransform4f result = entity.Placement().mTransform;
  switch (int(Properties< SLdrObjectFollow >().mObjectFollowRelativeTranslation)) {
  case 0:
    result.SetTranslation(entity.GetAreaTransform().GetColumn(3) + offset);
    break;
  case 1:
    result.SetTranslation(xf.GetColumn(3) + offset);
    break;
  case 2:
    result.SetTranslation(xf * mInitial.TransposeRotate(offset));
    break;
  case 3:
    result.SetTranslation(xf * mLast.TransposeRotate(entity.Placement().mTranslation - mLast.GetColumn(3)));
    break;
  }
  const CEulerAngles angles = EulerFromDegrees(Properties< SLdrObjectFollow >().x30_);
  const bool turned = !small_enough(angles, 0.005f);
  const SLdrObjectFollow& properties = Properties< SLdrObjectFollow >();
  if ((turned || int(properties.mObjectFollowOrientation) != 0 ||
       int(properties.mObjectFollowRelativeOrientationType) != 0) &&
      int(properties.mObjectFollowApplyOrientation) != 0) {
    switch (int(properties.mObjectFollowOrientation)) {
    case 0:
      result.SetRotation(CEulerAngles::ToTransform4f(angles, CVector3f::skZeroVector));
      break;
    case 1:
      result.SetRotation(xf * mInitialBaseInverse * entity.GetAreaTransform());
      break;
    case 2:
      result.SetRotation(xf * mInitialInverse * entity.GetAreaTransform());
      break;
    case 3:
    case 5:
      result.SetRotation(xf * CEulerAngles::ToTransform4f(angles, CVector3f::skZeroVector));
      break;
    case 4:
      result.SetRotation(CEulerAngles::ToTransform4f(angles, CVector3f::skZeroVector) * xf);
      break;
    }
    if (int(Properties< SLdrObjectFollow >().mObjectFollowRelativeOrientationType) == 1) {
      const CTransform4f moved = xf * mLast.GetInverse();
      result.SetRotation(entity.Placement().mTransform * moved);
    }
    KeepAxis(result, Properties< SLdrObjectFollow >().mObjectFollowOrientationAxis);
  }
  switch (int(Properties< SLdrObjectFollow >().mObjectFollowApplyOrientation)) {
  case 0:
    result.SetRotation(entity.Placement().mTransform.GetRotation());
    break;
  case 2: {
    const CTransform4f rotation = result.GetRotation();
    result.SetRotation(rotation * entity.Placement().mTransform.GetRotation());
    break;
  }
  }
  if (Properties< SLdrObjectFollow >().x8a_) {
    result = UnwindPathAsTransformationOffset(mgr, result, entity.GetAreaTransform());
  }
  NTouchableUtils::ConstrainTransformToVolumes(mgr.GetObjectManager(), *GetEntityGOC(), mVolumes, mShapes, result);
  entity.SetTransform(result);
}

static inline CQuaternion RotationOfWaypoint(const CStateManager& mgr, const CWaypointGOC& waypoint) {
  return CQuaternion::FromMatrix(waypoint.GetTransform(mgr.GetObjectManager()).GetRotation());
}

static inline const CWaypointGOC* WaypointById(const CStateManager& mgr, TUniqueId id) {
  return CWaypointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
}

// Where the object would be if the path were laid out straight ahead of it.
CTransform4f CObjectFollowGOC::UnwindPathAsTransformationOffset(const CStateManager& mgr, const CTransform4f& xf,
                                                                const CTransform4f& base) {
  const CPathControlGOC* const path = GetTransformUnwindingPathControl(mgr);
  if (path == nullptr) {
    return xf;
  }
  const CMotionSpline& spline = path->GetSpline();
  const float length = spline.ValidateLength(mUnwindingPhase * spline.GetLength());
  const CVector3f start = spline.GetOffset();
  const CVector3f point = spline.GetInterpolatedSplinePointByLength(length);
  const uint knot = spline.GetKnotIndexByLength(length);
  uint next = knot + 1;
  if (next >= spline.GetKnotCount()) {
    next = spline.IsClosed() ? 0 : knot;
  }
  const CQuaternion from = RotationOfWaypoint(mgr, *WaypointById(mgr, path->GetWaypointIds()[knot]));
  CQuaternion rotation = CQuaternion(1.f, 0.f, 0.f, 0.f);
  if (knot == next) {
    rotation = from;
  } else {
    const CQuaternion to = RotationOfWaypoint(mgr, *WaypointById(mgr, path->GetWaypointIds()[next]));
    const float before = spline.GetKnotLength(knot);
    const float between = spline.GetKnotLength(next) - before;
    if (between != 0.f) {
      rotation = CQuaternion::Slerp(from, to, CMath::Clamp(0.f, (length - before) / between, 1.f));
    } else {
      rotation = from;
    }
  }
  CQuaternion first(1.f, 0.f, 0.f, 0.f);
  const TUniqueId firstId = path->GetWaypointIds().empty() ? kInvalidUniqueId : path->GetWaypointIds()[0];
  if (const CWaypointGOC* const waypoint = WaypointById(mgr, firstId)) {
    first = RotationOfWaypoint(mgr, *waypoint);
  }
  const CQuaternion turned = CQuaternion::Multiply(rotation, Conjugate(first));
  CTransform4f result = xf;
  const CVector3f position = xf.GetColumn(3);
  result.SetRotation(base);
  result.SetTranslation(result.GetColumn(3) - position - (point - start));
  result = Conjugate(turned).BuildTransform4f(CVector3f::skZeroVector, CVector3f(1.f, 1.f, 1.f)) * result;
  result.SetTranslation(position + result.GetColumn(3));
  return result;
}

const CPathControlGOC* CObjectFollowGOC::GetTransformUnwindingPathControl(const CStateManager& mgr) {
  const TUniqueId linked =
      FindOneLinkedObject_if(mgr.GetObjectManager(), skSL_UnwindingPath, NEntityUtils::CIsActiveEntityPredicate());
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(linked);
  if (const CEntityGOC* const entity = EntityOf(component)) {
    const TUniqueId id = entity->GetFirstComponentByComponentType(EGOComponentType(-0xfdbf2dd));
    if (kInvalidUniqueId != id) {
      return static_cast< const CPathControlGOC* >(const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id));
    }
  }
  return nullptr;
}

void CObjectFollowGOC::SetPrimitiveShapeList(const TPrimitiveShapeList& shapes) {
  mShapes = shapes;
  mShapesGiven = true;
}

void CObjectFollowGOC::SetUnwindingPhase(float phase) {
  mUnwindingPhase = phase;
}

COMPONENT_CONSTRUCT(CObjectFollowGOC)
COMPONENT_SIZE(CObjectFollowGOC)
