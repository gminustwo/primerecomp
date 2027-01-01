#include "Kyoto/Math/CMotionSpline.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMotion.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

static const float kLengthEpsilon = 0.001f;
// Gauss-Legendre quadrature with five points; the names are guesses.
static const int kNodeCount = 5;
static const float kNodes[kNodeCount] = {0.5f, 0.769234657f, 0.230765343f, 0.953089952f, 0.0469100773f};
static const float kWeights[kNodeCount] = {0.568888902f, 0.478628665f, 0.478628665f, 0.236926883f, 0.236926883f};

CMotionSpline::CMotionSpline(bool closed, float maxTime, ESplineType type)
: mTransform(CMotionD::sIdentity)
, mLength(0.f)
, mMaxTime(maxTime)
, mClosed(closed)
, mType(type)
, mCachedSegment(uint(-1))
, mCachedSegmentStart(CVector3f::skZeroVector)
, mCachedStep(0)
, mCachedStepLength(0.f)
, mCachedStepStart(CVector3f::skZeroVector)
, mCachedStepParameter(0.f) {}

CMotionSpline::CMotionSpline()
: mTransform(CMotionD::sIdentity)
, mLength(0.f)
, mMaxTime(0.f)
, mClosed(false)
, mType(kST_Invalid)
, mCachedSegment(uint(-1))
, mCachedSegmentStart(CVector3f::skZeroVector)
, mCachedStep(0)
, mCachedStepLength(0.f)
, mCachedStepStart(CVector3f::skZeroVector)
, mCachedStepParameter(0.f) {}

CMotionSpline::~CMotionSpline() {}

void CMotionSpline::Initialise(const rstl::vector< CVector3f >& points) {
  ClearControlPoints(uint(points.size()));
  const int count = points.size();
  if (count == 2) {
    ClearKnotsAndControlPoints(uint(count));
    for (int i = 0; i < count; ++i) {
      AddKnotAndControlPoint(points[ulong(i)]);
    }
  } else {
    switch (mType) {
    case kST_CatmullRom:
    case kST_Linear:
    case kST_RoundedCatmullRom:
      ClearKnotsAndControlPoints(uint(count));
      for (int i = 0; i < count; ++i) {
        AddKnotAndControlPoint(points[ulong(i)]);
      }
      break;
    case kST_BSpline:
    case kST_Bezier:
      for (int i = 0; i < count; ++i) {
        AddControlPoint(points[ulong(i)]);
      }
      ClearKnots(uint(count));
      for (int i = 0; i < count; ++i) {
        AddKnot(GetInterpolatedControlPointByIndex(uint(i), 0.f));
      }
      break;
    default:
      break;
    }
  }
  CalculateLength();
}

void CMotionSpline::ClearControlPoints(uint capacity) {
  mOriginalControlPoints.clear();
  mControlPoints.clear();
  if (capacity != 0) {
    mOriginalControlPoints.reserve(capacity);
    mControlPoints.reserve(capacity);
  }
}

void CMotionSpline::ClearKnots(uint capacity) {
  mOriginalKnots.clear();
  mKnots.clear();
  mKnotLengths.clear();
  if (capacity != 0) {
    mOriginalKnots.reserve(capacity);
    mKnots.reserve(capacity);
    mKnotLengths.reserve(capacity);
  }
  mCachedSegment = uint(-1);
}

void CMotionSpline::ClearKnotsAndControlPoints(uint capacity) {
  ClearKnots(capacity);
  ClearControlPoints(capacity);
}

void CMotionSpline::AddKnotAndControlPoint(const CVector3f& position) {
  AddKnot(position);
  AddControlPoint(position);
}

void CMotionSpline::AddControlPoint(const CVector3f& position) {
  mOriginalControlPoints.push_back(position);
  mControlPoints.push_back(position);
}

void CMotionSpline::AddKnot(const CVector3f& position) {
  mOriginalKnots.push_back(position);
  mKnots.push_back(position);
}

CVector3f CMotionSpline::GetInterpolatedControlPointByIndex(uint index, float t) const {
  const uint count = GetControlPointCount();
  if (count != 0) {
    t = CMath::Clamp(0.f, t, 1.f);
    if (count == 1) {
      return mControlPoints[0];
    }
    if (count == 2) {
      const CVector3f from = mControlPoints[index];
      const CVector3f to = mControlPoints[(index + 1) % count];
      return from + t * (to - from);
    }
    ControlPositions points;
    FindControlPositions(int(index < count - 1 ? index : count - 1), points);
    switch (mType) {
    case kST_CatmullRom:
      return CMath::GetCatmullRomSplinePoint(points[0], points[1], points[2], points[3], t);
    case kST_BSpline:
      return CMath::GetBSplinePoint(points[0], points[1], points[2], points[3], t);
    case kST_Linear:
      return points[1] + t * (points[2] - points[1]);
    case kST_Bezier:
      return CMath::GetBezierPoint(points[0], points[1], points[2], points[3], t);
    case kST_RoundedCatmullRom:
      return CMath::GetRoundedCatmullRomSplinePoint(points[0], points[1], points[2], points[3], t);
    default:
      break;
    }
  }
  return CVector3f::skZeroVector;
}

