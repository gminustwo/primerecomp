#include "Kyoto/Math/CMayaSpline.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/Basics/TTokenSet.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

// Built in rstl/algorithm_instances.cpp.
extern template void rstl::sort< float* >(float* first, float* last);
extern template void rstl::sort< rstl::pair< float, float >* >(rstl::pair< float, float >* first,
                                                               rstl::pair< float, float >* last);

static const float kFltMax = 3.4028235e+38f;
static const float kFltEpsilon = 1.1920929e-07f;
// Times and amplitudes this close together are the same.
static const float kSameDistance = 0.002f;
static const float kSameAmplitude = 0.00001f;
static const float kFlatTangent = 1.7453293e-07f;
// In place of the slope of a line that goes straight up.
static const float kSteepSlope = 5729578.f;
static const float kThird = 1.f / 3.f;

static const TTokenSet< CMayaSpline::EInfinityType >::SToken kInfinityTokens[] = {
    {"constant", CMayaSpline::kIT_Constant},
    {"linear", CMayaSpline::kIT_Linear},
    {"cycle", CMayaSpline::kIT_Cycle},
    {"cyclerelative", CMayaSpline::kIT_CycleRelative},
    {"oscillate", CMayaSpline::kIT_Oscillate},
    {nullptr, CMayaSpline::kIT_Invalid},
};
static const TTokenSet< CMayaSplineKnot::ETangentType >::SToken kTangentTokens[] = {
    {"linear", CMayaSplineKnot::kTT_Linear},
    {"flat", CMayaSplineKnot::kTT_Flat},
    {"smooth", CMayaSplineKnot::kTT_Smooth},
    {"step", CMayaSplineKnot::kTT_Step},
    {"clamped", CMayaSplineKnot::kTT_Clamped},
    {"fixed", CMayaSplineKnot::kTT_Fixed},
    {nullptr, CMayaSplineKnot::kTT_Invalid},
};
static constexpr TTokenSet< CMayaSpline::EInfinityType > kInfinityTypes(kInfinityTokens);
static constexpr TTokenSet< CMayaSplineKnot::ETangentType > kTangentTypes(kTangentTokens);

struct KnotSorter {
  inline bool operator()(const CMayaSplineKnot& a, const CMayaSplineKnot& b) const {
    return a.GetTime() < b.GetTime();
  }
};

static inline bool IsClose(float a, float b, float epsilon) {
  return __builtin_fabsf(a - b) < epsilon;
}

static inline CVector2f FixedTangent(const CAbsAngle& angle) {
  const float x = 3.f * cosf(angle.AsRadians());
  return CVector2f(x, 3.f * sinf(angle.AsRadians()));
}

CMayaSplineKnot::CMayaSplineKnot(CInputStream& in)
: mTime(in.ReadReal32())
, mAmplitude(in.ReadReal32())
, mTangentTypeA(in.ReadUint8())
, mTangentTypeB(in.ReadUint8())
, mDirty(true)
, mCachedTangentA(0.f, 0.f)
, mCachedTangentB(0.f, 0.f) {
  if (mTangentTypeA == kTT_Fixed) {
    mCachedTangentA = CVector2f(in);
  }
  if (mTangentTypeB == kTT_Fixed) {
    mCachedTangentB = CVector2f(in);
  }
}

void CMayaSplineKnot::SkipInStream(CInputStream& in) { CMayaSplineKnot knot(in); }

void CMayaSplineKnot::PutTo(COutputStream& out) const {
  out.WriteReal32(mTime);
  out.WriteReal32(mAmplitude);
  out.WriteUint8(mTangentTypeA);
  out.WriteUint8(mTangentTypeB);
  if (mTangentTypeA == kTT_Fixed) {
    out.WriteReal32(mCachedTangentA.GetX());
    out.WriteReal32(mCachedTangentA.GetY());
  }
  if (mTangentTypeB == kTT_Fixed) {
    out.WriteReal32(mCachedTangentB.GetX());
    out.WriteReal32(mCachedTangentB.GetY());
  }
}

CMayaSplineKnot::CMayaSplineKnot(float time, float amplitude, ETangentType typeA,
                                 ETangentType typeB, const CAbsAngle& angleA,
                                 const CAbsAngle& angleB)
: mTime(time)
, mAmplitude(amplitude)
, mTangentTypeA(typeA)
, mTangentTypeB(typeB)
, mDirty(true)
, mCachedTangentA(0.f, 0.f)
, mCachedTangentB(0.f, 0.f) {
  if (typeA == kTT_Fixed) {
    mCachedTangentA = FixedTangent(angleA);
  }
  if (typeB == kTT_Fixed) {
    mCachedTangentB = FixedTangent(angleB);
  }
}

void CMayaSplineKnot::GetTangents(const CMayaSplineKnot* previous, const CMayaSplineKnot* next,
                                  CVector2f& tangentA, CVector2f& tangentB) const {
  if (mDirty) {
    CalculateTangents(previous, next);
  }
  tangentA = mCachedTangentA;
  tangentB = mCachedTangentB;
}

