#include "MetroidPrime/Cameras/CGameCamera.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CTouchGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTouch.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "libm.h"

const float CGameCamera::skParallelCosine = 1.f;


// What a camera touches: whatever looks for cameras.
static inline rstl::auto_ptr< const SGOComponentProperties > MakeTouchProperties(const CStateManager& mgr) {
  SLdrTouch properties;
  properties.mCommonTouchData.x0_ = mgr.TouchManager()->GetDefaultFilters();
  properties.mCommonTouchData.x0_.TrySetBitValue(mgr.TouchManager()->CameraTag(), true);
  properties.mCommonTouchData.x68_ = mgr.TouchManager()->GetDefaultFilters();
  return rstl::auto_ptr< const SGOComponentProperties >(NEW SLdrTouch(rstl::move(properties)));
}

void CGameCamera::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& loaded) {
  CEntityGOC::EntityLoaded(mgr, loaded);
  if (mgr.TouchManager() != nullptr) {
    rstl::vector< SConnection, SScriptAllocator > connections;
    SScriptLinkList links;
    const CGuid editorId = kInvalidEditorId;
    rstl::auto_ptr< const SGOComponentProperties > properties = MakeTouchProperties(mgr);
    const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
    SGOComponentInfo info(id, editorId, GetAreaAssetId(), SGOComponentInfo::kAOC_Yes, rstl::move(connections),
                          rstl::move(links), rstl::move(properties));
    CTouchGOC* const touch = NEW CTouchGOC(info);
    mgr.ObjectManager().RegisterComponent(*touch);
    AddComponentRequest(mgr, *touch);
    touch->SetBoundingBox(CAABox::skZeroBox);
  }
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->Initialize(mgr, *this);
  }
}

CGameCamera::CGameCamera(SGOComponentInfo& info, const SCameraState& state,
                         const SLdrCameraFlags& flags, TUniqueId cameraHint,
                         const TBehaviors& behaviors,
                         const NCameraInterpolation::SInterpolationData& interpolateTo,
                         const NCameraInterpolation::SInterpolationData& interpolateFrom,
                         NPlayerState::EPlayerIndex player)
: CEntityGOC(info, SGameObjectInfo(state.mTransform, CVector3f::skOneVector))
, mCameraHintId(cameraHint)
, mAudioListenerId(kInvalidUniqueId)
, mAudioListenerMode(kALM_None)
, mBehaviors(behaviors)
, mPlayer(player)
, mFlags(SLdrCameraFlags::MakeCopy(flags))
, mInitialState(state)
, mPreviousState(state)
, mState(state)
, mShouldFinish(false)
, mPaths(NCameraData::kCPT_Count, kInvalidUniqueId)
, mLinkedObjects(1, kInvalidUniqueId)
, mInterpolateTo(interpolateTo)
, mInterpolateFrom(interpolateFrom) {}

CGameCamera::~CGameCamera() {}

TUniqueId CGameCamera::GetDestinationCameraId() const { return kInvalidUniqueId; }

void CGameCamera::ProcessInput(CStateManager& mgr, const CFinalInput& input) {
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->ProcessInput(mgr, input, *this);
  }
}

void CGameCamera::Think(CStateManager& mgr, float dt) {
  if (mState.mNeedsReset || mState.mFinished) {
    return;
  }
  SCameraState next = NCameraState::setup_next_state(mState);
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    if (next.mNeedsReset) {
      break;
    }
    behavior->Update(mgr, dt, *this, next);
  }
  if (next.mNeedsReset) {
    mState.mNeedsReset = true;
    return;
  }
  next.mFinished = next.mFinished || mShouldFinish;
  mShouldFinish = false;
  UpdateCameraState(next);
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->AfterUpdate(mgr, dt, *this);
  }
}

void CGameCamera::UpdateCameraState(const SCameraState& state) {
  mPreviousState = mState;
  mState = state;
  SetTransform(mState.mTransform);
}

void CGameCamera::Reset(CStateManager& mgr) {
  SCameraState state = mInitialState;
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->Reset(mgr, *this, state);
  }
  UpdateCameraState(state);
  mPreviousState = mState;
}

void CGameCamera::ResetFrom(CStateManager& mgr, const CGameCamera& from) {
  SCameraState state = mInitialState;
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->ResetFrom(mgr, from, *this, state);
  }
  UpdateCameraState(state);
  mPreviousState = mState;
}

void CGameCamera::Cleanup(CStateManager& mgr) {
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->Cleanup(mgr, *this);
  }
}

void CGameCamera::TeleportCamera(const CTransform4f& xf) {
  SCameraState state = mState;
  state.mTransform = xf;
  UpdateCameraState(state);
}