void CMotionSpline::CalculateLength() {
  mKnotLengths.clear();
  mKnotLengths.reserve(ulong(mControlPoints.size()));
  float length = 0.f;
  const int count = mControlPoints.size();
  if (count > 1) {
    if (count == 2) {
      mKnotLengths.push_back(length);
      length += (mControlPoints[1] - mControlPoints[0]).Magnitude();
      mKnotLengths.push_back(length);
      if (mClosed) {
        length *= 2.f;
      }
    } else {
      switch (mType) {
      case kST_CatmullRom:
        for (int i = 0; i < mControlPoints.size() - 1; ++i) {
          mKnotLengths.push_back(length);
          length += CatmullRomSegmentArcLength(uint(i));
        }
        mKnotLengths.push_back(length);
        if (mClosed) {
          length += CatmullRomSegmentArcLength(GetControlPointCount() - 1);
        }
        break;
      case kST_BSpline:
        for (int i = 0; i < mControlPoints.size() - 1; ++i) {
          mKnotLengths.push_back(length);
          length += BSplineSegmentArcLength(uint(i));
        }
        mKnotLengths.push_back(length);
        if (mClosed) {
          length += BSplineSegmentArcLength(GetControlPointCount() - 1);
        }
        break;
      case kST_Linear:
        for (int i = 0; i < mControlPoints.size() - 1; ++i) {
          mKnotLengths.push_back(length);
          length += (mControlPoints[ulong(i) + 1] - mControlPoints[ulong(i)]).Magnitude();
        }
        mKnotLengths.push_back(length);
        if (mClosed) {
          length += (mControlPoints[0] - mControlPoints.back()).Magnitude();
        }
        break;
      case kST_Bezier: {
        const int segments = (count - 1) / 3;
        int left = count;
        if (count >= 4) {
          for (int i = 0; i < segments; ++i) {
            mKnotLengths.push_back(length);
            mKnotLengths.push_back(length);
            mKnotLengths.push_back(length);
            const CVector3f a = mControlPoints[ulong(i * 3)];
            const CVector3f b = mControlPoints[ulong(i * 3 + 1)];
            const CVector3f c = mControlPoints[ulong(i * 3 + 2)];
            const CVector3f d = mControlPoints[ulong(i * 3 + 3)];
            CVector3f previous = CMath::GetBezierPoint(a, b, c, d, 0.f);
            for (int step = 1; step <= 10; ++step) {
              const CVector3f point = CMath::GetBezierPoint(a, b, c, d, float(step) / 10.f);
              length += (point - previous).Magnitude();
              previous = point;
            }
          }
          mKnotLengths.push_back(length);
          left = mControlPoints.size() - (segments * 3 + 1);
        }
        if (left != 0) {
          for (int i = 0; i < left - 1; ++i) {
            mKnotLengths.push_back(length);
          }
          length += BezierSegmentArcLength(uint(segments * 3));
          mKnotLengths.push_back(length);
        }
        break;
      }
      case kST_RoundedCatmullRom:
        for (int i = 0; i < mControlPoints.size() - 1; ++i) {
          mKnotLengths.push_back(length);
          length += RoundedCatmullRomSegmentArcLength(uint(i));
        }
        mKnotLengths.push_back(length);
        if (mClosed) {
          length += RoundedCatmullRomSegmentArcLength(GetControlPointCount() - 1);
        }
        break;
      default:
        break;
      }
    }
  } else if (count == 1) {
    mKnotLengths.push_back(0.f);
  }
  mLength = length;
}

float CMotionSpline::GetKnotTime(uint index) const { return mMaxTime * (GetKnotLength(index) / mLength); }

uint CMotionSpline::ValidateKnotIndex(uint index) const {
  const uint count = GetKnotCount();
  if (mClosed) {
    return index % count;
  }
  return count - 1 < index ? count - 1 : index;
}

uint CMotionSpline::ValidateControlIndex(uint index) const {
  const uint count = GetControlPointCount();
  if (mClosed) {
    return index % count;
  }
  return count - 1 < index ? count - 1 : index;
}

uint CMotionSpline::GetKnotIndexByLength(float length) const {
  int index = 0;
  if (length <= 0.f) {
    index = 0;
  } else if (length >= mLength) {
    if (mType == kST_Bezier) {
      return uint((mKnotLengths.size() < 2 ? 2 : mKnotLengths.size()) - 2);
    }
    return uint(mKnotLengths.size() - 1);
  } else {
    if (mKnotLengths.empty()) {
      return 0;
    }
    int low = 0;
    int high = mKnotLengths.size() - 1;
    do {
      const int middle = (low + high) >> 1;
      if (mKnotLengths[ulong(middle)] > length) {
        high = middle - 1;
      } else {
        low = middle + 1;
      }
    } while (low <= high);
    index = low - 1;
  }
  while (index < mKnotLengths.size() - 1 && close_enough(mKnotLengths[ulong(index)], mKnotLengths[ulong(index) + 1])) {
    ++index;
  }
  return uint(index);
}

uint CMotionSpline::GetKnotIndexByTime(float time) const { return GetKnotIndexByLength(ConvertTimeToLength(time)); }

float CMotionSpline::ConvertTimeToLength(float time) const {
  if (close_enough(mMaxTime, 0.f)) {
    return 0.f;
  }
  return CMath::Clamp(0.f, time / mMaxTime, 1.f) * mLength;
}

