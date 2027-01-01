#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A point the curve goes through, and how it gets there (A) and leaves (B). The names are Prime 3's.
class CMayaSplineKnot {
public:
  enum ETangentType {
    kTT_Linear,
    kTT_Flat,
    kTT_Smooth,
    kTT_Step,
    kTT_Clamped,
    kTT_Fixed,
    kTT_Invalid = -1,
  };

  CMayaSplineKnot(CInputStream& in);
  // The angles only count for fixed tangents.
  CMayaSplineKnot(float time, float amplitude, ETangentType typeA, ETangentType typeB,
                  const CAbsAngle& angleA = CAbsAngle::FromRadians(0.f),
                  const CAbsAngle& angleB = CAbsAngle::FromRadians(0.f));

  static void SkipInStream(CInputStream& in);
  void PutTo(COutputStream& out) const;
  void GetTangents(const CMayaSplineKnot* previous, const CMayaSplineKnot* next,
                   CVector2f& tangentA, CVector2f& tangentB) const;
  void CalculateTangents(const CMayaSplineKnot* previous, const CMayaSplineKnot* next) const;

  inline float GetTime() const { return mTime; }
  inline float GetAmplitude() const { return mAmplitude; }
  inline void ScaleAmplitude(float scale) { mAmplitude *= scale; } // the name is a guess
  inline void ScaleTime(float scale) { mTime *= scale; }           // the name is a guess
  inline ETangentType GetTangentTypeA() const { return ETangentType(mTangentTypeA); }
  inline ETangentType GetTangentTypeB() const { return ETangentType(mTangentTypeB); }
  inline void SetTangentTypeB(ETangentType type) {
    mTangentTypeB = type;
    mDirty = true;
  }

private:
  float mTime;
  float mAmplitude;
  mutable uint mTangentTypeA : 8;
  mutable uint mTangentTypeB : 8;
  mutable uint mDirty : 1;
  mutable CVector2f mCachedTangentA;
  mutable CVector2f mCachedTangentB;
};
CHECK_SIZEOF(CMayaSplineKnot, 0x1c);

// A curve over time as the Maya editor draws them. Prime 3 has the same class. Member names are guesses.
class CMayaSpline {
public:
  // What the curve does before its first and after its last knot.
  enum EInfinityType {
    kIT_Constant,
    kIT_Linear,
    kIT_Cycle,
    kIT_CycleRelative,
    kIT_Oscillate,
    kIT_Invalid = -1,
  };
  enum EClampMode {
    kCM_None,
    kCM_Clamp,
    kCM_Wrap,
  };
  // The part of the curve that was asked for last. Whoever asks can keep it for the next time.
  struct SCachedValues {
    bool mStep;
    short mKnotIndex;
    short mSegmentIndex;
    float mMinTime;
    float mHermiteCoefficients[4];

    inline SCachedValues() : mStep(false), mKnotIndex(-1), mSegmentIndex(-1), mMinTime(0.f) {}
  };
  typedef rstl::vector< CMayaSplineKnot, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >
      KnotVector;

  CMayaSpline();
  CMayaSpline(CInputStream& in, rstl::owned_memory_arena_allocator* arena);
  CMayaSpline(KnotVector&& knots, float minAmplitude, float maxAmplitude, EClampMode clampMode,
              EInfinityType preInfinity, EInfinityType postInfinity);
  CMayaSpline(const CMayaSpline& other);
  CMayaSpline(CMayaSpline&& other) = default;
  ~CMayaSpline();
  void operator=(const CMayaSpline& other);
  CMayaSpline& operator=(CMayaSpline&& other) = default;

  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  void AssignFromStream(CInputStream& in, rstl::owned_memory_arena_allocator* arena);
  void PutTo(COutputStream& out) const;

  static CMayaSpline BuildConstantSpline(float amplitude);
  static CMayaSpline BuildLinearSpline(float timeA, float amplitudeA, float timeB, float amplitudeB);
  // The text has the first infinity, the knots and the second infinity, with semicolons between them.
  static rstl::string SplineToText(const CMayaSpline& spline);
  static CMayaSpline TextToSpline(const rstl::string& text);

  float EvaluateAt(float time, SCachedValues* cache) const;
  float EvaluateAtUnclamped(float time, SCachedValues* cache) const;
  float EvaluateInfinities(float time, bool pre) const;
  float EvaluateHermite(float time, const SCachedValues& cache) const;
  // The knot at that time, or else the index the next one has.
  bool FindKnot(float time, int& index) const;
  void FindControlPoints(int index, rstl::reserved_vector< CVector2f, 4 >& points) const;
  void CalculateHermiteCoefficients(const rstl::reserved_vector< CVector2f, 4 >& points,
                                    float* coefficients) const;

  EInfinityType GetPreInfinity() const;
  EInfinityType GetPostInfinity() const;
  void SetClampMode(EClampMode mode);
  const KnotVector& GetKnots() const;
  int GetKnotCount() const;
  float GetMaxTime() const;
  float GetMinTime() const;
  float GetDuration() const;
  // The game inlines these; the names are guesses.
  inline float GetMinAmplitude() const { return mMinAmplitude; }
  inline float GetMaxAmplitude() const { return mMaxAmplitude; }
  inline EClampMode GetClampMode() const { return EClampMode(mClampMode); }
  inline void SetAmplitudeRange(float min, float max) {
    mMinAmplitude = min;
    mMaxAmplitude = max;
  }

  // The times at which the curve has an amplitude.
  void SolveSegment(float amplitude, uint index, rstl::reserved_vector< float, 3 >& times) const;
  void FindSolutions(float amplitude, rstl::reserved_vector< float, 8 >& times) const;
  bool FindFirstSolution(float amplitude, float& time) const;
  bool FindLastSolution(float amplitude, float& time) const;
  // Of a flat segment they keep only the start, or only the end.
  rstl::reserved_vector< float, 8 >
  FindForwardSolutions(const rstl::reserved_vector< float, 8 >& times) const;
  rstl::reserved_vector< float, 8 >
  FindBackwardSolutions(const rstl::reserved_vector< float, 8 >& times) const;
  bool IsSegmentFlat(int index) const;

  // Pairs of a time and the amplitude there.
  void FindSegmentMaximaAndMinima(uint index,
                                  rstl::reserved_vector< rstl::pair< float, float >, 2 >& points) const;
  void FindMaximaAndMinima(rstl::reserved_vector< rstl::pair< float, float >, 32 >& points) const;
  rstl::pair< float, float > FindMaximumAmplitude() const;

private:
  // Two knots closer than this become a step, and more of them go away; false if there were any.
  bool RepairInvalidKnots(float minDistance);

  KnotVector mKnots;
  float mMinAmplitude;
  float mMaxAmplitude;
  signed char mPreInfinity;
  signed char mPostInfinity;
  signed char mClampMode;
};
CHECK_SIZEOF(CMayaSpline::SCachedValues, 0x1c);
CHECK_SIZEOF(CMayaSpline, 0x38);

// Splines read one by one take no arena.
inline CMayaSpline cinput_stream_helper(const TType< CMayaSpline >&, CInputStream& in) {
  return CMayaSpline(in, nullptr);
}