void CGameCamera::SetCameraPaths(const NCameraData::TCameraPaths& paths) { mPaths = paths; }

TUniqueId CGameCamera::GetCameraPathId(const CStateManager& mgr,
                                       NCameraData::ECameraPathType type) const {
  if (type < 0 || type >= mPaths.size()) {
    return kInvalidUniqueId;
  }
  if (mPaths[type] == kInvalidUniqueId) {
    return mgr.DisplayManager()->GetCameraManager()->GetCameraPathId(type);
  }
  return mPaths[type];
}

const CPathControlGOC* CGameCamera::GetCameraPath(const CStateManager& mgr,
                                                  NCameraData::ECameraPathType type) const {
  const CPathControlGOC* path = CPathControlGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(GetCameraPathId(mgr, type)));
  if (type == NCameraData::kCPT_Compare && path == nullptr) {
    return GetCameraPath(mgr, NCameraData::kCPT_Position);
  }
  return path;
}

void CGameCamera::SetCameraObjectIds(const NCameraData::TLinkedObjects& objects) {
  mLinkedObjects = objects;
}

TUniqueId CGameCamera::GetCameraObjectId(NCameraData::ECameraLinkedObject object) const {
  if (object < 0 || object >= mLinkedObjects.size()) {
    return kInvalidUniqueId;
  }
  return mLinkedObjects[object];
}

TUniqueId CGameCamera::GetWatchedObjectId() const { return mState.mWatchedObject; }

const ICameraTargetGOC* CGameCamera::GetWatchedObject(const CStateManager& mgr) const {
  return GetWatchedObjectById(mgr, mState.mWatchedObject);
}

const ICameraTargetGOC* CGameCamera::GetWatchedObjectById(const CStateManager& mgr, TUniqueId id) {
  return ICameraTargetGOC::CastInterface(mgr.GetObjectManager().GetComponentById(id));
}

bool CGameCamera::IsWatchedObject(const CStateManager& mgr, TUniqueId id) const {
  if (mState.mWatchedObject == id) {
    return true;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* watched = objects.GetComponentById(mState.mWatchedObject);
  if (watched == nullptr) {
    return false;
  }
  const TUniqueId watchedEntity = watched->GetEntityUniqueId();
  if (watchedEntity == kInvalidUniqueId) {
    return false;
  }
  const CGameObjectComponent* other = objects.GetComponentById(id);
  return watchedEntity == (other != nullptr ? other->GetEntityUniqueId() : kInvalidUniqueId);
}

void CGameCamera::SetVerticalFOV(CAbsAngle fov) { mState.mVerticalFov = fov; }

CAbsAngle CGameCamera::GetVerticalFOV() const { return mState.mVerticalFov; }

float CGameCamera::GetClipNear() const { return mState.mClipNear; }

float CGameCamera::GetClipFar() const { return mState.mClipFar; }

CVector3f CGameCamera::GetDesiredLookAtPosition() const {
  return NCameraState::get_desired_lookat_position(mState);
}

static inline bool IsPrimary(ICameraTargetGOC::ETargetPriority priority) {
  return priority == ICameraTargetGOC::kTP_Player || priority == ICameraTargetGOC::kTP_Primary;
}

const ICameraTargetGOC* CGameCamera::GetFirstPrimaryCameraTarget(const CStateManager& mgr) const {
  const rstl::vector< TUniqueId >& ids =
      mgr.DisplayManager()->GetCameraManager()->GetCameraTargetList();
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (const CCameraHintGOC* hint =
          CCameraHintGOC::CastToConstPtr(objects.GetComponentById(mCameraHintId))) {
    if (const ICameraTargetGOC* target =
            ICameraTargetGOC::CastInterface(objects.GetComponentById(hint->GetTargetId()))) {
      return target;
    }
  }
  for (const TUniqueId& id : ids) {
    const ICameraTargetGOC* target = ICameraTargetGOC::CastInterface(objects.GetComponentById(id));
    if (target != nullptr && IsPrimary(target->GetTargetPriority(mgr))) {
      return target;
    }
  }
  return nullptr;
}

void CGameCamera::GetPrimaryCameraTargets(const CStateManager& mgr,
                                          rstl::vector< const ICameraTargetGOC* >& targets) const {
  const rstl::vector< TUniqueId >& ids =
      mgr.DisplayManager()->GetCameraManager()->GetCameraTargetList();
  targets.clear();
  targets.reserve(ids.size());
  const CCameraHintGOC* hint =
      CCameraHintGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCameraHintId));
  for (const TUniqueId& id : ids) {
    const ICameraTargetGOC* target = GetWatchedObjectById(mgr, id);
    if (target == nullptr) {
      continue;
    }
    if (IsPrimary(target->GetTargetPriority(mgr)) ||
        (hint != nullptr && hint->IsLinkedPrimaryTarget(mgr, target->GetEntityUniqueId()))) {
      targets.push_back(target);
    }
  }
}