const CVector3f& CMotionSpline::GetControlPoint(uint index) const {
  return mControlPoints.empty() ? CVector3f::skZeroVector : mControlPoints[ValidateControlIndex(index)];
}

const CVector3f& CMotionSpline::GetOriginalControlPoint(uint index) const {
  return mOriginalControlPoints.empty() ? CVector3f::skZeroVector : mOriginalControlPoints[ValidateControlIndex(index)];
}

void CMotionSpline::SetControlPoint(uint index, CVector3f position, bool recalculate) {
  if (mControlPoints.empty()) {
    return;
  }
  const uint valid = ValidateControlIndex(index);
  mOriginalControlPoints[valid] = position;
  mControlPoints[valid] = position;
  if (recalculate) {
    CalculateLength();
  }
  mCachedSegment = uint(-1);
}

const CVector3f& CMotionSpline::GetKnotPosition(uint index) const {
  return mKnots.empty() ? CVector3f::skZeroVector : mKnots[ValidateKnotIndex(index)];
}

void CMotionSpline::SetKnotPosition(uint index, CVector3f position, bool recalculate) {
  if (mKnots.empty()) {
    return;
  }
  const uint valid = ValidateKnotIndex(index);
  mOriginalKnots[valid] = position;
  mKnots[valid] = position;
  if (recalculate) {
    CalculateLength();
  }
  mCachedSegment = uint(-1);
}

float CMotionSpline::GetShortestLengthAlongSpline(float from, float to) const {
  const float length = __builtin_fabsf(from - to);
  return mClosed ? CMath::FastMin(length, mLength - length) : length;
}

void CMotionSpline::SetKnotAndControlPoint(uint index, const CVector3f& position, bool recalculate) {
  SetKnotPosition(index, position, false);
  SetControlPoint(index, position, recalculate);
}

// What a direction becomes that can't be brought to length 1.
static inline CVector3f NormalizedOrForward(const CVector3f& v) {
  return v.IsNormalizable() ? v.AsNormalized() : CVector3f(0.f, 0.f, 1.f);
}

void CMotionSpline::FindControlPositions(int index, ControlPositions& points) const {
  int at = index - 1;
  if (mType == kST_Bezier) {
    at = index / 3 * 3;
  }
  const int count = mControlPoints.size();
  if (count == 0) {
    return;
  }
  if (count == 1) {
    points.push_back(mControlPoints[0]);
    points.push_back(mControlPoints[0]);
    points.push_back(mControlPoints[0]);
    points.push_back(mControlPoints[0]);
    return;
  }
  if (count == 2) {
    points.push_back(mControlPoints[0]);
    points.push_back(mControlPoints[0]);
    points.push_back(mControlPoints[1]);
    points.push_back(mControlPoints[1]);
    return;
  }
  const ulong last = ulong(count) - 1;
  for (int i = 0; i < 4; ++i, ++at) {
    if (at < 0) {
      if (mType == kST_Bezier) {
        points.push_back(mControlPoints[0]);
      } else if (mClosed) {
        points.push_back(mControlPoints[ulong(count + at)]);
      } else if (mType == kST_RoundedCatmullRom) {
        const CVector3f first = NormalizedOrForward(mControlPoints[1] - mControlPoints[0]);
        const CVector3f second = NormalizedOrForward(mControlPoints[2] - mControlPoints[1]);
        points.push_back(mControlPoints[0] - 1.5f * first + 0.5f * second);
      } else if (mType == kST_CatmullRom) {
        points.push_back(0.5f * (5.f * mControlPoints[0] - 4.f * mControlPoints[1] + mControlPoints[2]));
      } else {
        points.push_back(mControlPoints[0] - (mControlPoints[1] - mControlPoints[0]));
      }
    } else if (at < count) {
      points.push_back(mControlPoints[ulong(at)]);
    } else if (mClosed) {
      points.push_back(mType == kST_Bezier ? mControlPoints[0] : mControlPoints[ulong(at - count)]);
    } else if (mType == kST_CatmullRom) {
      points.push_back(0.5f * (5.f * mControlPoints[last] - 4.f * mControlPoints[last - 1] + mControlPoints[last - 2]));
    } else if (mType == kST_RoundedCatmullRom) {
      const CVector3f first = NormalizedOrForward(mControlPoints[last - 1] - mControlPoints[last]);
      const CVector3f second = NormalizedOrForward(mControlPoints[last - 2] - mControlPoints[last - 1]);
      points.push_back(mControlPoints[last] - 1.5f * first + 0.5f * second);
    } else if (mType == kST_Bezier) {
      points.push_back(mControlPoints[last]);
    } else {
      points.push_back(mControlPoints[last] - (mControlPoints[last - 1] - mControlPoints[last]));
    }
  }
}

float CMotionSpline::CatmullRomSegmentArcLength(uint index) const {
  ControlPositions points;
  FindControlPositions(int(index), points);
  const CVector3f cubic = 3.f * points[1] - points[0] - 3.f * points[2] + points[3];
  const CVector3f quadratic = 2.f * points[0] - 5.f * points[1] + 4.f * points[2] - points[3];
  const CVector3f linear = 0.5f * (points[2] - points[0]);
  float length = 0.f;
  for (int i = 0; i < kNodeCount; ++i) {
    const CVector3f tangent = linear + kNodes[i] * (quadratic + (1.5f * kNodes[i]) * cubic);
    length += kWeights[i] * tangent.Magnitude();
  }
  return length * 0.5f;
}

