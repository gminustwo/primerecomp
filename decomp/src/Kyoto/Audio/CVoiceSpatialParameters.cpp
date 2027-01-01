#include "Kyoto/Audio/CVoiceSpatialParameters.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

namespace NAxal {

// The angle between two directions in half turns, from their dot product and the product of their
// squared lengths. The name is a guess: always inlined.
static inline float CalculateAngle(float dot, float magSquared) {
  const float cosine = dot * CMath::InvSqrtF(magSquared);
  return CMath::FastArcCosR(CMath::Clamp(-1.f, cosine, 1.f)) * 0.31830987f;
}

float CVoiceSpatialParameters::GetParameter(EVoiceSpatialParameter parameter) const {
  switch (parameter) {
  case kVSP_Angle:
    return mAngle;
  case kVSP_Azimuth:
    return mAzimuth;
  case kVSP_Distance:
    return mDistance;
  case kVSP_SourceAngle:
    return mSourceAngle;
  case kVSP_Parameter5:
    return mObstruction;
  case kVSP_Parameter6:
    return mOcclusion;
  case kVSP_Parameter7:
    return mUserFactor;
  default:
    return 0.f;
  }
}

float CVoiceSpatialParameters::ResolveModulation(const SVoiceEffectModulation& modulation) const {
  if (!modulation.mSpline.valid()) {
    return 1.f;
  }
  return modulation.mSpline->EvaluateAt(GetParameter(modulation.mParameter), nullptr);
}

void CVoiceSpatialParameters::Calculate(const CTransform4f& listener, const CTransform4f& source,
                                        const CVector3f& scale, bool directional) {
  const CVector3f delta = source.GetTranslation() - listener.GetTranslation();
  const float distanceSquared = delta.MagSquared();
  mOffset = CVector3f(delta.GetX() * scale.GetX(), delta.GetY() * scale.GetY(),
                      delta.GetZ() * scale.GetZ());
  mDistance = mOffset.Magnitude();

  const CVector3f forward = listener.GetColumn(2);
  mAngle = 0.f;
  const float magSquared = distanceSquared * forward.MagSquared();
  if (!(__builtin_fabsf(magSquared) < 0.00001f)) {
    mAngle = CalculateAngle(CVector3f::Dot(delta, forward), magSquared);
  }

  const float flatMagSquared = (delta.GetX() * delta.GetX() + delta.GetZ() * delta.GetZ()) *
                               (forward.GetX() * forward.GetX() + forward.GetZ() * forward.GetZ());
  mAzimuth = 0.f;
  if (!(__builtin_fabsf(flatMagSquared) < 0.00001f)) {
    mAzimuth = CalculateAngle(
        delta.GetX() * forward.GetX() + delta.GetZ() * forward.GetZ(), flatMagSquared);
    if (delta.GetZ() * -listener.Get(2, 0) - delta.GetX() * listener.Get(0, 0) < 0.f) {
      mAzimuth = -mAzimuth;
    }
  }

  mSourceAngle = 0.f;
  if (directional) {
    const CVector3f sourceForward = source.GetColumn(2);
    const float sourceMagSquared = distanceSquared * sourceForward.MagSquared();
    if (!(__builtin_fabsf(sourceMagSquared) < 0.00001f)) {
      mSourceAngle = CalculateAngle(CVector3f::Dot(-delta, sourceForward), sourceMagSquared);
    }
  }
}

void CVoiceSpatialParameters::CalculateNonSpatial(const CTransform4f& listener,
                                                  const CTransform4f& source,
                                                  const CVector3f& scale) {
  const CVector3f delta = source.GetTranslation() - listener.GetTranslation();
  mOffset = CVector3f(delta.GetX() * scale.GetX(), delta.GetY() * scale.GetY(),
                      delta.GetZ() * scale.GetZ());
  mDistance = mOffset.Magnitude();
}

} // namespace NAxal
