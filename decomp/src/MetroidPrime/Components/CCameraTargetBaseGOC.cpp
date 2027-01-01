#include "MetroidPrime/Components/CCameraTargetBaseGOC.hpp"

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "rstl/vector.hpp"

static const EComponentInterfaceType kMountRiderInterface = EComponentInterfaceType(0x5453c979);
static const EComponentInterfaceType kPhysicsInterface = EComponentInterfaceType(0xfbbdacd);
static const EComponentInterfaceType kTouchableInterface = EComponentInterfaceType(0x3f069be4);
static const EComponentInterfaceType kCameraTargetInterface = EComponentInterfaceType(0x7aa90231);

CCameraTargetBaseGOC::CCameraTargetBaseGOC(SGOComponentInfo& info)
: ICameraTargetGOC(info)
, mMotion(CTransform4f::skIdentity)
, mMountRiderId(kInvalidUniqueId)
, mMasterId(kInvalidUniqueId)
, mPhysicsId(kInvalidUniqueId)
, mReferences(1)
, mBoundsPadding(CVector3f::skZeroVector)
, x270_(false)
, mBreakoutOfFreelook(false)
, x272_(false) {}

CCameraTargetBaseGOC::~CCameraTargetBaseGOC() {}

void CCameraTargetBaseGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const CEntityGOC* entity = EntityGOC();
  mMountRiderId =
      entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), kMountRiderInterface);
  mPhysicsId = entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), kPhysicsInterface);
  UpdateCameraBounds(mgr);

  rstl::vector< TUniqueId > touchables;
  EntityGOC()->GetAllComponentsByInterfaceType(mgr.GetObjectManager(), kTouchableInterface,
                                               touchables);
  if (touchables.size() == 1) {
    CGameObjectComponent* component = mgr.ObjectManager().ComponentById(touchables[0]);
    if (component != nullptr && component->GetInterfaceType() == kTouchableInterface) {
      static_cast< ITouchableGOC* >(component)->SelfTouchTags().TrySetBitValue(
          mgr.TouchManager()->WatchedTag(), true);
    }
  }

  if (IsReallyActive()) {
    CCameraManager* cameras = mgr.DisplayManager()->CameraManager();
    mMotion = NCameraTarget::CTargetMotion(GetTransform(mgr));
    cameras->AddCameraTarget(GetUniqueId());
  }
}

// The bounds move with the target. With a padding they stay where they are while the target is
// within it, but on the ground their floor is always the target's.
void CCameraTargetBaseGOC::UpdateCameraBounds(const CStateManager& mgr) {
  const rstl::optional_object< CAABox > local = GetLocalSpaceBounds_Internal(mgr);
  if (!local.valid()) {
    mBounds.clear();
    return;
  }
  const CAABox box = local->GetTranslatedAABox(GetTransform(mgr).GetTranslation());
  if (mBoundsPadding.GetX() != 0.f || mBoundsPadding.GetY() != 0.f ||
      mBoundsPadding.GetZ() != 0.f) {
    if (!mBounds.valid()) {
      mBounds = box.MakePaddedAABox(mBoundsPadding * 0.5f);
    }
    const CVector3f& boxMin = box.GetMinPoint();
    const CVector3f& boxMax = box.GetMaxPoint();
    const float sizeX = boxMax.GetX() - boxMin.GetX() + mBoundsPadding.GetX();
    const float sizeY = boxMax.GetY() - boxMin.GetY() + mBoundsPadding.GetY();
    const float sizeZ = boxMax.GetZ() - boxMin.GetZ() + mBoundsPadding.GetZ();
    CVector3f min = mBounds->GetMinPoint();
    CVector3f max = mBounds->GetMaxPoint();
    if (min.GetX() > boxMin.GetX()) {
      min.SetX(boxMin.GetX());
      max.SetX(boxMin.GetX() + sizeX);
    } else if (max.GetX() < boxMax.GetX()) {
      max.SetX(boxMax.GetX());
      min.SetX(boxMax.GetX() - sizeX);
    }
    if (min.GetY() > boxMin.GetY()) {
      min.SetY(boxMin.GetY());
      max.SetY(boxMin.GetY() + sizeY);
    } else if (max.GetY() < boxMax.GetY()) {
      max.SetY(boxMax.GetY());
      min.SetY(boxMax.GetY() - sizeY);
    }
    if (min.GetZ() > boxMin.GetZ()) {
      min.SetZ(boxMin.GetZ());
      max.SetZ(boxMin.GetZ() + sizeZ);
    } else if (max.GetZ() < boxMax.GetZ()) {
      max.SetZ(boxMax.GetZ());
      min.SetZ(boxMax.GetZ() - sizeZ);
    }
    const NCameraTarget::CTargetMotion& motion = GetTargetMotion();
    if (motion.IsOnGround() &&
        motion.GetDisplacement(NCameraTarget::kIPM_No).GetY() >= 0.f) {
      min.SetY(boxMin.GetY());
      max.SetY(sizeY + boxMin.GetY());
    }
    mBounds = CAABox(min, max);
  } else {
    mBounds = box;
  }
}

void CCameraTargetBaseGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCameraTargetBaseGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraManager* cameras = mgr.DisplayManager()->CameraManager();
  if (IsReallyActive()) {
    if (!cameras->IsActiveCameraTarget(GetUniqueId())) {
      Reset(mgr);
      cameras->AddCameraTarget(GetUniqueId());
    }
  } else {
    cameras->RemoveCameraTarget(GetUniqueId());
  }
}

void CCameraTargetBaseGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.DisplayManager()->CameraManager()->RemoveCameraTarget(GetUniqueId());
}

void CCameraTargetBaseGOC::Reset(const CStateManager& mgr) {
  mMotion = NCameraTarget::CTargetMotion(GetTransform(mgr));
  UpdateMaster(mgr);
  mBounds.clear();
  UpdateCameraBounds(mgr);
  x270_ = false;
  mBreakoutOfFreelook = false;
}

void CCameraTargetBaseGOC::UpdateMaster(const CStateManager& mgr) {
  mMasterId = GetMasterCameraTargetId_Internal(mgr);
}

void CCameraTargetBaseGOC::Update(const CStateManager& mgr, float dt) {
  mMotion.Update(*this, mgr, dt);
  UpdateMaster(mgr);
  UpdateCameraBounds(mgr);
}

bool CCameraTargetBaseGOC::ShouldResetPreviousPosition() const { return false; }

bool CCameraTargetBaseGOC::WasMovementInputDriven(const CStateManager& mgr) const { return true; }

CVector3f CCameraTargetBaseGOC::GetLookAtPosition(const CStateManager& mgr,
                                                  const CGameCamera& camera) const {
  return GetLookAtPositionWithFlags(mgr, TLookAtPositionFlags());
}

CVector3f CCameraTargetBaseGOC::GetLookAtPositionWithFlags(const CStateManager& mgr,
                                                           TLookAtPositionFlags flags) const {
  CVector3f position = GetTransform(mgr).GetTranslation();
  if (flags.Has(kLAPF_EntityOrigin)) {
    position = EntityGOC()->Placement().mTranslation;
  }
  if (flags.Has(kLAPF_OnGround)) {
    position.SetY(GetTargetMotion().GetGroundHeight());
  }
  return position;
}

rstl::optional_object< CVector3f >
CCameraTargetBaseGOC::GetOrbitLookAtPosition(const CStateManager& mgr) const {
  return rstl::optional_object< CVector3f >();
}

const CTransform4f& CCameraTargetBaseGOC::GetTransform(const CStateManager& mgr) const {
  return EntityGOC()->Placement().mTransform;
}

rstl::optional_object< CAABox > CCameraTargetBaseGOC::GetBounds(const CStateManager& mgr) const {
  rstl::optional_object< CAABox > bounds;
  if (const ICameraTargetGOC* master = GetMasterCameraTargetGOC(mgr)) {
    bounds = master->GetBounds(mgr);
  } else {
    bounds = mBounds;
  }
  return bounds;
}

rstl::optional_object< CAABox >
CCameraTargetBaseGOC::GetLocalSpaceBounds(const CStateManager& mgr) const {
  if (mBounds.valid()) {
    return mBounds->GetTranslatedAABox(-GetTransform(mgr).GetTranslation());
  }
  return rstl::optional_object< CAABox >();
}

