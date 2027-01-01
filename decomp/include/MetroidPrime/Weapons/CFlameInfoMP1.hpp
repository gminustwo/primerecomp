#pragma once

#include "Kyoto/CObjectId.hpp"
#include "types.h"

class CFlameInfoMP1 {
public:
  inline CFlameInfoMP1(int propertyCount, int attributes, const CObjectId& flameFxId,
                       const CObjectId& x18, const CObjectId& x28, int length, float x3c, float x44,
                       float x48)
  : mPropertyCount(propertyCount)
  , mAttributes(attributes)
  , mFlameFxId(flameFxId)
  , x18_(x18)
  , x28_(x28)
  , mLength(length)
  , x3c_(x3c)
  , x44_(x44)
  , x48_(x48) {}

  inline int GetAttributes() const { return mAttributes; }
  inline const CObjectId& GetFlameFxId() const { return mFlameFxId; }
  inline const CObjectId& GetCollidingFxId() const { return x18_; }
  inline const CObjectId& GetWarpedFxId() const { return x28_; }
  inline int GetLength() const { return mLength; }
  inline float GetX3c() const { return x3c_; }

private:
  int mPropertyCount;
  int mAttributes; // 1: ignores depth, 2: collides as a cone, 4: warps
  CObjectId mFlameFxId;
  CObjectId x18_; // this and the next one are new in Remastered
  CObjectId x28_; // a second effect
  int mLength;
  float x3c_;
  float x40_; // never set
  float x44_;
  float x48_;
};
CHECK_SIZEOF(CFlameInfoMP1, 0x4c);
