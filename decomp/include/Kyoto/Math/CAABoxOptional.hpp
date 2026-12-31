#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "types.h"

// Bounds that may be missing: the pointer is null or to the box. The name is the game's.
class CAABoxOptional {
public:
  inline CAABoxOptional() : mPtr(nullptr) {}
  inline CAABoxOptional(const CAABoxOptional& other) : mPtr(nullptr) {
    if (other.mPtr != nullptr) {
      Set(other.mBox);
    }
  }

  inline const CAABox* get() const { return mPtr; }
  inline bool valid() const { return mPtr != nullptr; }
  inline const CAABox& operator*() const { return mBox; }

  // The names are guesses.
  inline void Set(const CAABox& box) {
    mBox = box;
    mPtr = &mBox;
  }
  inline void Clear() { mPtr = nullptr; }
  inline CAABox& Box() { return mBox; } // for whom knows that there is one
  inline void Accumulate(const CAABox& box) {
    if (mPtr != nullptr) {
      mPtr->AccumulateBounds(box.GetMinPoint());
      mPtr->AccumulateBounds(box.GetMaxPoint());
    } else {
      Set(box);
    }
  }
  inline void Accumulate(const CVector3f& point) {
    if (mPtr != nullptr) {
      mPtr->AccumulateBounds(point);
    } else {
      Set(CAABox(point, point));
    }
  }

private:
  CAABox* mPtr;
  union {
    CAABox mBox;
  };
};
CHECK_SIZEOF(CAABoxOptional, 0x20);