rstl::optional_object< CAABox >
CCameraTargetBaseGOC::GetLocalSpaceBounds_Internal(const CStateManager& mgr) const {
  const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(*EntityGOC(), mgr);
  if (bounds.valid()) {
    return bounds->GetTranslatedAABox(-EntityGOC()->Placement().mTranslation);
  }
  return rstl::optional_object< CAABox >();
}

TUniqueId
CCameraTargetBaseGOC::GetMasterCameraTargetId_Internal(const CStateManager& mgr) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CAnimationMountRiderGOC* rider =
      CAnimationMountRiderGOC::CastToConstPtr(objects.GetComponentById(mMountRiderId));
  if (rider != nullptr) {
    const CGameObjectComponent* mount = objects.GetComponentById(rider->GetMountId());
    if (mount != nullptr && mount->EntityGOC() != nullptr) {
      return mount->EntityGOC()->GetFirstComponentByInterfaceType(objects, kCameraTargetInterface);
    }
  }
  return kInvalidUniqueId;
}

const NCameraTarget::CTargetMotion& CCameraTargetBaseGOC::GetTargetMotion() const {
  return mMotion;
}

const IPhysicsGOC* CCameraTargetBaseGOC::GetPhysicsGOC(const CStateManager& mgr) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(mPhysicsId);
  if (component != nullptr && component->GetInterfaceType() != kPhysicsInterface) {
    return nullptr;
  }
  return static_cast< const IPhysicsGOC* >(component);
}

const ICameraTargetGOC*
CCameraTargetBaseGOC::GetMasterCameraTargetGOC(const CStateManager& mgr) const {
  return CastInterface(mgr.GetObjectManager().GetComponentById(mMasterId));
}

CVector3f CCameraTargetBaseGOC::GetSurfaceNormal(const CStateManager& mgr) const {
  if (const ICameraTargetGOC* master = GetMasterCameraTargetGOC(mgr)) {
    return master->GetSurfaceNormal(mgr);
  }
  return GetTransform(mgr).GetColumn(1);
}

ICameraTargetGOC::ETargetPriority
CCameraTargetBaseGOC::GetCameraTargetPriority(const CStateManager& mgr,
                                              ETargetPriority priority) const {
  if (const ICameraTargetGOC* master = GetMasterCameraTargetGOC(mgr)) {
    // The master is framed already.
    switch (master->GetTargetPriority(mgr)) {
    case kTP_Player:
    case kTP_Primary:
    case kTP_None:
      return kTP_None;
    default:
      break;
    }
  }
  return priority;
}

bool CCameraTargetBaseGOC::ShouldBreakoutOfFreelook(const CStateManager& mgr) const {
  if (const ICameraTargetGOC* master = GetMasterCameraTargetGOC(mgr)) {
    return master->ShouldBreakoutOfFreelook(mgr);
  }
  return mBreakoutOfFreelook;
}

bool CCameraTargetBaseGOC::IsConsideredOnGround(const CStateManager& mgr, float& height) const {
  const CDynamicActorCollisionGOC* collision =
      CDynamicActorCollisionGOC::CastToConstPtr(GetPhysicsGOC(mgr));
  if (collision != nullptr && collision->IsReallyActive() && collision->GetFramesInAir() != 0) {
    return false;
  }
  height = EntityGOC()->Placement().mTranslation.GetY();
  return true;
}

CVector3f CCameraTargetBaseGOC::GetDesiredCameraHeading(const CStateManager& mgr) const {
  return GetTransform(mgr).GetColumn(2);
}

CVector3f CCameraTargetBaseGOC::GetDesiredLookAheadDirection(
    const CStateManager& mgr, NCameraTarget::EIncludePlatformMotion platform,
    NCameraTarget::EIncludeVerticalMovement vertical) const {
  const NCameraTarget::CTargetMotion& motion = GetTargetMotion();
  return vertical == NCameraTarget::kIVM_No ? motion.GetLastLateralDirection(platform)
                                            : motion.GetLastDirection(platform);
}

void CCameraTargetBaseGOC::AddReference() { ++mReferences; }

void CCameraTargetBaseGOC::RemoveReference(CStateManager& mgr) {
  if (--mReferences == 0) {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  }
}

bool CCameraTargetBaseGOC::HasReferences() const { return mReferences != 0; }