// Makes it one long and never straight up or backward.
void ValidateTangent(CVector2f& tangent) {
  if (tangent.GetX() < 0.f) {
    tangent.SetX(0.f);
  }
  const float magnitude = tangent.Magnitude();
  if (!IsClose(magnitude, 0.f, kFlatTangent)) {
    tangent /= magnitude;
  }
  if (IsClose(tangent.GetX(), 0.f, kFlatTangent) && !IsClose(tangent.GetY(), 0.f, kFlatTangent)) {
    tangent.SetX(0.0001f);
    tangent.SetY(kSteepSlope * 0.0001f * (tangent.GetY() < 0.f ? -1.f : 1.f));
  }
}

void CMayaSplineKnot::CalculateTangents(const CMayaSplineKnot* previous,
                                        const CMayaSplineKnot* next) const {
  mDirty = false;
  bool smooth = false;
  // A clamped tangent is flat beside a knot of about the same amplitude, or else smooth.
  if (previous != nullptr && mTangentTypeA == kTT_Clamped) {
    const float before = __builtin_fabsf(previous->mAmplitude - mAmplitude);
    const float after = next != nullptr ? __builtin_fabsf(next->mAmplitude - mAmplitude) : before;
    if (before <= 0.05f || after <= 0.05f) {
      mTangentTypeA = kTT_Flat;
    }
  }
  switch (mTangentTypeA) {
  case kTT_Linear:
    if (previous == nullptr) {
      mCachedTangentA = CVector2f(1.f, 0.f);
    } else {
      mCachedTangentA = CVector2f(mTime - previous->mTime, mAmplitude - previous->mAmplitude);
    }
    break;
  case kTT_Flat:
    if (previous != nullptr) {
      mCachedTangentA = CVector2f(mTime - previous->mTime, 0.f);
    } else if (next != nullptr) {
      mCachedTangentA = CVector2f(next->mTime - mTime, 0.f);
    } else {
      mCachedTangentA = CVector2f(0.f, 0.f);
    }
    break;
  case kTT_Step:
    mCachedTangentA = CVector2f(1.f, 0.f);
    break;
  case kTT_Clamped:
    mTangentTypeA = kTT_Smooth;
    [[fallthrough]];
  case kTT_Smooth:
    smooth = true;
    break;
  }

  if (next != nullptr && mTangentTypeB == kTT_Clamped) {
    const float after = __builtin_fabsf(next->mAmplitude - mAmplitude);
    const float before =
        previous != nullptr ? __builtin_fabsf(previous->mAmplitude - mAmplitude) : after;
    if (after <= 0.05f || before <= 0.05f) {
      mTangentTypeB = kTT_Flat;
    }
  }
  switch (mTangentTypeB) {
  case kTT_Linear:
    if (next == nullptr) {
      mCachedTangentB = CVector2f(1.f, 0.f);
    } else {
      mCachedTangentB = CVector2f(next->mTime - mTime, next->mAmplitude - mAmplitude);
    }
    break;
  case kTT_Flat:
    if (next != nullptr) {
      mCachedTangentB = CVector2f(next->mTime - mTime, 0.f);
    } else if (previous != nullptr) {
      mCachedTangentB = CVector2f(mTime - previous->mTime, 0.f);
    } else {
      mCachedTangentB = CVector2f(0.f, 0.f);
    }
    break;
  case kTT_Step:
    mCachedTangentB = CVector2f(1.f, 0.f);
    break;
  case kTT_Clamped:
    mTangentTypeB = kTT_Smooth;
    [[fallthrough]];
  case kTT_Smooth:
    smooth = true;
    break;
  }

  if (smooth) {
    CVector2f tangentA(1.f, 0.f);
    CVector2f tangentB(1.f, 0.f);
    if (previous == nullptr && next != nullptr) {
      tangentA = tangentB = CVector2f(next->mTime - mTime, next->mAmplitude - mAmplitude);
    } else if (previous != nullptr && next == nullptr) {
      tangentA = tangentB = CVector2f(mTime - previous->mTime, mAmplitude - previous->mAmplitude);
    } else if (previous != nullptr && next != nullptr) {
      const float time = next->mTime - previous->mTime;
      const float amplitude = next->mAmplitude - previous->mAmplitude;
      const float slope =
          time < 0.0001f ? (amplitude > 0.f ? kSteepSlope : -kSteepSlope) : amplitude / time;
      float timeAfter = next->mTime - mTime;
      float timeBefore = mTime - previous->mTime;
      float amplitudeAfter = slope * timeAfter;
      float amplitudeBefore = slope * timeBefore;
      if (timeAfter < 0.0001f) {
        amplitudeAfter = slope;
        timeAfter = 0.f;
      }
      if (timeBefore < 0.0001f) {
        amplitudeBefore = slope;
        timeBefore = 0.f;
      }
      tangentA = CVector2f(timeAfter, amplitudeAfter);
      tangentB = CVector2f(timeBefore, amplitudeBefore);
    }
    if (mTangentTypeA == kTT_Smooth) {
      mCachedTangentA = tangentA;
    }
    if (mTangentTypeB == kTT_Smooth) {
      mCachedTangentB = tangentB;
    }
  }
  ValidateTangent(mCachedTangentA);
  ValidateTangent(mCachedTangentB);
}