float CMotionSpline::RoundedCatmullRomSegmentArcLength(uint index) const {
  ControlPositions points;
  FindControlPositions(int(index), points);
  const CVector3f span = points[2] - points[1];
  if (!span.IsNormalizable()) {
    return 0.f;
  }
  CVector3f previous = points[0] - points[1];
  if (!previous.IsNormalizable()) {
    previous = CVector3f(0.f, 0.f, 1.f);
  }
  CVector3f firstTangent = span.AsNormalized() - previous.AsNormalized();
  if (firstTangent.IsNormalizable()) {
    firstTangent.Normalize();
  } else {
    firstTangent = CVector3f(0.f, 0.f, 1.f);
  }
  CVector3f next = points[3] - points[2];
  if (!next.IsNormalizable()) {
    next = CVector3f(0.f, 0.f, 1.f);
  }
  const CVector3f back = -span;
  CVector3f secondTangent = next.AsNormalized() - back.AsNormalized();
  if (secondTangent.IsNormalizable()) {
    secondTangent.Normalize();
  } else {
    secondTangent = CVector3f(0.f, 0.f, 1.f);
  }
  const float spanLength = span.Magnitude();
  const CVector3f linear = spanLength * firstTangent;
  const CVector3f end = spanLength * secondTangent;
  const CVector3f cubic = 2.f * points[1] - 2.f * points[2] + linear + end;
  const CVector3f quadratic = 3.f * points[2] - 3.f * points[1] - 2.f * linear - end;
  float length = 0.f;
  for (int i = 0; i < kNodeCount; ++i) {
    const CVector3f tangent = linear + kNodes[i] * (2.f * quadratic + (3.f * kNodes[i]) * cubic);
    length += kWeights[i] * tangent.Magnitude();
  }
  return length * 0.5f;
}

float CMotionSpline::BSplineSegmentArcLength(uint index) const {
  ControlPositions points;
  FindControlPositions(int(index), points);
  const CVector3f cubic = points[3] - 3.f * points[2] + 3.f * points[1] - points[0];
  const CVector3f quadratic = 3.f * points[2] - 6.f * points[1] + 3.f * points[0];
  const CVector3f linear = 3.f * points[2] - 3.f * points[0];
  float length = 0.f;
  for (int i = 0; i < kNodeCount; ++i) {
    const CVector3f tangent = (linear + kNodes[i] * (2.f * quadratic + (3.f * kNodes[i]) * cubic)) / 6.f;
    length += kWeights[i] * tangent.Magnitude();
  }
  return length * 0.5f;
}

float CMotionSpline::BezierSubdivideLength(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                           const CVector3f& d) const {
  const float chord = (a - d).Magnitude();
  const float polygon = (a - b).Magnitude() + (b - c).Magnitude() + (c - d).Magnitude();
  const float difference = chord - polygon;
  if (difference * difference < 0.1f) {
    return 0.5f * (chord + polygon);
  }
  const CVector3f ab = 0.5f * (a + b);
  const CVector3f bc = 0.5f * (b + c);
  const CVector3f abc = 0.5f * (ab + bc);
  const CVector3f cd = 0.5f * (c + d);
  const CVector3f bcd = 0.5f * (bc + cd);
  const CVector3f middle = 0.5f * (abc + bcd);
  return BezierSubdivideLength(a, ab, abc, middle) + BezierSubdivideLength(middle, bcd, cd, d);
}

float CMotionSpline::BezierSegmentArcLength(uint index) const {
  ControlPositions points;
  FindControlPositions(int(index), points);
  return BezierSubdivideLength(points[0], points[1], points[2], points[3]);
}

CVector3f CMotionSpline::GetInterpolatedSplinePointByLength_Linear(float length, uint index, uint count) const {
  const uint last = count - 1;
  if (index < last) {
    const float start = mKnotLengths[index];
    int next = int(index + 1);
    if (start == mKnotLengths[ulong(next)]) {
      next = GetNextValidKnotLengthIndex(int(index));
      if (next == -1) {
        return mControlPoints[index];
      }
    }
    const float t = (length - start) * FastReciprocalF(mKnotLengths[ulong(next)] - start);
    return CVector3f::Lerp(mControlPoints[index], mControlPoints[ulong(next)], t);
  }
  if (!mClosed) {
    return mControlPoints[last];
  }
  const float start = mKnotLengths[last];
  const float span = mLength - start;
  const float t = span > 0.f ? (length - start) * FastReciprocalF(span) : 1.f;
  return CVector3f::Lerp(mControlPoints[last], mControlPoints[0], t);
}

int CMotionSpline::GetNextValidKnotLengthIndex(int index) const {
  const float start = mKnotLengths[ulong(index)];
  for (int next = index + 1; next < mKnotLengths.size(); ++next) {
    if (mKnotLengths[ulong(next)] - start > 0.f) {
      return next;
    }
  }
  return -1;
}

