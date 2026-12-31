#include "Kyoto/Math/CFixedLengthRay.hpp"

#include "Kyoto/Math/CTransform4f.hpp"

CFixedLengthRay::CFixedLengthRay(const CVector3f& start, const CVector3f& end)
: mStart(start), mEnd(end), mDelta(mEnd - mStart), mLength(mDelta.Magnitude()), mDirection(mDelta) {}

// The length has to be the distance.
CFixedLengthRay::CFixedLengthRay(const CVector3f& start, const CVector3f& end, float length)
: mStart(start), mEnd(end), mDelta(mEnd - mStart), mLength(length), mDirection(mDelta) {}

CFixedLengthRay::CFixedLengthRay(const CVector3f& start, const CUnitVector3f& direction, float length)
: mStart(start), mEnd(direction * length + start), mDelta(mEnd - mStart), mLength(length), mDirection(direction) {}

CFixedLengthRay CFixedLengthRay::GetInvTransformRay(const CTransform4f& xf) const {
  const CTransform4f inverse = xf.GetInverse();
  return CFixedLengthRay(inverse * mStart, inverse * mEnd);
}

CFixedLengthRay CFixedLengthRay::GetInvUnscaledTransformRay(const CTransform4f& xf) const {
  return CFixedLengthRay(xf.TransposeRotate(mStart - xf.GetTranslation()), xf.TransposeRotate(mEnd - xf.GetTranslation()),
                         mLength);
}

CFixedLengthRay CFixedLengthRay::GetInvTranslateRay(const CVector3f& v) const {
  return CFixedLengthRay(mStart - v, mEnd - v, mLength);
}