CMayaSpline::CMayaSpline(CInputStream& in, rstl::owned_memory_arena_allocator* arena)
: mKnots(rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >(arena)) {
  mKnots.push_back(in, rstl::false_type());
  mMinAmplitude = in.ReadReal32();
  mMaxAmplitude = in.ReadReal32();
  mPreInfinity = in.ReadUint8();
  mPostInfinity = in.ReadUint8();
  mClampMode = in.ReadUint8();
  RepairInvalidKnots(kSameDistance);
}

bool CMayaSpline::RepairInvalidKnots(float minDistance) {
  if (mKnots.size() < 2) {
    return true;
  }
  bool valid = true;
  KnotVector::iterator it = mKnots.begin();
  while (it != mKnots.end()) {
    const KnotVector::iterator next = it + 1;
    if (next != mKnots.end() && next->GetTime() - it->GetTime() < minDistance) {
      it->SetTangentTypeB(CMayaSplineKnot::kTT_Step);
      valid = false;
      KnotVector::iterator after = next + 1;
      while (after != mKnots.end() && after->GetTime() - next->GetTime() < minDistance) {
        mKnots.erase(next, after);
        after = next + 1;
      }
    }
    it = next;
  }
  return valid;
}

rstl::memory_description CMayaSpline::CalculateAllocatedMemorySize(CInputStream& in) {
  const uint count = in.ReadUint32();
  for (uint i = 0; i < count; ++i) {
    CMayaSplineKnot::SkipInStream(in);
  }
  in.ReadReal32();
  in.ReadReal32();
  in.ReadUint8();
  in.ReadUint8();
  in.ReadUint8();
  return rstl::memory_description::of< CMayaSplineKnot >(count);
}

CMayaSpline::CMayaSpline(const CMayaSpline& other)
: mKnots(other.mKnots)
, mMinAmplitude(other.mMinAmplitude)
, mMaxAmplitude(other.mMaxAmplitude)
, mPreInfinity(other.mPreInfinity)
, mPostInfinity(other.mPostInfinity)
, mClampMode(other.mClampMode) {
  RepairInvalidKnots(kSameDistance);
}

CMayaSpline::~CMayaSpline() {}

void CMayaSpline::PutTo(COutputStream& out) const {
  mKnots.PutTo(out);
  out.WriteReal32(mMinAmplitude);
  out.WriteReal32(mMaxAmplitude);
  out.WriteUint8(mPreInfinity);
  out.WriteUint8(mPostInfinity);
  out.WriteUint8(mClampMode);
}

void CMayaSpline::operator=(const CMayaSpline& other) {
  this->~CMayaSpline();
  new (static_cast< void* >(this)) CMayaSpline(other);
}

void CMayaSpline::AssignFromStream(CInputStream& in, rstl::owned_memory_arena_allocator* arena) {
  this->~CMayaSpline();
  new (static_cast< void* >(this)) CMayaSpline(in, arena);
}

CMayaSpline::CMayaSpline(KnotVector&& knots, float minAmplitude, float maxAmplitude,
                         EClampMode clampMode, EInfinityType preInfinity,
                         EInfinityType postInfinity)
: mKnots(rstl::move(knots))
, mMinAmplitude(minAmplitude)
, mMaxAmplitude(maxAmplitude)
, mPreInfinity(preInfinity)
, mPostInfinity(postInfinity)
, mClampMode(clampMode) {
  rstl::sort(mKnots.begin(), mKnots.end(), KnotSorter());
  RepairInvalidKnots(kSameDistance);
}

CMayaSpline::CMayaSpline()
: mMinAmplitude(-kFltMax)
, mMaxAmplitude(kFltMax)
, mPreInfinity(kIT_Constant)
, mPostInfinity(kIT_Constant)
, mClampMode(kCM_None) {}

float CMayaSpline::EvaluateHermite(float time, const SCachedValues& cache) const {
  const float t = time - cache.mMinTime;
  return cache.mHermiteCoefficients[3] +
         t * (cache.mHermiteCoefficients[2] +
              t * (t * cache.mHermiteCoefficients[0] + cache.mHermiteCoefficients[1]));
}