CVector3f CMotionSpline::GetTangentByLength_Linear(uint index) const {
  const uint count = GetKnotCount();
  CVector3f tangent;
  if (index < count - 1) {
    tangent = mControlPoints[index + 1] - mControlPoints[index];
  } else if (!mClosed) {
    tangent = mControlPoints[count - 1] - mControlPoints[count - 2];
  } else {
    tangent = mControlPoints[0] - mControlPoints[count - 1];
  }
  return tangent.IsNormalizable() ? tangent.AsNormalized() : CVector3f::skForwardVector;
}

float CMotionSpline::ValidateLength(float length) const {
  if (close_enough(length, 0.f, kLengthEpsilon)) {
    return 0.f;
  }
  if (!mClosed) {
    return CMath::Clamp(0.f, length, mLength);
  }
  if (close_enough(length, mLength, kLengthEpsilon)) {
    return 0.f;
  }
  float result = length;
  while (result >= mLength) {
    result -= mLength;
  }
  if (length < 0.f) {
    while (result < 0.f) {
      result += mLength;
    }
  }
  return result;
}

CVector3f CMotionSpline::GetOffset() const {
  return mControlPoints.empty() ? CVector3f::skZeroVector : mControlPoints[0];
}

CVector3f CMotionSpline::GetOriginalOffset() const {
  return mOriginalControlPoints.empty() ? CVector3f::skZeroVector : mOriginalControlPoints[0];
}

CVector3f CMotionSpline::GetInterpolatedSplinePointByTime(float time) const {
  return GetInterpolatedSplinePointByLength(ConvertTimeToLength(time));
}

CVector3f CMotionSpline::GetInterpolatedSplinePointByLength(float length) const {
  const uint count = GetKnotCount();
  if (count == 0) {
    return CVector3f::skZeroVector;
  }
  if (count == 1 || close_enough(mLength, 0.f)) {
    return mKnots[0];
  }
  if (close_enough(length, 0.f, kLengthEpsilon)) {
    length = 0.f;
  }
  if (close_enough(length, mLength, kLengthEpsilon)) {
    length = mLength;
  }
  if (count == 2) {
    CVector3f from = mControlPoints[0];
    CVector3f to = mControlPoints[1];
    float t;
    if (mClosed) {
      const float half = 0.5f * mLength;
      if (length > mKnotLengths[1]) {
        from = mControlPoints[1];
        to = mControlPoints[0];
      }
      t = CMath::Clamp(0.f, (length <= half ? length : length - half) / half, 1.f);
    } else {
      t = CMath::Clamp(0.f, length / mLength, 1.f);
    }
    return from + (to - from) * t;
  }
  const uint index = GetKnotIndexByLength(length);
  if (mType == kST_Linear) {
    return GetInterpolatedSplinePointByLength_Linear(length, index, count);
  }
  ControlPositions points;
  FindControlPositions(int(index), points);
  const float t = FindInterpolant(length, index, points);
  switch (mType) {
  case kST_CatmullRom:
    return CMath::GetCatmullRomSplinePoint(points[0], points[1], points[2], points[3], t);
  case kST_BSpline:
    return CMath::GetBSplinePoint(points[0], points[1], points[2], points[3], t);
  case kST_Bezier:
    return CMath::GetBezierPoint(points[0], points[1], points[2], points[3], t);
  case kST_RoundedCatmullRom:
    return CMath::GetRoundedCatmullRomSplinePoint(points[0], points[1], points[2], points[3], t);
  default:
    return CVector3f::skZeroVector;
  }
}

float CMotionSpline::FindInterpolant(float length, uint index, const ControlPositions& points) const {
  CVector3f previous = CVector3f(0.f, 0.f, 0.f);
  float walked = GetKnotLength(index);
  float t = 0.1f;
  int step = 0;
  if (mCachedSegment == index) {
    if (mCachedStepLength <= length) {
      previous = mCachedStepStart;
      walked = mCachedStepLength;
      step = mCachedStep;
      t = mCachedStepParameter;
    } else {
      previous = mCachedSegmentStart;
    }
  } else {
    switch (mType) {
    case kST_CatmullRom:
    case kST_Linear:
    case kST_RoundedCatmullRom:
      previous = points[1];
      break;
    case kST_BSpline:
      previous = CMath::GetBSplineInitialPoint(points[0], points[1], points[2]);
      break;
    case kST_Bezier:
      previous = points[0];
      break;
    default:
      break;
    }
    mCachedSegment = index;
    mCachedSegmentStart = previous;
    mCachedStepStart = previous;
    mCachedStepParameter = t;
  }
  mCachedStep = 0;
  mCachedStepLength = walked;
  CVector3f point = CVector3f(0.f, 0.f, 0.f);
  for (; step < 10; ++step) {
    switch (mType) {
    case kST_CatmullRom:
      point = CMath::GetCatmullRomSplinePoint(points[0], points[1], points[2], points[3], t);
      break;
    case kST_BSpline:
      point = CMath::GetBSplinePoint(points[0], points[1], points[2], points[3], t);
      break;
    case kST_Linear:
      point = points[1] + t * (points[2] - points[1]);
      break;
    case kST_Bezier:
      point = CMath::GetBezierPoint(points[0], points[1], points[2], points[3], t);
      break;
    case kST_RoundedCatmullRom:
      point = CMath::GetRoundedCatmullRomSplinePoint(points[0], points[1], points[2], points[3], t);
      break;
    default:
      break;
    }
    const float stepLength = (point - previous).Magnitude();
    const float next = walked + stepLength;
    if (next >= length || close_enough(next, length, kLengthEpsilon)) {
      float result = t - 0.1f;
      if (!close_enough(stepLength, 0.f)) {
        result += 0.1f * CMath::Clamp(0.f, (length - walked) / stepLength, 1.f);
      }
      mCachedStepLength = walked;
      mCachedStepStart = previous;
      mCachedStep = step;
      mCachedStepParameter = t;
      return result;
    }
    t = CMath::Clamp(-1.f, t + 0.1f, 1.f);
    walked = next;
    previous = point;
  }
  return index == 0 && length >= mLength && mType != kST_Bezier ? 0.f : 1.f;
}

