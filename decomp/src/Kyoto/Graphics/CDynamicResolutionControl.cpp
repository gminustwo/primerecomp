#include "Kyoto/Graphics/CDynamicResolutionControl.hpp"

#include "Kyoto/Graphics/CRenderTimer.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "rstl/algorithm.hpp"

using namespace NRenderDebugDefaults;

CDynamicResolutionControl::CDynamicResolutionControl()
: mScale(1.0f)
, mScaleDelta(0.0f)
, mFastTime(0.0f)
, mState(kS_Raise) {}

CDynamicResolutionControl::~CDynamicResolutionControl() {}

void CDynamicResolutionControl::SetDesc(const NDynamicResolution::SDesc& desc) {
  mDesc = desc;
  if (mDesc.mMode == NDynamicResolution::kM_Monitor) {
    mDesc.mMonitor.x8_ =
        CMath::Clamp(skDynamicResolutionMinimumScale, mDesc.mMonitor.x8_, skDynamicResolutionMaximumScale);
    mDesc.mMonitor.mScale =
        CMath::Clamp(skDynamicResolutionMinimumScale, mDesc.mMonitor.mScale, skDynamicResolutionMaximumScale);
  } else if (mDesc.mMode == NDynamicResolution::kM_Explicit) {
    mDesc.mExplicit.mScale =
        CMath::Clamp(skDynamicResolutionMinimumScale, mDesc.mExplicit.mScale, skDynamicResolutionMaximumScale);
  }
}

void CDynamicResolutionControl::Update(const NRenderUtil::CRenderTimer& timer, float dt) {
  if (!IsEnabled()) {
    return;
  }
  const float previous = mScale;
  float min = skDynamicResolutionMinimumScale;
  float max = skDynamicResolutionMaximumScale;
  float lowerSpeed = skDynamicResolutionScalingDownRate;
  float raiseSpeed = skDynamicResolutionScalingUpRate;
  switch (mDesc.mMode) {
  case NDynamicResolution::kM_Off:
    if (close_enough(mScale, 1.0f)) {
      mScale = 1.0f;
      mScaleDelta = 0.0f;
      return;
    }
    mState = kS_Raise;
    break;
  case NDynamicResolution::kM_Monitor: {
    const float limit = CMath::NeonMax(skGPUAvailabilityMaxTimeMS - mDesc.mMonitor.x0_, 0.0f);
    const float standard = CMath::NeonMax(skGPUAvailabilityMaxTimeMS - skDynamicResolutionThresholdOverrideValue, 0.0f);
    UpdateModeMonitor(timer, dt, limit > 0.0f ? limit : standard);
    max = mDesc.mMonitor.mScale > max ? max : mDesc.mMonitor.mScale;
    min = mDesc.mMonitor.x8_ < min ? min : mDesc.mMonitor.x8_;
    lowerSpeed = mDesc.mMonitor.xc_;
    raiseSpeed = mDesc.mMonitor.x10_;
    if (mScale > mDesc.mMonitor.mScale) {
      min = mDesc.mMonitor.mScale;
      mFastTime = 0.0f;
      mState = kS_Lower;
    }
    break;
  }
  case NDynamicResolution::kM_Explicit:
    UpdateModeExplicit(min, max);
    break;
  }
  if (mState == kS_Raise) {
    const float scale = raiseSpeed * dt + mScale;
    mScale = scale > max ? max : scale;
  } else if (mState == kS_Lower) {
    const float scale = mScale - lowerSpeed * dt;
    mScale = scale < min ? min : scale;
  }
  mScaleDelta = mScale - previous;
}

bool CDynamicResolutionControl::IsEnabled() const {
  return skDynamicResolutionAllowed && (mDesc.mMode != NDynamicResolution::kM_Off || !close_enough(mScale, 1.0f));
}

void CDynamicResolutionControl::UpdateModeExplicit(float& min, float& max) {
  const float scale = CMath::Clamp(0.0f, mDesc.mExplicit.mScale, 1.0f);
  if (mDesc.mExplicit.mTransition == 0) {
    mState = kS_Hold;
    mScale = scale;
  } else if (mDesc.mExplicit.mTransition == 1) {
    if (mScale <= scale) {
      mState = kS_Raise;
      max = scale;
    } else {
      mState = kS_Lower;
      min = scale;
    }
  }
}

void CDynamicResolutionControl::UpdateModeMonitor(const NRenderUtil::CRenderTimer& timer, float dt, float limit) {
  if (!timer.HasAllTimes()) {
    return;
  }
  if (timer.GetAverageTime(limit) > limit) {
    mFastTime = 0.0f;
    mState = kS_Lower;
  } else if (mState == kS_Hold) {
    mFastTime += dt;
    if (mFastTime >= skDynamicResolutionIdleTimeAtSafeResolution) {
      mState = kS_Raise;
    }
  } else if (mState == kS_Lower) {
    mFastTime = 0.0f;
    mState = kS_Hold;
  }
}

float CDynamicResolutionControl::GetResolutionScale() const { return IsEnabled() ? mScale : 1.0f; }

float CDynamicResolutionControl::GetResolutionScaleDelta() const { return IsEnabled() ? mScaleDelta : 0.0f; }
