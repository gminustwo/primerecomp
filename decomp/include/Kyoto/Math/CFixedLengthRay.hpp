#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CTransform4f;

// A ray that ends. The names of the fields are guesses.
class CFixedLengthRay {
public:
  CFixedLengthRay(const CVector3f& start, const CVector3f& end);
  CFixedLengthRay(const CVector3f& start, const CVector3f& end, float length);
  CFixedLengthRay(const CVector3f& start, const CUnitVector3f& direction, float length);

  CFixedLengthRay GetInvTransformRay(const CTransform4f& xf) const;
  // For a transform without a scale: the length stays.
  CFixedLengthRay GetInvUnscaledTransformRay(const CTransform4f& xf) const;
  CFixedLengthRay GetInvTranslateRay(const CVector3f& v) const;

  // The game inlines these; the names are guesses.
  inline const CVector3f& GetStart() const { return mStart; }
  inline const CVector3f& GetEnd() const { return mEnd; }
  inline const CVector3f& GetDelta() const { return mDelta; }
  inline float GetLength() const { return mLength; }
  inline const CUnitVector3f& GetDirection() const { return mDirection; }

private:
  CVector3f mStart;
  CVector3f mEnd;
  CVector3f mDelta;
  float mLength;
  CUnitVector3f mDirection;
};
CHECK_SIZEOF(CFixedLengthRay, 0x34);