float CMotionSpline::FindClosestLengthOnSpline(float start, const CVector3f& position) const {
  if (mType == kST_Bezier) {
    return FindClosestLengthOnBezierSpline(start, position);
  }
  return FindClosestLengthOnNonBezierSpline(start, position, 0, GetKnotCount() - 1);
}

// How far along the way from one knot to the next a place is, with the directions the path has at both.
static inline float FindPartBetweenKnots(const CVector3f& position, const CVector3f& from, const CVector3f& to,
                                         CVector3f forward, CVector3f backward) {
  if (!forward.IsNormalizable() || !backward.IsNormalizable()) {
    return 0.f;
  }
  forward.Normalize();
  backward.Normalize();
  const float fromStart = CVector3f::Dot(position - from, forward) /
                          CMath::Clamp(-1.f, CVector3f::Dot(forward, (to - from).AsNormalized()), 1.f);
  const float fromEnd = CVector3f::Dot(position - to, backward) /
                        CMath::Clamp(-1.f, CVector3f::Dot(backward, (from - to).AsNormalized()), 1.f);
  return fromStart / __builtin_fabsf(fromStart + fromEnd);
}

float CMotionSpline::FindClosestLengthOnNonBezierSpline(float start, const CVector3f& position, uint first,
                                                        uint last) const {
  const int count = mKnots.size();
  if (first > last || last > uint(count) - 1 || first == last || count < 2) {
    return 0.f;
  }
  if (count == 2) {
    CVector3f direction = mKnots[1] - mKnots[0];
    if (!direction.IsNormalizable()) {
      return 0.f;
    }
    direction.Normalize();
    return CMath::Clamp(0.f, CVector3f::Dot(position - mKnots[0], direction), mLength);
  }

  float result = -1.f;
  float nearestDelta = 10000.f;
  float nearestDistance = 10000.f;
  const int end = int(last) + (mClosed ? 1 : 0);
  for (int i = int(first); i < end; ++i) {
    const ulong at = ulong(i);
    const CVector3f from = mKnots[at];
    const CVector3f to = mClosed && i == mKnots.size() - 1 ? mKnots[0] : mKnots[at + 1];
    CVector3f forward = to - from;
    CVector3f backward = from - to;
    if (mType != kST_Linear) {
      CVector3f previous;
      if (i != 0) {
        previous = mKnots[at - 1];
      } else if (mClosed) {
        previous = mKnots.back();
      } else {
        previous = mKnots[0] + (mKnots[0] - mKnots[1]);
      }
      forward += from - previous;
      CVector3f next;
      if (i < mKnots.size() - 2) {
        next = mKnots[at + 2];
      } else if (!mClosed) {
        next = mKnots[at + 1] + (mKnots[at + 1] - mKnots[at]);
      } else if (i == end - 1) {
        next = mKnots[1];
      } else {
        next = mKnots[0];
      }
      backward += to - next;
    }
    float t = FindPartBetweenKnots(position, from, to, forward, backward);
    if (!mClosed) {
      if (i == 0 && t < 0.f) {
        t = 0.f;
      }
      if (i == mKnots.size() - 2 && t > 1.f) {
        t = 1.f;
      }
    }
    t = CMath::Clamp(0.f, t, 1.f);
    if (t >= 0.f && t <= 1.f) {
      const float knotLength = mKnotLengths[at];
      const float nextLength = i == mKnots.size() - 1 ? mLength : mKnotLengths[at + 1];
      const float length = t * (nextLength - knotLength) + knotLength;
      const CVector3f offset = position - GetInterpolatedSplinePointByLength(length);
      float distance = 0.f;
      if (offset.IsNormalizable()) {
        distance = offset.Magnitude();
        if (distance < 0.f) {
          distance = 0.f;
        }
      }
      float delta = __builtin_fabsf(length - start);
      if (mClosed && mLength - delta < delta) {
        delta = mLength - delta;
      }
      if (close_enough(distance, nearestDistance, kLengthEpsilon)) {
        if (delta < nearestDelta) {
          result = length;
          nearestDelta = delta;
        }
      } else if (distance < nearestDistance) {
        result = length;
        nearestDelta = delta;
        nearestDistance = distance;
      }
    }
  }
  return result < 0.f ? 0.f : result;
}

