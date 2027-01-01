#include "MetroidPrime/HUD/CReticleOrbitIndicator.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"
#include "rstl/string.hpp"

using namespace NGuiReticlesMP1;

static const int kNumArms = 3;
static const float kDegToRad = 0.017453292f;

CReticleOrbitIndicator::CReticleOrbitIndicator()
: CReticle(TFlags(0), TReticleStates(1 << kRS_Combat | 1 << kRS_XRay | 1 << kRS_Thermal))
, mArm(gpResourceStore->GetObj("CMDL_OrbitLockArm")) {
  mRotations.reserve(kNumArms);
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(0.0f)));
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(2.0943952f)));
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(4.1887903f)));
  mArm.mScale = gpTweakTargeting->mReticule.xc8_;
  mArm.mColor = gpTweakTargeting->mReticule.xcc_.mColor;
}

void CReticleOrbitIndicator::Touch(IObjectStore& store, const CObjectId& area,
                                   const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (!mArm.IsValid()) {
    mArm.InitializeProxy(store, area, scene, rstl::string_l("ReticleOrbitIndicatorArm").data());
  }
}

void CReticleOrbitIndicator::Update(float dt, const CStateManager& mgr, SUpdateData& data) {
  UpdateIndicator(dt, mgr, data);
  SetShouldRender(mArm.mAlpha > 0.0f);
}

void CReticleOrbitIndicator::UpdateIndicator(float dt, const CStateManager& mgr,
                                             SUpdateData& data) {
  mTarget.Update(mgr, data, dt);
  mArm.mPosition = get_reticle_position(mgr, mTarget.mPosition);
  const CTweakTargetingMP1::SReticuleTweaks& tweaks = gpTweakTargeting->mReticule;
  if (data.mLockEnded) {
    mArm.mAngle = CRelAngle::FromRadians(0.0f);
  } else {
    mArm.mAngle =
        CRelAngle::FromRadians(mArm.mAngle.AsRadians() + tweaks.x114_ * dt * kDegToRad);
  }

  const float maxAlpha = tweaks.xcc_.mAlpha * data.mAlpha;
  float step = maxAlpha / tweaks.x10c_ * dt;
  const float alpha = mArm.mAlpha;
  if (!mTarget.mVisible || !ValidReticleState(data.mState)) {
    step = -step;
  }
  const bool unlocking = !data.mLocking && data.mLockTime > 0.0f;
  float t = 1.0f;
  if (unlocking) {
    const float duration = gpTweakTargeting->mReticule.x1a8_ + gpTweakTargeting->mReticule.x1ac_;
    if (duration > 0.0f) {
      t = 1.0f - data.mLockTime / duration;
    }
  }
  mArm.mColor = CColor4f::Lerp(gpTweakTargeting->mReticule.xe0_.mColor,
                               gpTweakTargeting->mReticule.xcc_.mColor, t);
  if (unlocking) {
    mArm.mAlpha = maxAlpha;
  } else if (data.mLocking) {
    mArm.mAlpha = 0.0f;
  } else {
    mArm.mAlpha = CMath::FastMin(CMath::FastMax(0.0f, alpha + step), maxAlpha);
  }
  const CColor4f& color =
      data.mIsNextGrappleTarget ? gpTweakTargeting->mReticule.x158_.mColor : mArm.mColor;
  mArm.mFlags = CModelFlagsMPT::AlphaBlended(with_alpha(color, mArm.mAlpha))
                    .DepthCompareUpdate(false, false)
                    .CullModeOff();
  if (data.mLockStarted) {
    data.mIndicatorAngle = mArm.mAngle.AsRadians();
  }
}

void CReticleOrbitIndicator::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                                  const SUpdateData& data) const {
  if (!(mArm.mAlpha > 0.0f)) {
    return;
  }
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  const CTransform4f offset(build_scale(mArm.mScale), gpTweakTargeting->mReticule.x100_);
  const CTransform4f xf(rotation, mArm.mPosition);
  const CTransform4f turn = CTransform4f::RotateZ(mArm.mAngle);
  for (int i = 0; i < kNumArms; ++i) {
    mArm.RenderPreHUD(state, xf * turn * mRotations[i] * offset);
  }
}

static inline CVector3f get_orbit_position(TUniqueId id, const CStateManager& mgr) {
  const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(id));
  return actor != nullptr ? actor->GetOrbitPosition(mgr) : CVector3f::skZeroVector;
}

void CReticleOrbitIndicator::SIndicatorTargetData::Update(const CStateManager& mgr,
                                                          const SUpdateData& data, float dt) {
  mVisible = data.mNextOrbitTarget != kInvalidUniqueId &&
             (data.mOrbitTarget == kInvalidUniqueId || data.mIsNextGrappleTarget);
  if (mVisible) {
    mTargetPosition = get_orbit_position(data.mNextOrbitTarget, mgr);
    if (mTarget == kInvalidUniqueId) {
      mPosition = mTargetPosition;
    }
    if (mTarget != data.mNextOrbitTarget) {
      mStartPosition = mPosition;
      mMoving = true;
      mMoveTime = 0.0f;
    }
    const float duration = gpTweakTargeting->mReticule.x110_;
    if (duration > 0.0f && mMoving) {
      mMoveTime += dt;
      if (mMoveTime < duration) {
        const float t = mMoveTime / duration;
        mPosition = mStartPosition * (1.0f - t) + mTargetPosition * t;
      } else {
        mPosition = mTargetPosition;
        mMoving = false;
      }
    } else {
      mPosition = mTargetPosition;
    }
  } else if (data.mLocking) {
    mTargetPosition = get_orbit_position(data.mOrbitTarget, mgr);
    mPosition = mTargetPosition;
  }
  mTarget = data.mNextOrbitTarget;
}

CReticleOrbitIndicator::SIndicatorTargetData::SIndicatorTargetData()
: mTarget(kInvalidUniqueId)
, mStartPosition(0.0f, 0.0f, 0.0f)
, mPosition(0.0f, 0.0f, 0.0f)
, mTargetPosition(0.0f, 0.0f, 0.0f)
, mMoveTime(0.0f)
, mMoving(false)
, mVisible(false) {}
