#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The fog of a moment. The names of the fields are guesses.
struct SVolumetricFogDynamicData {
  static const int kNumAttenuations = 64;

  SVolumetricFogDynamicData();

  float mDistance; // where the fog ends
  float x4_;
  float x8_;
  float xc_;
  float mDensity; // from the distance, see CalculateDensityForParams
  float mFadeScale;
  float mFadeOffset;
  float mTime; // of the wind
  float x20_;
  float x24_;
  float x28_;
  CVector3f mWind;
  CColor4f mColor;
  CColor4f mLightColor;
  bool mIgnoreProbes;
  float mAttenuation[kNumAttenuations]; // close together near the camera, see distance_from_rasterized_spline_index
};
CHECK_SIZEOF(SVolumetricFogDynamicData, 0x15c);

// What a region keeps for as long as it is there. The names of the fields are guesses.
struct SVolumetricFogCreateState {
  SVolumetricFogCreateState();

  float mPriority;
  uchar mGroupId;
};
CHECK_SIZEOF(SVolumetricFogCreateState, 0x8);

// What can change about a region. The names of the fields are guesses.
struct SVolumetricFogRegionState {
  SVolumetricFogRegionState();

  CTransform4f mTransform;
  CVector3f mScale;
  CVector3f x3c_;
  CAABox mBounds;
  float x60_;
  rstl::optional_object< CColor4f > mColor;
  rstl::optional_object< float > x78_;
  bool mActive;
};
CHECK_SIZEOF(SVolumetricFogRegionState, 0x84);

// What a region is drawn with. The names of the fields are guesses.
struct SVolumetricFogRegionParams {
  // Not inlined, or the compiler doesn't copy what x70_ holds while it holds nothing. The game does.
  __attribute__((noinline)) SVolumetricFogRegionParams();

  CTransform4f mTransform;
  CVector3f mScale;
  CVector3f x3c_;
  rstl::ncrc_ptr< CGraphicsTextureToken > mDensityMap;
  float x58_;
  rstl::optional_object< CColor4f > mColor; // or the fog's
  rstl::optional_object< float > x70_;      // or the fog's
  float mPriority;
};
CHECK_SIZEOF(SVolumetricFogRegionParams, 0x80);

// All regions, by their handles. The names of the fields are guesses.
struct SVolumetricFogRegionData {
  static const uint kNoRegion = 0xffffffff;

  template < typename T >
  using TVector = rstl::vector< T, rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > >;

  SVolumetricFogRegionData();
  ~SVolumetricFogRegionData();

  rstl::bit_vector< TVector< uint > > mActive;
  TVector< CAABox > mBounds;
  TVector< uchar > mGroupIds;
  TVector< SVolumetricFogRegionParams > mParams;
  TVector< uint > mOrder; // by priority, those without a region last
};
CHECK_SIZEOF(SVolumetricFogRegionData, 0x58);
