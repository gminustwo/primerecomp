#include "Kyoto/Graphics/AmbientLighting.hpp"

#include "Kyoto/Math/CTransform4f.hpp"

namespace NAmbientLighting {

static constexpr CColor4f skBlack(0.0f, 0.0f, 0.0f, 1.0f);
static constexpr CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);

static inline bool IsBlackColor(const CColor4f& color) {
  return color.GetRed() == CVector3f::skZeroVector.GetX() &&
         color.GetGreen() == CVector3f::skZeroVector.GetY() &&
         color.GetBlue() == CVector3f::skZeroVector.GetZ();
}

SGradientAmbientData::SGradientAmbientData()
: mUp(CVector3f::skUpVector), mColor0(skBlack), mColor1(skBlack) {}
SGradientAmbientData::SGradientAmbientData(const CVector3f& up, const CColor4f& color0,
                                           const CColor4f& color1)
: mUp(up), mColor0(color0), mColor1(color1) {}
SGradientAmbientData::SGradientAmbientData(const CVector3f& up, const CColor4f& color0,
                                           const CColor4f& color1, float scale)
: SGradientAmbientData(up, CColor4f::ScaleRGB(color0, scale), CColor4f::ScaleRGB(color1, scale)) {}

SGradientAmbientData SGradientAmbientData::White() {
  return SGradientAmbientData(CVector3f::skUpVector, skWhite, skWhite);
}
SGradientAmbientData SGradientAmbientData::Black() { return SGradientAmbientData(); }

void SGradientAmbientData::AddFlatAmbient(const CColor4f& color) {
  mColor0 = CColor4f::AddRGB(mColor0, color, 1.0f);
  mColor1 = CColor4f::AddRGB(mColor1, color, 1.0f);
}
bool SGradientAmbientData::IsBlack() const { return IsBlackColor(mColor0) && IsBlackColor(mColor1); }

SFillAmbientData::SFillAmbientData() : mDirection(CVector3f::skUpVector), mColor(skBlack) {}
SFillAmbientData::SFillAmbientData(const CVector3f& direction, const CColor4f& color)
: mDirection(direction), mColor(color) {}
SFillAmbientData SFillAmbientData::Black() { return SFillAmbientData(); }

SDirectionalAmbientSourcePOD::SDirectionalAmbientSourcePOD()
: mUp(CVector3f::skUpVector)
, xc_(0.0f)
, mColor0(skBlack)
, mColor1(skBlack)
, mFillDirection(CVector3f::skUpVector)
, x3c_(0.0f)
, mFillColor(skBlack) {}
SDirectionalAmbientSourcePOD::SDirectionalAmbientSourcePOD(const SGradientAmbientData& gradient,
                                                           const SFillAmbientData& fill)
: mUp(gradient.mUp)
, xc_(0.0f)
, mColor0(gradient.mColor0)
, mColor1(gradient.mColor1)
, mFillDirection(fill.mDirection)
, x3c_(0.0f)
, mFillColor(fill.mColor) {}

SFlatAmbientSourcePOD::SFlatAmbientSourcePOD() : mColor(skBlack) {}
SFlatAmbientSourcePOD::SFlatAmbientSourcePOD(const CColor4f& color) : mColor(color) {}

CAmbientSource::CAmbientSource() {}
CAmbientSource::CAmbientSource(const CColor4f& color) : mFlat(color) {}
CAmbientSource::CAmbientSource(const SGradientAmbientData& gradient, const SFillAmbientData& fill)
: mDirectional(gradient, fill) {}

CAmbientSource CAmbientSource::Black() { return CAmbientSource(skBlack); }
CAmbientSource CAmbientSource::White() { return CAmbientSource(skWhite); }
CAmbientSource CAmbientSource::FullBright() {
  return CAmbientSource(CColor4f(3.1415927f, 3.1415927f, 3.1415927f, 1.0f));
}

void CAmbientSource::SetGradientAmbient(const SGradientAmbientData& gradient) {
  mDirectional.mUp = gradient.mUp;
  mDirectional.xc_ = 0.0f;
  mDirectional.mColor0 = gradient.mColor0;
  mDirectional.mColor1 = gradient.mColor1;
  // Not between the two colors, as one would think.
  mFlat.mColor = CColor4f::Lerp(mFlat.mColor, mDirectional.mColor0, 0.5f);
}
void CAmbientSource::AddFlatAmbient(const CColor4f& color) {
  mDirectional.mColor0 = CColor4f::AddRGB(mDirectional.mColor0, color, 1.0f);
  mDirectional.mColor1 = CColor4f::AddRGB(mDirectional.mColor1, color, 1.0f);
  mFlat.mColor = CColor4f::AddRGB(mFlat.mColor, color, 1.0f);
}
void CAmbientSource::SetFill(const SFillAmbientData& fill) {
  mDirectional.mFillDirection = fill.mDirection;
  mDirectional.x3c_ = 0.0f;
  mDirectional.mFillColor = fill.mColor;
}
bool CAmbientSource::IsBlack() const {
  return IsBlackColor(mDirectional.mColor0) && IsBlackColor(mDirectional.mColor1) &&
         IsBlackColor(mDirectional.mFillColor);
}
void CAmbientSource::Rotate(const CTransform4f& xf) {
  mDirectional.mUp = xf.Rotate(CVector3f(mDirectional.mUp));
  mDirectional.xc_ = 0.0f;
  mDirectional.mFillDirection = xf.Rotate(CVector3f(mDirectional.mFillDirection));
  mDirectional.x3c_ = 0.0f;
}

const SFlatAmbientSourcePOD& CAmbientSource::GetFlatPodData() const { return mFlat; }
const SDirectionalAmbientSourcePOD& CAmbientSource::GetDirectionalPodData() const {
  return mDirectional;
}
SGradientAmbientData CAmbientSource::GetGradientData() const {
  return SGradientAmbientData(mDirectional.mUp, mDirectional.mColor0, mDirectional.mColor1);
}

} // namespace NAmbientLighting
