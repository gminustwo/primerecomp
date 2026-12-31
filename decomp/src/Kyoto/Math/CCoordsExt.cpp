#include "Kyoto/Math/CCoordsExt.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"

static inline CVector3f Invert(const CVector3f& v) {
  return CVector3f(FastReciprocalF(v.GetX()), FastReciprocalF(v.GetY()), FastReciprocalF(v.GetZ()));
}

CCoordsExt::CCoordsExt(const CCoords& coords)
: CCoords(coords), mInverseScale(Invert(coords.mScale)) {}

CCoordsExt& CCoordsExt::SetScale(const CVector3f& scale) {
  mScale = scale;
  mInverseScale = Invert(scale);
  return *this;
}

CCoordsExt& CCoordsExt::UpdateInverseScale() {
  mInverseScale = Invert(mScale);
  return *this;
}

CVector3f CCoordsExt::TransformInv(const CVector3f& v) const {
  return CVector3f::ByElementMultiply(mInverseScale, mRotation.TransformInv(v - mTranslation));
}

CVector3f CCoordsExt::TransformInvVelocity(const CVector3f& v) const {
  return CVector3f::ByElementMultiply(mInverseScale, mRotation.TransformInv(v));
}
