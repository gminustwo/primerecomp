#include "MetroidPrime/Cameras/CCinematicCamera.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/CAnimatedCameraBehavior.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/TCastTo.hpp"

CCinematicCamera::CCinematicCamera(SGOComponentInfo& info, const SCameraState& state, const SLdrCameraFlags& flags,
                                   const SLdrCinematicCameraSettings& settings, TUniqueId hintId,
                                   const TBehaviors& behaviors, const NCameraInterpolation::SInterpolationData& to,
                                   const NCameraInterpolation::SInterpolationData& from,
                                   EPreviouslyViewed previouslyViewed)
: CGameCamera(info, state, flags, hintId, behaviors, to, from, NPlayerState::EPlayerIndex(-1))
, mSettings(SLdrCinematicCameraSettings::MakeCopy(settings))
, mFactions(settings.mFactionFlags.mFactions)
, mCinematicId(kInvalidUniqueId)
, mCinematicShotId(kInvalidUniqueId)
, mShouldSnapCinematicActorPosition(false)
, mPreviouslyViewed(previouslyViewed == kPV_Yes) {
  mBehaviors.reserve(mBehaviors.size() + 1);
  mBehaviors.push_back(rstl::ncrc_ptr< CCameraBehavior >(NEW CCinematicCameraBehavior(*this)));
}

CCinematicCamera::~CCinematicCamera() {}

CCinematicCamera* CCinematicCamera::CastToPtr(CGameObjectComponent& component) {
  return TCastToPtr< CCinematicCamera >(component);
}

CCinematicCamera* CCinematicCamera::CastToPtr(CGameObjectComponent* component) {
  return TCastToPtr< CCinematicCamera >(component);
}

const CCinematicCamera* CCinematicCamera::CastToConstPtr(const CGameObjectComponent& component) {
  return TCastToPtr< CCinematicCamera >(const_cast< CGameObjectComponent& >(component));
}

const CCinematicCamera* CCinematicCamera::CastToConstPtr(const CGameObjectComponent* component) {
  return TCastToPtr< CCinematicCamera >(const_cast< CGameObjectComponent* >(component));
}

void* CCinematicCamera::TypesMatch(int type) const {
  switch (type) {
  case kTI_CGameObjectComponent:
  case kTI_CEntityGOC:
  case kTI_CGameCamera:
  case kTI_CCinematicCamera:
    return const_cast< CCinematicCamera* >(this);
  default:
    return nullptr;
  }
}

void CCinematicCamera::SetCinematicData(TUniqueId cinematicId, TUniqueId shotId,
                                        const rstl::vector< TUniqueId >& actorIds,
                                        ESnapCinematicActorPosition snap) {
  mCinematicId = cinematicId;
  mCinematicShotId = shotId;
  mCinematicActorIds = actorIds;
  mShouldSnapCinematicActorPosition = snap == kSCAP_Yes;
}

TUniqueId CCinematicCamera::GetCinematicId() const { return mCinematicId; }

TUniqueId CCinematicCamera::GetCinematicShotId() const { return mCinematicShotId; }

const rstl::vector< TUniqueId >& CCinematicCamera::GetCinematicActorIds() const { return mCinematicActorIds; }

bool CCinematicCamera::GetShouldSnapCinematicActorPosition() const { return mShouldSnapCinematicActorPosition; }

bool CCinematicCamera::TryGetAnimName(rstl::string& name) const {
  const CAnimatedCameraBehavior* const behavior =
      static_cast< const CAnimatedCameraBehavior* >(GetCameraBehaviorByType(NCameraData::kCBT_Animated));
  if (behavior == nullptr) {
    return false;
  }
  name = behavior->GetAnimName();
  return true;
}

bool CCinematicCamera::TryGetRemainingTime(float& time) const {
  time = 3.4028235e+38f;
  if (mState.mFinished) {
    time = 0.f;
    return true;
  }
  bool known = false;
  const CCinematicCameraBehavior* const cinematic =
      static_cast< const CCinematicCameraBehavior* >(GetCameraBehaviorByType(NCameraData::kCBT_Cinematic));
  float remaining;
  if (cinematic != nullptr && cinematic->TryGetDurationRemaining(remaining)) {
    time = CMath::FastMin(time, remaining);
    known = true;
  }
  const CAnimatedCameraBehavior* const animated =
      static_cast< const CAnimatedCameraBehavior* >(GetCameraBehaviorByType(NCameraData::kCBT_Animated));
  if (animated != nullptr) {
    float animTime = 0.f;
    if (animated->TryGetRemainingTime(animTime)) {
      time = CMath::FastMin(time, animTime);
      known = true;
    }
  }
  return known;
}

bool CCinematicCamera::CCinematicCameraBehavior::TryGetDurationRemaining(float& time) const {
  if (mDurationRemaining > 0.f) {
    time = mDurationRemaining;
    return true;
  }
  return false;
}

CCinematicCamera::CCinematicCameraBehavior::CCinematicCameraBehavior(CCinematicCamera& camera)
: CCameraBehavior(NCameraData::kCBT_Cinematic)
, mCamera(camera)
, mDurationRemaining(camera.mSettings.x75_ ? camera.mSettings.x68_ : 0.f) {}

CCinematicCamera::CCinematicCameraBehavior::~CCinematicCameraBehavior() {}

void CCinematicCamera::CCinematicCameraBehavior::Reset(CStateManager&, const CGameCamera&, SCameraState&) {
  mDurationRemaining = mCamera.mSettings.x75_ ? mCamera.mSettings.x68_ : 0.f;
}

void CCinematicCamera::CCinematicCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera&,
                                                           const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CCinematicCamera::CCinematicCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera&,
                                                        SCameraState& state) {
  if (mgr.GetObjectManager().GetComponentById(mCamera.GetCameraHintId()) == nullptr) {
    state.mFinished = true;
  } else if (mDurationRemaining > 0.f) {
    mDurationRemaining -= dt;
    if (mDurationRemaining <= 0.f) {
      state.mFinished = true;
    }
  }
}
