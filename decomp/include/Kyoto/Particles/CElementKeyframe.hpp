#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

namespace NParticle {
// What the keys of a curve follow. The enumerators' names are guesses.
enum EKeyframeTimeType {
  kKTT_Emitter = 0,
  kKTT_Particle = 1,
  kKTT_Input = 2, // another element
  kKTT_Line = 3   // along a swoosh or an electric arc
};
} // namespace NParticle

// In front of the keys in a file.
struct SKeyframeDataHeader {
  explicit SKeyframeDataHeader(CInputStream& in);

  NParticle::EKeyframeTimeType mTimeType;
  int x4_;
  bool mLoop;
  bool x9_;
  int mCount;
  float mLoopStart;
  float mStart; // these two only for an input
  float mRate;
};
CHECK_SIZEOF(SKeyframeDataHeader, 0x1c);

template < typename T >
class CElementKeyframeBase : public IElement {
public:
  typedef rstl::vector< T, rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > > TKeys;

  inline CElementKeyframeBase(NEvaluator::EValueType valueType, NEvaluator::EType type,
                              CInputStream& in)
  : IElement(valueType, type), mKeys(in) {}

  virtual NParticle::EKeyframeTimeType GetTimeSpace() const = 0;

protected:
  TKeys mKeys;
};

// The keys are spread over the whole swoosh.
template < typename T >
class CElementKeyframeWholeSwoosh : public CElementKeyframeBase< T > {
public:
  inline CElementKeyframeWholeSwoosh(NEvaluator::EValueType valueType, NEvaluator::EType type,
                                     CInputStream& in)
  : CElementKeyframeBase< T >(valueType, type, in) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, T& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  NParticle::EKeyframeTimeType GetTimeSpace() const override { return NParticle::kKTT_Particle; }
};

// Where a value is between the keys. The names are guesses: always inlined.
namespace NKeyframe {
inline int GetKey(float v, int count, float start, float rate) {
  const int key = int(rate * (v - start));
  return key < 0 ? 0 : (count > key ? key : count - 1);
}
inline float GetFraction(float v, int key, float start, float rate, float step) {
  return CMath::Clamp(0.f, rate * ((v - start) - step * float(key)), 1.f);
}
} // namespace NKeyframe

// The curve of another element's value.
struct SKeyframeInput {
  inline SKeyframeInput(bool loop, int count, float loopStart, float start, float rate)
  : mLoop(loop)
  , mCount(count)
  , mLoopStart(loopStart)
  , mStart(start)
  , mRate(rate)
  , mStep(1.f / rate) {}

  // Back to the loop's start after the last key.
  inline float Wrap(float v) const {
    if (mLoop) {
      const float end = mStart + mStep * float(mCount - 1);
      if (v >= end) {
        const float length = end - mLoopStart;
        v -= end;
        if (v >= length) {
          do {
            v -= length;
          } while (v >= length);
        }
        v = mLoopStart + v;
      }
    }
    return v;
  }
  inline int GetKey(float v) const { return NKeyframe::GetKey(v, mCount, mStart, mRate); }
  inline bool IsBetween(int key) const { return key >= 0 && mCount - 1 > key; }
  inline float GetFraction(float v, int key) const {
    return NKeyframe::GetFraction(v, key, mStart, mRate, mStep);
  }

  bool mLoop;
  int mCount;
  float mLoopStart;
  float mStart;
  float mRate; // keys per unit
  float mStep;
};
CHECK_SIZEOF(SKeyframeInput, 0x18);