float CMayaSpline::EvaluateInfinities(float time, bool pre) const {
  const int count = mKnots.size();
  if (count == 0) {
    return 0.f;
  }

  const int last = count - 1;
  const float startTime = mKnots[0].GetTime();
  const float endTime = mKnots[last].GetTime();
  if (IsClose(endTime, startTime, kSameAmplitude)) {
    return mKnots[0].GetAmplitude();
  }

  const float duration = endTime - startTime;
  double whole;
  const float rest = modf((time - (time > endTime ? endTime : startTime)) / duration, &whole);
  float at = duration * __builtin_fabsf(rest);
  whole = __builtin_fabsf(float(whole)) + 1.f;
  const float cycles = whole;

  if (pre) {
    if (mPreInfinity == kIT_Cycle || mPreInfinity == kIT_CycleRelative) {
      at = endTime - at;
    } else if (mPreInfinity == kIT_Linear) {
      CVector2f tangentA(0.f, 0.f);
      CVector2f tangentB(0.f, 0.f);
      mKnots[0].GetTangents(nullptr, &mKnots[1], tangentA, tangentB);
      const float amplitude = mKnots[0].GetAmplitude();
      if (IsClose(tangentA.GetX(), 0.f, kFlatTangent)) {
        return amplitude;
      }
      return amplitude - (startTime - time) * tangentA.GetY() / tangentA.GetX();
    } else if (mPreInfinity == kIT_Oscillate) {
      at = IsClose(fmodf(cycles, 2.f), 0.f, kSameAmplitude) ? endTime - at : startTime + at;
    }
  } else {
    if (mPostInfinity == kIT_Cycle || mPostInfinity == kIT_CycleRelative) {
      at = startTime + at;
    } else if (mPostInfinity == kIT_Linear) {
      CVector2f tangentA(0.f, 0.f);
      CVector2f tangentB(0.f, 0.f);
      mKnots[last].GetTangents(last > 0 ? &mKnots[last - 1] : nullptr, nullptr, tangentA, tangentB);
      const float amplitude = mKnots[last].GetAmplitude();
      if (IsClose(tangentB.GetX(), 0.f, kFlatTangent)) {
        return amplitude;
      }
      return amplitude + (time - endTime) * tangentB.GetY() / tangentB.GetX();
    } else if (mPostInfinity == kIT_Oscillate) {
      at = IsClose(fmodf(cycles, 2.f), 0.f, kSameAmplitude) ? startTime + at : endTime - at;
    }
  }

  const float amplitude = EvaluateAt(at, nullptr);
  if (pre) {
    if (mPreInfinity == kIT_CycleRelative) {
      return amplitude - cycles * (mKnots[last].GetAmplitude() - mKnots[0].GetAmplitude());
    }
  } else if (mPostInfinity == kIT_CycleRelative) {
    return amplitude + cycles * (mKnots[last].GetAmplitude() - mKnots[0].GetAmplitude());
  }
  return amplitude;
}

float CMayaSpline::EvaluateAt(float time, SCachedValues* cache) const {
  const float amplitude = EvaluateAtUnclamped(time, cache);
  switch (mClampMode) {
  case kCM_Clamp:
    return CMath::Clamp(mMinAmplitude, amplitude, mMaxAmplitude);
  case kCM_Wrap: {
    const float min = mMinAmplitude;
    const float max = mMaxAmplitude;
    const float range = max - min;
    if (!(range > 0.f)) {
      return min;
    }
    if (amplitude > max + kFltEpsilon) {
      return amplitude - range * float(int((amplitude - max) / range) + 1);
    }
    if (amplitude < min - kFltEpsilon) {
      return amplitude + range * float(__builtin_abs(int((amplitude - min) / range)) + 1);
    }
    return amplitude;
  }
  default:
    return amplitude;
  }
}

bool CMayaSpline::FindKnot(float time, int& index) const {
  index = 0;
  if (mKnots.empty()) {
    return false;
  }
  int low = 0;
  int high = mKnots.size() - 1;
  do {
    const int middle = (high + low) >> 1;
    const float knotTime = mKnots[middle].GetTime();
    if (knotTime > time) {
      high = middle - 1;
    } else if (knotTime < time) {
      low = middle + 1;
    } else {
      index = middle;
      return true;
    }
  } while (low <= high);
  index = low;
  return false;
}

float CMayaSpline::EvaluateAtUnclamped(float time, SCachedValues* cache) const {
  if (mKnots.empty()) {
    return 0.f;
  }

  SCachedValues ownValues;
  SCachedValues& values = cache != nullptr ? *cache : ownValues;
  if (mKnots[0].GetTime() > time) {
    return mPreInfinity == kIT_Constant ? mKnots[0].GetAmplitude() : EvaluateInfinities(time, true);
  }
  const int last = mKnots.size() - 1;
  if (mKnots[last].GetTime() < time) {
    return mPostInfinity == kIT_Constant ? mKnots[last].GetAmplitude()
                                         : EvaluateInfinities(time, false);
  }

  // Often it is the segment next to the last one.
  int next = -1;
  bool found = false;
  const int cached = values.mKnotIndex;
  if (cached != -1) {
    if (cached < last && mKnots[cached].GetTime() < time) {
      const float nextTime = mKnots[cached + 1].GetTime();
      if (nextTime == time) {
        values.mKnotIndex = cached + 1;
        return mKnots[values.mKnotIndex].GetAmplitude();
      }
      if (nextTime > time) {
        next = cached + 1;
        found = true;
      }
    } else if (cached > 0 && mKnots[cached].GetTime() > time) {
      const float previousTime = mKnots[cached - 1].GetTime();
      if (previousTime == time) {
        values.mKnotIndex = cached - 1;
        return mKnots[values.mKnotIndex].GetAmplitude();
      }
      if (previousTime < time) {
        next = cached;
        found = true;
      }
    }
  }
  if (!found && FindKnot(time, next)) {
    if (next == 0) {
      values.mKnotIndex = 0;
      return mKnots[0].GetAmplitude();
    }
    if (next == mKnots.size()) {
      values.mKnotIndex = 0;
      return mKnots[last].GetAmplitude();
    }
  }

  const int segment = next - 1;
  if (segment != values.mSegmentIndex) {
    values.mKnotIndex = segment;
    values.mSegmentIndex = segment;
    if (mKnots[values.mKnotIndex].GetTangentTypeB() == CMayaSplineKnot::kTT_Step) {
      values.mStep = true;
    } else {
      values.mStep = false;
      rstl::reserved_vector< CVector2f, 4 > points;
      FindControlPoints(values.mKnotIndex, points);
      CalculateHermiteCoefficients(points, values.mHermiteCoefficients);
      values.mMinTime = points[0].GetX();
    }
  }
  if (values.mStep) {
    return mKnots[values.mKnotIndex].GetAmplitude();
  }
  return EvaluateHermite(time, values);
}