float CMotionSpline::FindClosestLengthOnBezierSpline(float start, const CVector3f& position) const {
  const int count = mKnots.size();
  if (count < 2) {
    return 0.f;
  }
  if (count == 2) {
    CVector3f direction = mKnots[1] - mKnots[0];
    if (!direction.IsNormalizable()) {
      return 0.f;
    }
    direction.Normalize();
    return CVector3f::Dot(position - mKnots[0], direction);
  }

  float result = -1.f;
  float nearestDelta = 10000.f;
  float nearestDistance = 10000.f;
  // Only the ends of the curves; the knots between them pull at them.
  rstl::vector< CVector3f > knots;
  knots.reserve(uint(count) / 3 + 2);
  for (uint i = 0; i <= GetKnotCount() - 1; i += 3) {
    knots.push_back(mKnots[i]);
  }
  if (mClosed) {
    knots.push_back(knots[0]);
  }
  const int end = knots.size() - 1;
  for (int i = 0; i < end; ++i) {
    const ulong at = ulong(i);
    const CVector3f from = knots[at];
    const CVector3f to = knots[at + 1];
    CVector3f previous;
    if (i != 0) {
      previous = knots[at - 1];
    } else if (mClosed) {
      previous = knots.back();
    } else {
      previous = knots[0] + (knots[0] - knots[1]);
    }
    CVector3f next;
    if (i < knots.size() - 2) {
      next = knots[at + 2];
    } else if (!mClosed) {
      next = knots[at + 1] + (knots[at + 1] - knots[at]);
    } else if (i == end - 1) {
      next = knots[1];
    } else {
      next = knots[0];
    }
    float t = FindPartBetweenKnots(position, from, to, (to - from) + (from - previous), (from - to) + (to - next));
    if (!mClosed) {
      if (i == 0 && t < 0.f) {
        t = 0.f;
      }
      if (i == knots.size() - 2 && t > 1.f) {
        t = 1.f;
      }
    }
    if (close_enough(t, 0.f, kLengthEpsilon)) {
      t = 0.f;
    }
    if (close_enough(t, 1.f, kLengthEpsilon)) {
      t = 1.f;
    }
    if (t >= 0.f && t <= 1.f) {
      const int knot = i * 3;
      const float knotLength = mKnotLengths[ulong(knot)];
      const float nextLength = knot + 3 < mKnotLengths.size() ? mKnotLengths[ulong(knot + 3)] : mLength;
      const float length = t * (nextLength - knotLength) + knotLength;
      const CVector3f offset = position - GetInterpolatedSplinePointByLength(length);
      float distance = 0.f;
      if (offset.IsNormalizable()) {
        distance = offset.Magnitude();
        if (distance < 0.f) {
          distance = 0.f;
        }
      }
      float delta = __builtin_fabsf(length - start);
      if (mClosed && mLength - delta < delta) {
        delta = mLength - delta;
      }
      if (close_enough(distance, nearestDistance, kLengthEpsilon)) {
        if (delta < nearestDelta) {
          result = length;
          nearestDelta = delta;
        }
      } else if (distance < nearestDistance) {
        result = length;
        nearestDelta = delta;
        nearestDistance = distance;
      }
    }
  }
  return result < 0.f ? 0.f : result;
}

float CMotionSpline::FindClosestLengthOnSplineBetweenKnots(float start, const CVector3f& position, uint first,
                                                           uint last) const {
  if (mType == kST_Bezier) {
    return 0.f;
  }
  return FindClosestLengthOnNonBezierSpline(start, position, first, last);
}

void CMotionSpline::TransformSpline() {
  const CMotion motion = mTransform.AsMotion();
  for (uint i = 0; i < GetKnotCount(); ++i) {
    mKnots[i] = motion.Transform(mOriginalKnots[i]);
  }
  for (uint i = 0; i < GetControlPointCount(); ++i) {
    mControlPoints[i] = motion.Transform(mOriginalControlPoints[i]);
  }
  mCachedSegment = uint(-1);
}

void CMotionSpline::Offset(const CVector3f& offset) {
  mTransform = CMotionD::Translate(CVector3d(offset), mTransform);
  TransformSpline();
}

void CMotionSpline::Rotate(const CQuaternion& rotation, const CVector3f& pivot) {
  mTransform = CMotionD::Translate(CVector3d(-pivot), mTransform);
  mTransform = CMotionD::x_y(CMotionD(CQuaternionD(rotation), CVector3d(pivot)), mTransform);
  TransformSpline();
}

void CMotionSpline::SetTransform(const CTransform4f& xf) {
  for (uint i = 0; i < GetKnotCount(); ++i) {
    mKnots[i] = xf * mOriginalKnots[i];
  }
  for (uint i = 0; i < GetControlPointCount(); ++i) {
    mControlPoints[i] = xf * mOriginalControlPoints[i];
  }
  mCachedSegment = uint(-1);
}

CVector3f CMotionSpline::GetTangentByTime(float time) const { return GetTangentByLength(ConvertTimeToLength(time)); }