void CGameCamera::GetSecondaryCameraTargets(const CStateManager& mgr,
                                            rstl::vector< const ICameraTargetGOC* >& targets) const {
  const rstl::vector< TUniqueId >& ids =
      mgr.DisplayManager()->GetCameraManager()->GetCameraTargetList();
  targets.clear();
  targets.reserve(ids.size());
  const CCameraHintGOC* hint =
      CCameraHintGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCameraHintId));
  for (const TUniqueId& id : ids) {
    const ICameraTargetGOC* target = GetWatchedObjectById(mgr, id);
    if (target == nullptr) {
      continue;
    }
    if (target->GetTargetPriority(mgr) == 3 ||
        (hint != nullptr && hint->IsLinkedSecondaryTarget(mgr, target->GetEntityUniqueId()))) {
      targets.push_back(target);
    }
  }
}

const CCameraBehavior*
CGameCamera::GetCameraBehaviorByType(NCameraData::ECameraBehaviorType type) const {
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    if (behavior->GetType() == type) {
      return behavior.get();
    }
  }
  return nullptr;
}

CTransform4f CGameCamera::ConvertFromWorldToHUDSpace(const CStateManager& mgr,
                                                     const CTransform4f& xf) {
  const CGameInstanceState::SHUDCameraState& hudCamera =
      mgr.GetGameInstanceState()->GetHUDCameraState();
  const CTransform4f hudTransform = hudCamera.mTransform;
  const float hudFov = hudCamera.mVerticalFov;
  const CGameInstanceState::SGameCameraState& gameCamera =
      mgr.GetGameInstanceState()->GetGameCameraState();
  CTransform4f gameInverse;
  CTransform4f::GetInverse(&gameInverse, gameCamera.mTransform);
  CTransform4f result = hudTransform * gameInverse * xf;
  const float gameFov = gameCamera.mVerticalFov;
  if (!(__builtin_fabsf(gameFov - hudFov) < 0.001f)) {
    const float ratio =
        tanf(CMath::Deg2Rad(hudFov) * 0.5f) / tanf(CMath::Deg2Rad(gameFov) * 0.5f);
    result.SetTranslation(CVector3f(result.Get(0, 3) * ratio, ratio * result.Get(1, 3),
                                    result.Get(2, 3)));
  }
  return result;
}

rstl::optional_object< CVector3f >
CGameCamera::ClipWorldSpacePointToHUDSpacePlane(const CStateManager& mgr, const CVector3f& point,
                                                CTransform4f& xf) {
  xf = ConvertFromWorldToHUDSpace(mgr, CTransform4f::Translate(point));
  const CVector3f position = xf.GetColumn(3);
  const CVector3f origin =
      mgr.GetGameInstanceState()->GetHUDCameraState().mTransform.GetColumn(3);
  const CVector3f offset = position - origin;
  if (offset.IsNormalizable()) {
    const CVector3f direction = offset.AsNormalized();
    const CPlane plane(CUnitVector3f(0.f, 0.f, 1.f), 0.f);
    const float distance = plane.ClipLine(
        origin, CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()));
    if (distance > 0.f) {
      return direction * distance + origin;
    }
  }
  return rstl::optional_object< CVector3f >();
}

CGameCamera* CGameCamera::CastToPtr(CGameObjectComponent& component) {
  return TCastToPtr< CGameCamera >(component);
}

CGameCamera* CGameCamera::CastToPtr(CGameObjectComponent* component) {
  return TCastToPtr< CGameCamera >(component);
}

const CGameCamera* CGameCamera::CastToConstPtr(const CGameObjectComponent& component) {
  return TCastToPtr< CGameCamera >(const_cast< CGameObjectComponent& >(component));
}

const CGameCamera* CGameCamera::CastToConstPtr(const CGameObjectComponent* component) {
  return TCastToPtr< CGameCamera >(const_cast< CGameObjectComponent* >(component));
}

void* CGameCamera::TypesMatch(int type) const {
  switch (type) {
  case kTI_CGameObjectComponent:
  case kTI_CEntityGOC:
  case kTI_CGameCamera:
    return const_cast< CGameCamera* >(this);
  default:
    return nullptr;
  }
}