void CMayaSpline::FindControlPoints(int index, rstl::reserved_vector< CVector2f, 4 >& points) const {
  const CMayaSplineKnot& knot = mKnots[index];
  points.push_back(CVector2f(knot.GetTime(), knot.GetAmplitude()));
  CVector2f tangentA(0.f, 0.f);
  CVector2f tangentB(0.f, 0.f);
  knot.GetTangents(index - 1 >= 0 ? &mKnots[index - 1] : nullptr,
                   index + 1 < mKnots.size() ? &mKnots[index + 1] : nullptr, tangentA, tangentB);
  const CVector2f away = tangentB * kThird;
  points.push_back(CVector2f(points[0].GetX() + away.GetX(), points[0].GetY() + away.GetY()));

  const int nextIndex = index + 1;
  const CMayaSplineKnot& next = mKnots[nextIndex];
  CVector2f nextTangentA(0.f, 0.f);
  CVector2f nextTangentB(0.f, 0.f);
  next.GetTangents(nextIndex - 1 >= 0 ? &mKnots[nextIndex - 1] : nullptr,
                   nextIndex + 1 < mKnots.size() ? &mKnots[nextIndex + 1] : nullptr, nextTangentA,
                   nextTangentB);
  const CVector2f end(next.GetTime(), next.GetAmplitude());
  const CVector2f toward = nextTangentA * kThird;
  points.push_back(CVector2f(end.GetX() - toward.GetX(), end.GetY() - toward.GetY()));
  points.push_back(end);
}

void CMayaSpline::CalculateHermiteCoefficients(const rstl::reserved_vector< CVector2f, 4 >& points,
                                               float* coefficients) const {
  float slopeA = kSteepSlope;
  if (!IsClose(points[1].GetX(), points[0].GetX(), kFlatTangent)) {
    slopeA = (points[1].GetY() - points[0].GetY()) / (points[1].GetX() - points[0].GetX());
  }
  float slopeB = kSteepSlope;
  if (!IsClose(points[3].GetX(), points[2].GetX(), kFlatTangent)) {
    slopeB = (points[3].GetY() - points[2].GetY()) / (points[3].GetX() - points[2].GetX());
  }
  const float time = points[3].GetX() - points[0].GetX();
  const float amplitude = points[3].GetY() - points[0].GetY();
  const float invTimeSq = 1.f / (time * time);
  const float amplitudeA = time * slopeA;
  const float amplitudeB = time * slopeB;
  coefficients[0] = invTimeSq * (amplitudeA + amplitudeB - amplitude - amplitude) / time;
  coefficients[1] =
      invTimeSq * (amplitude + (amplitude + amplitude) - amplitudeA - amplitudeA - amplitudeB);
  coefficients[2] = slopeA;
  coefficients[3] = points[0].GetY();
}

CMayaSpline CMayaSpline::BuildConstantSpline(float amplitude) {
  KnotVector knots(1, CMayaSplineKnot(0.f, amplitude, CMayaSplineKnot::kTT_Smooth,
                                      CMayaSplineKnot::kTT_Smooth));
  return CMayaSpline(rstl::move(knots), amplitude, amplitude, kCM_None, kIT_Constant, kIT_Constant);
}

CMayaSpline CMayaSpline::BuildLinearSpline(float timeA, float amplitudeA, float timeB,
                                           float amplitudeB) {
  KnotVector knots;
  knots.reserve(2);
  knots.push_back(CMayaSplineKnot(timeA, amplitudeA, CMayaSplineKnot::kTT_Smooth,
                                  CMayaSplineKnot::kTT_Smooth));
  knots.push_back(CMayaSplineKnot(timeB, amplitudeB, CMayaSplineKnot::kTT_Smooth,
                                  CMayaSplineKnot::kTT_Smooth));
  return CMayaSpline(rstl::move(knots), amplitudeA, amplitudeB, kCM_None, kIT_Constant,
                     kIT_Constant);
}

CMayaSpline::EInfinityType CMayaSpline::GetPreInfinity() const { return EInfinityType(mPreInfinity); }

CMayaSpline::EInfinityType CMayaSpline::GetPostInfinity() const {
  return EInfinityType(mPostInfinity);
}

const CMayaSpline::KnotVector& CMayaSpline::GetKnots() const { return mKnots; }

void CMayaSpline::SetClampMode(EClampMode mode) { mClampMode = mode; }

