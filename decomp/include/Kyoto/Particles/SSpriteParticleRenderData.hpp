#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Alloc/vector_pooled_pod.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGenDescription;
namespace NParticle {
class CParticle;
struct SUVData;
} // namespace NParticle

void fast_aligned_copy(void* dest, int size, const void* src); // in blocks of 32 bytes

// How the particles that are flat pictures are drawn. Behind it lie the particles, and behind them where each one's part of the
// pictures is, for the graphics card. The names of the members are guesses.
struct SSpriteParticleRenderData {
  typedef void (*TTextureGather)(SSpriteParticleRenderData* data, int offset, int count, const NParticle::SUVData* uvs);

  struct SFade { // of the thresholding; the erosion has the first only
    float mFadeIn;
    float mFadeOut;
  };

  ~SSpriteParticleRenderData();

  static SSpriteParticleRenderData* New(const CGenDescription& description, int maxParticles);
  static void TextureGatherOne(SSpriteParticleRenderData* data, int offset, int count, const NParticle::SUVData* uvs);
  static void TextureGatherTwo(SSpriteParticleRenderData* data, int offset, int count, const NParticle::SUVData* uvs);

  void GatherData(int count, const NParticle::CParticle* particles, const NParticle::SUVData* uvs);
  // The game leaves the offsets out.
  inline void Clear() {
    mCount = 0;
    mDiffuseTransforms.clear();
    mAlphaTransforms.clear();
    mThresholdTransforms.clear();
    mColorTransforms.clear();
    mOpacityTransforms.clear();
    mIntensities.clear();
    mAlphaSlices.clear();
    mFades.clear();
    mColorRows.clear();
    mOpacityRows.clear();
  }

  static inline void* operator new(size_t, void* at) { return at; }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  int mCount;
  NParticle::CParticle* mParticles;
  // These have one for each particle, or none.
  rstl::vector< SUVTransform > mDiffuseTransforms;
  rstl::vector< SUVTransform > mAlphaTransforms;
  rstl::vector< SUVTransform > mThresholdTransforms;
  rstl::vector< SUVTransform > mColorTransforms;
  rstl::vector< SUVTransform > mOpacityTransforms;
  vector_pooled_pod< CVector3f, IAllocator::ECategory(15) > mOffsets;
  vector_pooled_pod< float, IAllocator::ECategory(15) > mIntensities;
  rstl::vector< float > mAlphaSlices;
  rstl::vector< SFade > mFades;
  rstl::vector< float > mColorRows;
  rstl::vector< float > mOpacityRows;
  // And these are for all.
  CVector3f mOffset;
  float mIntensity;
  float mAlphaSlice;
  const float* mUVs[2]; // diffuse and indirect
  uchar mUVStrides[2];  // in floats, to the next particle's
  uchar mOwnTexture;    // which one the particles have of their own, when it's only one
  uchar mParticleTextures; // as in the description
  TTextureGather mTextureGather;
  int mMaxParticles;
  int mSize; // with what lies behind it

private:
  inline SSpriteParticleRenderData();
};
CHECK_SIZEOF(SSpriteParticleRenderData, 0x100);