CVector3f CMotionSpline::GetTangentByLength(float length) const {
  CVector3f tangent(0.f, 0.f, 1.f);
  if (mControlPoints.empty()) {
    return tangent;
  }
  if (mControlPoints.size() == 2) {
    tangent = mControlPoints[1] - mControlPoints[0];
    if (mClosed && length > 0.5f * mLength) {
      tangent = mControlPoints[0] - mControlPoints[1];
    }
  } else {
    const uint index = GetKnotIndexByLength(length);
    if (mType == kST_Linear) {
      return GetTangentByLength_Linear(index);
    }
    ControlPositions points;
    FindControlPositions(int(index), points);
    const float t = FindInterpolant(length, index, points);
    switch (mType) {
    case kST_CatmullRom:
      tangent = CMath::GetCatmullRomSplineTangent(points[0], points[1], points[2], points[3], t);
      break;
    case kST_BSpline:
      tangent = CMath::GetBSplineTangent(points[0], points[1], points[2], points[3], t);
      break;
    case kST_Bezier:
      tangent = CMath::GetBezierTangent(points[0], points[1], points[2], points[3], t);
      break;
    case kST_RoundedCatmullRom:
      tangent = CMath::GetRoundedCatmullRomSplineTangent(points[0], points[1], points[2], points[3], t);
      break;
    default:
      break;
    }
  }
  if (tangent.IsNormalizable()) {
    tangent.Normalize();
  } else {
    tangent = CVector3f(0.f, 0.f, 1.f);
  }
  return tangent;
}

CVector3f CMotionSpline::GetTangentByLengthFacingDir(float length, const CVector3f& direction) const {
  const CVector3f tangent = GetTangentByLength(length);
  return CVector3f::Dot(direction, tangent) < 0.f ? -tangent : tangent;
}

CVector3f CMotionSpline::GetAccelerationByTime(float time) const {
  return GetAccelerationByLength(ConvertTimeToLength(time));
}

CVector3f CMotionSpline::GetAccelerationByLength(float length) const {
  const uint index = GetKnotIndexByLength(length);
  if (mControlPoints.size() != 2) {
    ControlPositions points;
    FindControlPositions(int(index), points);
    const float t = FindInterpolant(length, index, points);
    switch (mType) {
    case kST_CatmullRom:
      return CMath::GetCatmullRomSplineAcceleration(points[0], points[1], points[2], points[3], t);
    case kST_BSpline:
      return CMath::GetBSplineAcceleration(points[0], points[1], points[2], points[3], t);
    case kST_Linear:
      return CVector3f(0.f, 0.f, 0.f);
    case kST_Bezier:
      return CMath::GetBezierAcceleration(points[0], points[1], points[2], points[3], t);
    case kST_RoundedCatmullRom:
      return CMath::GetRoundedCatmullRomSplineAcceleration(points[0], points[1], points[2], points[3], t);
    default:
      break;
    }
  }
  return CVector3f(0.f, 0.f, 0.f);
}

void CMotionSpline::GetPointAndTangentByTime(float time, CVector3f& point, CVector3f& tangent) const {
  GetPointAndTangentByLength(ConvertTimeToLength(time), point, tangent);
}

void CMotionSpline::GetPointAndTangentByLength(float length, CVector3f& point, CVector3f& tangent) const {
  point = CVector3f(0.f, 0.f, 0.f);
  tangent = CVector3f(0.f, 0.f, 1.f);
  const int count = mKnots.size();
  if (count <= 0) {
    return;
  }
  const float clamped = CMath::Clamp(0.f, length, mLength);
  if (count == 1 || close_enough(mLength, 0.f)) {
    point = mKnots[0];
    return;
  }
  if (count == 2) {
    CVector3f from = mControlPoints[0];
    CVector3f to = mControlPoints[1];
    const float half = 0.5f * mLength;
    float t;
    if (mClosed) {
      if (clamped > mKnotLengths[1]) {
        from = mControlPoints[1];
        to = mControlPoints[0];
      }
      t = CMath::Clamp(0.f, (clamped <= half ? clamped : clamped - half) / half, 1.f);
    } else {
      t = CMath::Clamp(0.f, clamped / mLength, 1.f);
    }
    point = from + (to - from) * t;
    tangent = mControlPoints[1] - mControlPoints[0];
    if (length > half && mClosed) {
      tangent = mControlPoints[0] - mControlPoints[1];
    }
  } else {
    const uint index = GetKnotIndexByLength(clamped);
    ControlPositions points;
    FindControlPositions(int(index), points);
    const float t = FindInterpolant(clamped, index, points);
    switch (mType) {
    case kST_CatmullRom:
      point = CMath::GetCatmullRomSplinePoint(points[0], points[1], points[2], points[3], t);
      tangent = CMath::GetCatmullRomSplineTangent(points[0], points[1], points[2], points[3], t);
      break;
    case kST_BSpline:
      point = CMath::GetBSplinePoint(points[0], points[1], points[2], points[3], t);
      tangent = CMath::GetBSplineTangent(points[0], points[1], points[2], points[3], t);
      break;
    case kST_Linear:
      point = points[1] + t * (points[2] - points[1]);
      tangent = points[2] - points[1];
      break;
    case kST_Bezier:
      point = CMath::GetBezierPoint(points[0], points[1], points[2], points[3], t);
      tangent = CMath::GetBezierTangent(points[0], points[1], points[2], points[3], t);
      break;
    case kST_RoundedCatmullRom:
      point = CMath::GetRoundedCatmullRomSplinePoint(points[0], points[1], points[2], points[3], t);
      tangent = CMath::GetRoundedCatmullRomSplineTangent(points[0], points[1], points[2], points[3], t);
      break;
    default:
      break;
    }
  }
  if (tangent.IsNormalizable()) {
    tangent.Normalize();
  } else {
    tangent = CVector3f(0.f, 0.f, 1.f);
  }
}