rstl::string CMayaSpline::SplineToText(const CMayaSpline& spline) {
  rstl::string text("");
  text += rstl::string_l(kInfinityTypes.GetNameByToken(spline.GetPreInfinity())) + "; ";
  for (KnotVector::const_iterator it = spline.mKnots.begin(); it != spline.mKnots.end(); ++it) {
    text += rstl::string_l(kTangentTypes.GetNameByToken(it->GetTangentTypeA())) + ", ";
    text += CStringExtras::CreateFromReal(it->GetTime(), 6) + ", ";
    text += CStringExtras::CreateFromReal(it->GetAmplitude(), 6) + ", ";
    text += rstl::string_l(kTangentTypes.GetNameByToken(it->GetTangentTypeB()));

    CVector2f tangentA(0.f, 0.f);
    CVector2f tangentB(0.f, 0.f);
    it->GetTangents(it == spline.mKnots.begin() ? nullptr : (it - 1).get_pointer(),
                    it + 1 == spline.mKnots.end() ? nullptr : (it + 1).get_pointer(), tangentA,
                    tangentB);
    if (it->GetTangentTypeA() == CMayaSplineKnot::kTT_Fixed) {
      const CAbsAngle angle = CAbsAngle::FromRadians(atan2f(tangentA.GetY(), tangentA.GetX()));
      text += ", " + CStringExtras::CreateFromReal(angle.AsDegrees(), 6);
    }
    if (it->GetTangentTypeB() == CMayaSplineKnot::kTT_Fixed) {
      const CAbsAngle angle = CAbsAngle::FromRadians(atan2f(tangentB.GetY(), tangentB.GetX()));
      text += ", " + CStringExtras::CreateFromReal(angle.AsDegrees(), 6);
    }
    text += "; ";
  }
  text += kInfinityTypes.GetNameByToken(spline.GetPostInfinity());
  return text;
}

CMayaSpline CMayaSpline::TextToSpline(const rstl::string& text) {
  typedef rstl::vector< rstl::string > Strings;
  const Strings parts = CStringExtras::TokenizeString(text, ";", 0);
  KnotVector knots;
  knots.reserve(ulong(long(parts.size())));

  // Whatever is missing keeps its default.
  EInfinityType preInfinity = kIT_Constant;
  EInfinityType postInfinity = kIT_Constant;
  Strings::const_iterator part = parts.begin();
  if (part != parts.end()) {
    const EInfinityType type =
        kInfinityTypes.GetTokenByName(CStringExtras::TrimLeftRight(*part).data());
    if (type != kIT_Invalid) {
      preInfinity = type;
      ++part;
    }
  }
  for (; part != parts.end(); ++part) {
    const EInfinityType type =
        kInfinityTypes.GetTokenByName(CStringExtras::TrimLeftRight(*part).data());
    if (type != kIT_Invalid) {
      postInfinity = type;
      break;
    }

    const Strings fields = CStringExtras::TokenizeString(*part, ",", 0);
    Strings::const_iterator field = fields.begin();
    CMayaSplineKnot::ETangentType typeA = CMayaSplineKnot::kTT_Smooth;
    CMayaSplineKnot::ETangentType typeB = CMayaSplineKnot::kTT_Smooth;
    float time = 0.f;
    float amplitude = 0.f;
    CAbsAngle angleA = CAbsAngle::FromRadians(0.f);
    CAbsAngle angleB = CAbsAngle::FromRadians(0.f);
    if (field != fields.end()) {
      const CMayaSplineKnot::ETangentType token =
          kTangentTypes.GetTokenByName(CStringExtras::TrimLeftRight(*field).data());
      if (token != CMayaSplineKnot::kTT_Invalid) {
        typeA = token;
        ++field;
      }
    }
    if (field != fields.end()) {
      time = CStringExtras::ConvertToReal(CStringExtras::TrimLeftRight(*field));
      ++field;
    }
    if (field != fields.end()) {
      amplitude = CStringExtras::ConvertToReal(CStringExtras::TrimLeftRight(*field));
      ++field;
    }
    if (field != fields.end()) {
      const CMayaSplineKnot::ETangentType token =
          kTangentTypes.GetTokenByName(CStringExtras::TrimLeftRight(*field).data());
      if (token != CMayaSplineKnot::kTT_Invalid) {
        typeB = token;
        ++field;
      }
    }
    if (typeA == CMayaSplineKnot::kTT_Fixed && field != fields.end()) {
      angleA =
          CAbsAngle::FromDegrees(CStringExtras::ConvertToReal(CStringExtras::TrimLeftRight(*field)));
      ++field;
    }
    if (typeB == CMayaSplineKnot::kTT_Fixed && field != fields.end()) {
      angleB =
          CAbsAngle::FromDegrees(CStringExtras::ConvertToReal(CStringExtras::TrimLeftRight(*field)));
    }
    knots.push_back(CMayaSplineKnot(time, amplitude, typeA, typeB, angleA, angleB));
  }
  return CMayaSpline(rstl::move(knots), -kFltMax, kFltMax, kCM_None, preInfinity, postInfinity);
}

float CMayaSpline::GetMaxTime() const {
  return mKnots.empty() ? 0.f : mKnots[mKnots.size() - 1].GetTime();
}

float CMayaSpline::GetMinTime() const { return mKnots.empty() ? 0.f : mKnots[0].GetTime(); }

float CMayaSpline::GetDuration() const {
  return mKnots.empty() ? 0.f : GetMaxTime() - mKnots[0].GetTime();
}

int CMayaSpline::GetKnotCount() const { return mKnots.size(); }

// A computed time that is about at an end of its segment is put right there.
static inline float SnapToEnds(float time, float start, float end) {
  if (IsClose(time, start, kSameDistance)) {
    time = start;
  }
  if (IsClose(time, end, kSameDistance)) {
    time = end;
  }
  return time;
}

