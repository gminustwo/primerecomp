#include "Kyoto/Materials/CWindAnimMaterialData.hpp"

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Math/CVector3f.hpp"

const CVector3f SWindDataPOD::skDefaultDirection(0.f, 0.f, -1.f);
const float SWindDataPOD::skDefaultMagnitude = 0.3f;

SWindImpulseDataPOD::SWindImpulseDataPOD()
: mFrom(0.f, 0.f, 0.f)
, xc_(0.f)
, mTo(0.f, 0.f, 0.f)
, x1c_(0.f)
, mFadeScaleBias(0.f, 0.f)
, x28_(0.f)
, x2c_(0.f)
, mFadeCoefficients(0.f, 0.f, 0.f, 0.f) {}

SWindDataPOD::SWindDataPOD()
: mDirection(0.f, 0.f, -1.f)
, mMagnitude(0.3f)
, mAmplitude(1.f, 1.f, 1.f)
, mTime(0.f)
, x20_(1.f, 1.f, 1.f)
, x2c_(1.f)
, x30_(1.f, 1.f, 1.f)
, x3c_(0.f) {}

CWindAnimMaterialData::CWindAnimMaterialData(EMaterialDataId id) : CMaterialData(id, kMDT_CPLX) {}


void CWindAnimMaterialData::SetImpulse(uint which, const CVector3f& from, const CVector3f& to,
                                       float attnEnd, float attnStart, float param2,
                                       float param3) {
  const SLightDistanceAttenuation attenuation =
      SLightDistanceAttenuation::FromValues(kLDA_Linear, attnStart, attnEnd);
  SWindImpulseDataPOD& impulse = mData.mImpulses[which];
  impulse.mFrom = from;
  impulse.mTo = to;
  impulse.mFadeScaleBias = attenuation.mScaleBias;
  impulse.x28_ = param2;
  impulse.x2c_ = param3;
  impulse.mFadeCoefficients = attenuation.mCoefficients;
}
