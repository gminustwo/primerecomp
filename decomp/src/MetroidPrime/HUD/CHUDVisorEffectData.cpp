#include "MetroidPrime/HUD/CHUDVisorEffectData.hpp"

#include "libm.h"

CHUDVisorEffectData::CHUDVisorEffectData()
: mCameraPosition(CVector3f::skZeroVector), mVisorPosition(CVector3f::skZeroVector) {}

void CHUDVisorEffectData::Initialize(const SProjectionState& projection, const CVector3f& cameraPosition,
                                     const CVector3f& visorPosition) {
  mProjection = projection;
  mCameraPosition = cameraPosition;
  mVisorPosition = visorPosition;
}

CVector3f CHUDVisorEffectData::GetHUDVisorEffectScale() const {
  const float distance = (mVisorPosition - mCameraPosition).Magnitude();
  const float halfHeight = distance * tanf(mProjection.mFovY.AsRadians() * 0.5f);
  return CVector3f(mProjection.mAspect * halfHeight, halfHeight, 1.f);
}

const CVector3f& CHUDVisorEffectData::GetHUDVisorPosition() const { return mVisorPosition; }

bool CHUDVisorEffectData::IsValid() const { return mProjection.mType != SProjectionState::kT_None; }