void CMayaSpline::SolveSegment(float amplitude, uint index,
                               rstl::reserved_vector< float, 3 >& times) const {
  if (mKnots[index].GetTangentTypeB() == CMayaSplineKnot::kTT_Step) {
    if (IsClose(mKnots[index].GetAmplitude(), amplitude, kSameDistance)) {
      times.push_back(mKnots[index].GetTime());
      times.push_back(mKnots[index + 1].GetTime());
    }
    return;
  }

  rstl::reserved_vector< CVector2f, 4 > points;
  FindControlPoints(index, points);
  float coefficients[4];
  CalculateHermiteCoefficients(points, coefficients);
  coefficients[3] -= amplitude;
  double roots[4];
  int count = CMath::SolveCubicDouble(coefficients[3], coefficients[2], coefficients[1],
                                      coefficients[0], roots, kFltEpsilon);
  const float start = mKnots[index].GetTime();
  const float end = mKnots[index + 1].GetTime();
  if (count < 0 && IsClose(mKnots[index].GetAmplitude(), amplitude, kSameDistance)) {
    count = 2;
    roots[0] = 0.0;
    roots[1] = end - start;
  }
  if (count > 0 && times.size() != times.capacity()) {
    for (int i = 0; i < count; ++i) {
      const float time = SnapToEnds(start + float(roots[i]), start, end);
      if (time >= start && time <= end) {
        times.push_back(time);
      }
    }
  }
  rstl::sort(times.begin(), times.end());
}

struct SSameTime {
  inline bool operator()(float a, float b) const { return IsClose(a, b, kSameDistance); }
};

void CMayaSpline::FindSolutions(float amplitude, rstl::reserved_vector< float, 8 >& times) const {
  if (mKnots.size() < 2) {
    return;
  }
  rstl::reserved_vector< float, 3 > segmentTimes;
  for (int i = 0; i < mKnots.size() - 1; ++i) {
    segmentTimes.clear();
    SolveSegment(amplitude, i, segmentTimes);
    for (int j = 0; j < segmentTimes.size(); ++j) {
      if (times.size() != times.capacity()) {
        times.push_back(segmentTimes[j]);
      }
    }
  }
  times.resize(rstl::unique(times.begin(), times.end(), SSameTime()) - times.begin(), 0.f);
}

rstl::reserved_vector< float, 8 >
CMayaSpline::FindForwardSolutions(const rstl::reserved_vector< float, 8 >& times) const {
  rstl::reserved_vector< float, 8 > result;
  for (int i = 0; i < times.size(); ++i) {
    const float time = times[i];
    for (int j = 0; j < mKnots.size() - 1; ++j) {
      const float start = mKnots[j].GetTime();
      const float end = mKnots[j + 1].GetTime();
      if (!IsClose(time, start, kSameDistance) && !IsClose(time, end, kSameDistance) &&
          !(time >= start && time <= end)) {
        continue;
      }
      if (!IsSegmentFlat(j)) {
        result.push_back(time);
        break;
      }
      if (!IsClose(time, mKnots[j].GetTime(), kSameDistance)) {
        break;
      }
      result.push_back(time);
      if (result.size() == result.capacity()) {
        break;
      }
    }
  }
  return result;
}

rstl::reserved_vector< float, 8 >
CMayaSpline::FindBackwardSolutions(const rstl::reserved_vector< float, 8 >& times) const {
  rstl::reserved_vector< float, 8 > result;
  for (int i = 0; i < times.size(); ++i) {
    const float time = times[i];
    for (int j = mKnots.size() - 2; j >= 0; --j) {
      const float start = mKnots[j].GetTime();
      const float end = mKnots[j + 1].GetTime();
      if (!IsClose(time, start, kSameDistance) && !IsClose(time, end, kSameDistance) &&
          !(time >= start && time <= end)) {
        continue;
      }
      if (!IsSegmentFlat(j)) {
        result.push_back(time);
        break;
      }
      if (!IsClose(time, mKnots[j + 1].GetTime(), kSameDistance)) {
        break;
      }
      result.push_back(time);
    }
  }
  return result;
}

bool CMayaSpline::IsSegmentFlat(int index) const {
  if (index > mKnots.size() - 2) {
    return false;
  }

  // A tangent that would leave the range from 0 to 1 at its limits counts as flat.
  CVector2f tangentA(0.f, 0.f);
  CVector2f tangentB(0.f, 0.f);
  mKnots[index].GetTangents(nullptr, &mKnots[index + 1], tangentA, tangentB);
  if (IsClose(mKnots[index].GetAmplitude(), 0.f, kSameAmplitude) && tangentB.GetY() < 0.f) {
    tangentB.SetY(0.f);
  }
  if (IsClose(mKnots[index].GetAmplitude(), 1.f, kSameAmplitude) && tangentB.GetY() > 0.f) {
    tangentB.SetY(0.f);
  }
  CVector2f nextTangentA(0.f, 0.f);
  CVector2f nextTangentB(0.f, 0.f);
  mKnots[index + 1].GetTangents(&mKnots[index], nullptr, nextTangentA, nextTangentB);
  if (IsClose(mKnots[index + 1].GetAmplitude(), 0.f, kSameAmplitude) && nextTangentA.GetY() > 0.f) {
    nextTangentA.SetY(0.f);
  }
  if (IsClose(mKnots[index + 1].GetAmplitude(), 1.f, kSameAmplitude) && nextTangentA.GetY() < 0.f) {
    nextTangentA.SetY(0.f);
  }
  return mKnots[index].GetTangentTypeB() == CMayaSplineKnot::kTT_Step ||
         (IsClose(mKnots[index].GetAmplitude(), mKnots[index + 1].GetAmplitude(), kSameAmplitude) &&
          IsClose(tangentB.GetY(), 0.f, kFlatTangent) &&
          IsClose(nextTangentA.GetY(), 0.f, kFlatTangent));
}

