#pragma once

#include "Kyoto/Math/CMotionD.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CQuaternion;
class CTransform4f;

// A path through space. Things move along it by length or by time.
class CMotionSpline {
public:
  enum ESplineType {
    kST_CatmullRom,
    kST_BSpline,
    kST_Linear,
    kST_Bezier, // every third point is on the path
    kST_RoundedCatmullRom,
    kST_Invalid = -1,
  };

  CMotionSpline();
  CMotionSpline(bool closed, float maxTime, ESplineType type);
  virtual ~CMotionSpline();

  void Initialise(const rstl::vector< CVector3f >& points);
  void AddKnot(const CVector3f& position);
  void AddControlPoint(const CVector3f& position);
  void AddKnotAndControlPoint(const CVector3f& position);
  void ClearKnots(uint capacity);
  void ClearControlPoints(uint capacity);
  void ClearKnotsAndControlPoints(uint capacity);
  void SetKnotPosition(uint index, CVector3f position, bool recalculate);
  void SetControlPoint(uint index, CVector3f position, bool recalculate);
  void SetKnotAndControlPoint(uint index, const CVector3f& position, bool recalculate);
  void CalculateLength();

  float GetKnotTime(uint index) const;
  const CVector3f& GetKnotPosition(uint index) const;
  const CVector3f& GetControlPoint(uint index) const;
  const CVector3f& GetOriginalControlPoint(uint index) const;
  // Of several knots at the same place, the last one.
  uint GetKnotIndexByLength(float length) const;
  uint GetKnotIndexByTime(float time) const;
  float ConvertTimeToLength(float time) const;
  float ValidateLength(float length) const;
  uint ValidateKnotIndex(uint index) const;
  uint ValidateControlIndex(uint index) const;
  // The next knot that is farther along, -1 if there is none.
  int GetNextValidKnotLengthIndex(int index) const;
  // Where the path starts, now and before anything moved it.
  CVector3f GetOffset() const;
  CVector3f GetOriginalOffset() const;

  // Moves the original points to where mTransform says.
  void TransformSpline();
  void Offset(const CVector3f& offset);
  void Rotate(const CQuaternion& rotation, const CVector3f& pivot);
  void SetTransform(const CTransform4f& xf);

  CVector3f GetInterpolatedControlPointByIndex(uint index, float t) const;
  CVector3f GetInterpolatedSplinePointByTime(float time) const;
  CVector3f GetInterpolatedSplinePointByLength(float length) const;
  CVector3f GetInterpolatedSplinePointByLength_Linear(float length, uint index, uint count) const;
  CVector3f GetTangentByTime(float time) const;
  CVector3f GetTangentByLength(float length) const;
  CVector3f GetTangentByLength_Linear(uint index) const;
  CVector3f GetTangentByLengthFacingDir(float length, const CVector3f& direction) const;
  CVector3f GetAccelerationByTime(float time) const;
  CVector3f GetAccelerationByLength(float length) const;
  void GetPointAndTangentByTime(float time, CVector3f& point, CVector3f& tangent) const;
  void GetPointAndTangentByLength(float length, CVector3f& point, CVector3f& tangent) const;
  // Where the path comes closest to a place; of places as close, the one nearest to the start.
  float FindClosestLengthOnSpline(float start, const CVector3f& position) const;
  float FindClosestLengthOnSplineBetweenKnots(float start, const CVector3f& position, uint first, uint last) const;
  float GetShortestLengthAlongSpline(float from, float to) const;
  inline uint GetOriginalControlPointCount() const { return uint(mOriginalControlPoints.size()); }
  inline void SetClosed(bool closed) { mClosed = closed; }
  inline void SetType(ESplineType type) { mType = type; } // the names of these two are guesses

  // The game inlines these; the names are guesses.
  inline float GetLength() const { return mLength; }
  inline float GetMaxTime() const { return mMaxTime; }
  inline void SetMaxTime(float time) { mMaxTime = time; }
  inline bool IsClosed() const { return mClosed; }
  inline uint GetKnotCount() const { return uint(mKnots.size()); }
  inline uint GetControlPointCount() const { return uint(mControlPoints.size()); }
  inline ESplineType GetType() const { return mType; }
  inline float GetKnotLength(uint index) const { return mKnotLengths[ValidateKnotIndex(index)]; }

private:
  typedef rstl::reserved_vector< CVector3f, 4 > ControlPositions;

  // The four points that shape the part of the path after a knot.
  void FindControlPositions(int index, ControlPositions& points) const;
  float CatmullRomSegmentArcLength(uint index) const;
  float RoundedCatmullRomSegmentArcLength(uint index) const;
  float BSplineSegmentArcLength(uint index) const;
  float BezierSubdivideLength(const CVector3f& a, const CVector3f& b, const CVector3f& c, const CVector3f& d) const;
  float BezierSegmentArcLength(uint index) const;
  // Walks along a part in ten steps and keeps the step it found, as most callers move forward.
  float FindInterpolant(float length, uint index, const ControlPositions& points) const;
  float FindClosestLengthOnNonBezierSpline(float start, const CVector3f& position, uint first, uint last) const;
  float FindClosestLengthOnBezierSpline(float start, const CVector3f& position) const;

  rstl::vector< CVector3f > mOriginalControlPoints;
  rstl::vector< CVector3f > mOriginalKnots;
  rstl::vector< CVector3f > mControlPoints;
  rstl::vector< CVector3f > mKnots;
  rstl::vector< float > mKnotLengths; // from the start up to each knot
  CMotionD mTransform;
  float mLength;
  float mMaxTime;
  bool mClosed : 1;
  ESplineType mType;
  // Where FindInterpolant stopped the last time; the names are Prime 3's.
  mutable uint mCachedSegment; // -1 when something changed
  mutable CVector3f mCachedSegmentStart;
  mutable int mCachedStep;
  mutable float mCachedStepLength;
  mutable CVector3f mCachedStepStart;
  mutable float mCachedStepParameter;
};
CHECK_SIZEOF(CMotionSpline, 0xc8);
