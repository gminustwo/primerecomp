#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// The names of these and of their members are guesses, but for SSwooshParticleRenderData's.

// Memory of the particle pool or not.
struct SParticlePooledStorage {
  static inline void* Alloc(long size) {
    return CMemoryPooled::AllocPooled(size_t(size), true, IAllocator::ECategory(15), nullptr);
  }
  static inline void Free(void* ptr) { CMemoryPooled::FreePooled(ptr); }
};
struct SParticlePlainStorage {
  static inline void* Alloc(long size) { return ::operator new[](size_t(size), "NA", nullptr); }
  static inline void Free(void* ptr) { CMemory::Free(ptr); }
};

// It only grows, and to just what is asked for.
template < typename T, typename Storage >
class TRenderDataArray {
public:
  inline TRenderDataArray() : mCount(0), mCapacity(0), mItems(nullptr) {}
  inline ~TRenderDataArray() { Storage::Free(mItems); }

  inline void Reserve(int count) {
    if (mCapacity < uint(count)) {
      T* const items = static_cast< T* >(Storage::Alloc(long(count) * long(sizeof(T))));
      T* to = items;
      for (const T *from = mItems, *const end = mItems + mCount; from != end; ++from, ++to) {
        *to = *from;
      }
      Storage::Free(mItems);
      mItems = items;
      mCapacity = count;
    }
  }
  inline void Resize(int count) {
    Reserve(count);
    mCount = count;
  }
  inline void Clear() { mCount = 0; }
  inline T* get() const { return mItems; }
  inline int size() const { return mCount; }
  inline T& operator[](int i) const { return mItems[i]; }

private:
  int mCount;
  uint mCapacity;
  T* mItems;
};

// The cross section at one node.
struct SSwooshNodeOffsets {
  int mCount;
  CVector3f mOffsets[20];
};
CHECK_SIZEOF(SSwooshNodeOffsets, 0xf4);

struct SSwooshThreshold {
  float mFadeIn; // or the erosion
  float mFadeOut;
};

struct SSwooshBone {
  inline SSwooshBone(const CVector3f& translation, const CQuaternion& rotation)
  : mTranslation(translation), mRotation(rotation) {}

  CVector3f mTranslation;
  CQuaternion mRotation;
};

// How a swoosh is drawn. The arrays of what a node may have of its own are empty when all have the same.
struct SSwooshParticleRenderData {
  SSwooshParticleRenderData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  inline void ClearNodeValues() {
    mNodeIntensities.Clear();
    mNodeThresholds.Clear();
    mNodeColorRows.Clear();
    mNodeOpacityRows.Clear();
  }
  inline void Clear() {
    mNodes.Clear();
    mNodeOffsets.Clear();
    ClearNodeValues();
  }
  inline void SetWholeTexture() {
    mUV.mMinX = 0.f;
    mUV.mMinY = 0.f;
    mUV.mMaxX = 1.f;
    mUV.mMaxY = 1.f;
  }

  TRenderDataArray< SSwooshData, SParticlePooledStorage > mNodes;
  TRenderDataArray< SSwooshNodeOffsets, SParticlePooledStorage > mNodeOffsets;
  TRenderDataArray< float, SParticlePlainStorage > mNodeIntensities;
  TRenderDataArray< SSwooshThreshold, SParticlePlainStorage > mNodeThresholds;
  TRenderDataArray< float, SParticlePlainStorage > mNodeColorRows;
  TRenderDataArray< float, SParticlePlainStorage > mNodeOpacityRows;
  float mIntensity;
  int mCurrentNode;
  int mAliveCount;
  bool mAllowGaps;
  SUVElementSet mUV;
  SUVTransform mDiffuseTransform;
  SUVTransform mAlphaTransform;
  SUVTransform mThresholdTransform;
  SUVTransform mColorTransform;
  SUVTransform mOpacityTransform;
  int mTextureSpan;
  float mDiffuseSlice;
  float mAlphaSlice;
  CColor4i mModulationColor;
  rstl::optional_object< SSwooshBone > mBone;
};
CHECK_SIZEOF(SSwooshParticleRenderData, 0x130);
CHECK_OFFSETOF(SSwooshParticleRenderData, mUV, 0x70);
CHECK_OFFSETOF(SSwooshParticleRenderData, mTextureSpan, 0xfc);
CHECK_OFFSETOF(SSwooshParticleRenderData, mBone, 0x10c);