void CMayaSpline::FindSegmentMaximaAndMinima(
    uint index, rstl::reserved_vector< rstl::pair< float, float >, 2 >& points) const {
  typedef rstl::pair< float, float > Point;
  const CMayaSplineKnot& knot = mKnots[index];
  if (knot.GetTangentTypeB() == CMayaSplineKnot::kTT_Step) {
    points.push_back(Point(knot.GetTime(), mKnots[index].GetAmplitude()));
    points.push_back(Point(mKnots[index + 1].GetTime(), mKnots[index].GetAmplitude()));
  } else if (knot.GetTangentTypeB() == CMayaSplineKnot::kTT_Linear) {
    points.push_back(Point(knot.GetTime(), mKnots[index].GetAmplitude()));
    points.push_back(Point(mKnots[index + 1].GetTime(), mKnots[index + 1].GetAmplitude()));
  } else {
    rstl::reserved_vector< CVector2f, 4 > controlPoints;
    FindControlPoints(index, controlPoints);
    float coefficients[4];
    CalculateHermiteCoefficients(controlPoints, coefficients);
    float roots[4];
    const uint count = CMath::SolveQuadratic(coefficients[0] * 3.f, coefficients[1] * 2.f,
                                             coefficients[2], roots);
    const float start = mKnots[index].GetTime();
    const float end = mKnots[index + 1].GetTime();
    for (uint i = 0; i < count; ++i) {
      const float time = SnapToEnds(start + roots[i], start, end);
      if (time >= start && time <= end) {
        points.push_back(Point(time, EvaluateAt(time, nullptr)));
      }
    }
    rstl::sort(points.begin(), points.end());
  }
}

void CMayaSpline::FindMaximaAndMinima(
    rstl::reserved_vector< rstl::pair< float, float >, 32 >& points) const {
  typedef rstl::pair< float, float > Point;
  if (mKnots.size() < 2) {
    return;
  }
  rstl::reserved_vector< Point, 2 > segmentPoints;
  for (int i = 0; i < mKnots.size() - 1; ++i) {
    segmentPoints.clear();
    FindSegmentMaximaAndMinima(i, segmentPoints);
    for (int j = 0; j < segmentPoints.size(); ++j) {
      if (points.size() != points.capacity()) {
        points.push_back(segmentPoints[j]);
      }
    }
  }

  // This leaves one point even when there was none.
  Point* last = points.begin();
  for (const Point* next = points.begin() + 1; next <= points.end() - 1; ++next) {
    if (!IsClose(next->first, last->first, kSameDistance)) {
      *++last = *next;
    }
  }
  points.resize(int(last - points.begin()) + 1, Point(0.f, 0.f));
}

bool CMayaSpline::FindFirstSolution(float amplitude, float& time) const {
  if (mKnots.size() < 2) {
    return false;
  }
  rstl::reserved_vector< float, 3 > times;
  for (int i = 0; i < mKnots.size() - 1; ++i) {
    times.clear();
    SolveSegment(amplitude, i, times);
    if (!times.empty()) {
      time = times[0];
      return true;
    }
  }
  return false;
}

bool CMayaSpline::FindLastSolution(float amplitude, float& time) const {
  if (mKnots.size() < 2) {
    return false;
  }
  rstl::reserved_vector< float, 3 > times;
  for (int i = mKnots.size() - 2; i >= 0; --i) {
    times.clear();
    SolveSegment(amplitude, i, times);
    if (!times.empty()) {
      time = times.back();
      break;
    }
  }
  return true; // the game's mistake: also when there was none
}

rstl::pair< float, float > CMayaSpline::FindMaximumAmplitude() const {
  rstl::pair< float, float > result(0.f, 0.f);
  if (mKnots.size() < 2) {
    return result;
  }
  rstl::reserved_vector< rstl::pair< float, float >, 2 > points;
  for (int i = 0; i < mKnots.size() - 1; ++i) {
    points.clear();
    FindSegmentMaximaAndMinima(i, points);
    for (int j = 0; j < points.size(); ++j) {
      const float amplitude = __builtin_fabsf(points[j].second);
      if (amplitude > result.second) {
        result = rstl::pair< float, float >(points[j].first, amplitude);
      }
    }
  }
  return result;
}

template void rstl::sort< CMayaSpline::KnotVector::iterator, KnotSorter >(
    CMayaSpline::KnotVector::iterator first, CMayaSpline::KnotVector::iterator last,
    const KnotSorter& cmp);
