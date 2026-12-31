#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Which animation a character plays, and how.
class CAnimPlaybackParms {
public:
  // The game inlines it; the parameters and the names of the fields are guesses.
  inline CAnimPlaybackParms(uint anim, bool loop)
  : mAnim(anim)
  , mBlendFactor(skBlendFactorDefault)
  , mRate(1.f)
  , mDuration(skDurationDefault)
  , mTimeOffset(skTimeOffsetDefault)
  , mSnap(false)
  , mLoop(loop)
  , x16_(false)
  , x17_(false)
  , mMirrored(false)
  , x19_(false)
  , x1a_(false)
  , x1b_(false)
  , x1c_(false)
  , mHasGridParameters(false)
  , x1e_(false)
  , mGridParameters(CVector2f::skZeroVector)
  , x28_(-1) {}

  // The same goes for this one.
  inline CAnimPlaybackParms(int anim, rstl::optional_object< CVector2f > gridParameters,
                            float duration = skDurationDefault)
  : mAnim(anim)
  , mBlendFactor(skBlendFactorDefault)
  , mRate(1.f)
  , mDuration(duration)
  , mTimeOffset(skTimeOffsetDefault)
  , mSnap(false)
  , mLoop(false)
  , x16_(false)
  , x17_(false)
  , mMirrored(false)
  , x19_(false)
  , x1a_(false)
  , x1b_(false)
  , x1c_(false)
  , mHasGridParameters(gridParameters.valid())
  , x1e_(false)
  , mGridParameters(gridParameters.valid() ? *gridParameters : CVector2f::skZeroVector)
  , x28_(-1) {}

  // The names are guesses.
  inline uint GetAnim() const { return mAnim; }
  inline void SetAnim(uint anim) { mAnim = anim; }
  inline void SetRate(float rate) { mRate = rate; }
  inline void SetLoop(bool loop) { mLoop = loop; }
  inline void SetSnap(bool snap) { mSnap = snap; }
  inline void SetMirrored(bool mirrored) { mMirrored = mirrored; }
  inline bool IsMirrored() const { return mMirrored; }
  inline void Set19(bool value) { x19_ = value; }
  inline void Set1a(bool value) { x1a_ = value; }
  inline void Set1c(bool value) { x1c_ = value; }
  inline void SetTimeOffset(float offset) { mTimeOffset = offset; }
  inline void SetGridParameters(const rstl::optional_object< CVector2f >& parameters) {
    mHasGridParameters = parameters.valid();
    mGridParameters = parameters.valid() ? *parameters : CVector2f::skZeroVector;
  }

  static const float skDurationDefault;
  static const float skTimeOffsetDefault;
  static const float skBlendFactorDefault;

private:
  friend class CChar;

  uint mAnim;
  float mBlendFactor;
  float mRate;
  float mDuration;
  float mTimeOffset;
  bool mSnap; // goes over to it at once
  bool mLoop;
  bool x16_;
  bool x17_;
  bool mMirrored;
  bool x19_;
  bool x1a_; // set for walking and running
  bool x1b_;
  bool x1c_;
  bool mHasGridParameters;
  bool x1e_;
  CVector2f mGridParameters;
  int x28_;
};
CHECK_SIZEOF(CAnimPlaybackParms, 0x2c);
