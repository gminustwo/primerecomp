#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

namespace NGame {

// Where a drawn object is, shared with the renderer.
struct SObjectInfo {
  inline SObjectInfo()
  : mTransform(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f)
  , mScale(1.f, 1.f, 1.f)
  , mTranslation(0.f, 0.f, 0.f)
  , mRefCount(0) {}
  static inline void intrusive_add_ref(SObjectInfo* info) {
    __atomic_fetch_add(&info->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
  static void intrusive_dec_ref(SObjectInfo* info);

  CTransform4f mTransform; // without the scale
  CVector3f mScale;
  CVector3f mTranslation;
  int mRefCount;
};
CHECK_OFFSETOF(SObjectInfo, mRefCount, 0x48);

} // namespace NGame
