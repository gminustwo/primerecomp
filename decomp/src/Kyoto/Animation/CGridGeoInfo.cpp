#include "Kyoto/Animation/CGridGeoInfo.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static inline void* AllocBytes(int size) {
  return CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8");
}

CGridPointData::CGridPointData(uchar count, bool sameDuration)
: mCount(count), mSameDuration(sameDuration), mMerge(false), x2_5_(0), mDurationsOffset(4 + count) {}

CGridPointData* CGridPointData::New(uchar count, bool sameDuration) {
  return ::new (AllocBytes(SizeOf(count, sameDuration))) CGridPointData(count, sameDuration);
}

CGridPointData* CGridPointData::Load(CDataStream& in) {
  const uchar count = in.ReadUInt8();
  const bool sameDuration = in.ReadBool();
  CGridPointData* const result = New(count, sameDuration);
  result->ReadIntoMemory(in);
  return result;
}

void CGridPointData::ReadIntoMemory(CDataStream& in) {
  mMainAnim = in.ReadUInt8();
  mMerge = in.ReadBool();
  mMovementParts = in.ReadUInt8();
  in.Read(Anims(), mCount);
  in.Read(const_cast< float* >(GetDurations()), GetDurationsSize());
}

void CGridPointData::PutTo(COutputStream& out) const {
  out.WriteUint8(mCount);
  out.WriteBool(mSameDuration);
  out.WriteUint8(mMainAnim);
  out.WriteBool(mMerge);
  out.WriteUint8(mMovementParts);
  out.Put(Anims(), mCount);
  out.Put(GetDurations(), GetDurationsSize());
}

CGridGeoInfo::CGridGeoInfo() {}

CGridGeoInfo::~CGridGeoInfo() {}

CGridGeoInfo* CGridGeoInfo::Load(CDataStream& in) {
  switch (in.ReadUInt8()) {
  case 1:
    return CGridGeo1d::Load(in);
  case 2:
    return CGridGeo2d::Load(in);
  }
  return nullptr;
}

void CGridGeoInfo::SetPointData(CGridPointData* points) { mPoints.reset(points); }

namespace NGridGeo {

uint SPointSet::FindMostSignificant() const {
  if (mCount == 0) {
    return 0;
  }
  uchar best = mPoints[0];
  float weight = mWeights[0];
  for (ulong i = 1; i != mCount; ++i) {
    if (mWeights[i] > weight) {
      best = mPoints[i];
      weight = mWeights[i];
    }
  }
  return best;
}

void SBlendSet::BuildAsRefSet_1(int point, const uchar* anims) {
  mAnims.mPoints[0] = anims[point];
  mAnims.mWeights[0] = 1.f;
  mAnims.mCount = 1;
}

void SBlendSet::BuildAsRefSet_2(const SBlendSet& points, const uchar* anims) {
  const uchar a = anims[points.mPoints.mPoints[0]];
  const uchar b = anims[points.mPoints.mPoints[1]];
  const float weight = points.mPoints.mWeights[1];
  mAnims.mWeights[0] = points.mPoints.mWeights[0];
  mAnims.mPoints[0] = a;
  mAnims.mWeights[1] = 0.f;
  const ulong at = (((1ul << (b & 63)) & (1ul << (a & 63))) >> (a & 63)) ^ 1; // 0 if they are the same
  mAnims.mPoints[at] = b;
  mAnims.mWeights[at] += weight;
  mAnims.mCount = at + 1;
}

void SBlendSet::BuildAsRefSet_3(const SBlendSet& points, const uchar* anims) {
  const uchar a = anims[points.mPoints.mPoints[0]];
  const uchar b = anims[points.mPoints.mPoints[1]];
  const uchar c = anims[points.mPoints.mPoints[2]];
  const float weightB = points.mPoints.mWeights[1];
  const float weightC = points.mPoints.mWeights[2];
  mAnims.mWeights[0] = points.mPoints.mWeights[0];
  mAnims.mPoints[0] = a;
  mAnims.mWeights[1] = 0.f;
  mAnims.mWeights[2] = 0.f;
  // Which of them are the same.
  const ulong bitA = 1ul << (a & 63), bitB = 1ul << (b & 63);
  const uint bitC = 1u << (c & 31);
  const uint sameAB = uint((bitB & bitA) >> (a & 63));
  const uint sameBC = (bitC & uint(bitB)) >> (b & 31);
  const uint sameAC = (bitC & uint(bitA)) >> (c & 31);
  const uint atB = sameAB ^ 1;
  mAnims.mPoints[atB] = b;
  mAnims.mWeights[atB] += weightB;
  const uint same = (sameBC << 2 | sameAB << 1 | sameAC << 3) & 31;
  const uint atC = 0x16u >> same & 3;
  mAnims.mPoints[atC] = c;
  mAnims.mWeights[atC] += weightC;
  mAnims.mCount = 0x422bu >> same & 3;
}

CVector3f SGridTri::CalculateBarycentricCoords(const CVector2f& at, const CVector2f* points,
                                               const float* scales) const {
  const CVector2f& a = points[mPoints[0]];
  const CVector2f& b = points[mPoints[1]];
  const CVector2f& c = points[mPoints[2]];
  const float scale = scales[mScale];
  return CVector3f(
      scale * ((c.GetX() - b.GetX()) * (at.GetY() - b.GetY()) - (c.GetY() - b.GetY()) * (at.GetX() - b.GetX())),
      scale * ((a.GetX() - c.GetX()) * (at.GetY() - c.GetY()) - (a.GetY() - c.GetY()) * (at.GetX() - c.GetX())),
      scale * ((b.GetX() - a.GetX()) * (at.GetY() - a.GetY()) - (b.GetY() - a.GetY()) * (at.GetX() - a.GetX())));
}

} // namespace NGridGeo

inline void CGridGeoInfo::FinishSingle(NGridGeo::SBlendSet& blend, uchar point) const {
  blend.mPoints.mCount = 1;
  blend.mPoints.mPoints[0] = point;
  blend.mPoints.mWeights[0] = 1.f;
  blend.mAnims = blend.mPoints;
  if (blend.mMerge != 0) {
    blend.BuildAsRefSet_1(point, mPoints->GetAnims());
  }
}

inline void CGridGeoInfo::FinishPair(NGridGeo::SBlendSet& blend, uchar first, uchar second, float firstWeight,
                                     float weight) const {
  blend.mPoints.mCount = 2;
  blend.mPoints.mPoints[0] = first;
  blend.mPoints.mPoints[1] = second;
  blend.mPoints.mWeights[0] = firstWeight;
  blend.mPoints.mWeights[1] = weight;
  blend.mAnims = blend.mPoints;
  if (blend.mMerge != 0) {
    blend.BuildAsRefSet_2(blend, mPoints->GetAnims());
  }
}

CGridGeo1d* CGridGeo1d::Load(CDataStream& in) {
  CGridPointData* const points = CGridPointData::Load(in);
  CGridGeo1d* const result = New(points->GetCount());
  result->SetPointData(points);
  result->ReadIntoMemory(in);
  return result;
}

CGridGeo2d* CGridGeo2d::Load(CDataStream& in) {
  CGridPointData* const points = CGridPointData::Load(in);
  const uchar nodeCount = in.ReadUInt8();
  const uchar pointCount = in.ReadUInt8();
  const uchar scaleCount = in.ReadUInt8();
  CGridGeo2d* const result = New(nodeCount, pointCount, scaleCount);
  result->SetPointData(points);
  result->ReadIntoMemory(in);
  return result;
}

CGridGeo1d::CGridGeo1d() : mOffset(0.f), mScale(0.f) {}

CGridGeo1d::~CGridGeo1d() {}

CGridGeo1d* CGridGeo1d::New(int count) {
  return ::new (AllocBytes(count * int(sizeof(float)) + int(sizeof(CGridGeo1d)))) CGridGeo1d;
}

void CGridGeo1d::ReadIntoMemory(CDataStream& in) {
  mOffset = in.ReadReal32();
  mScale = in.ReadReal32();
  in.Read(Positions(), mPoints->GetCount() * int(sizeof(float)));
}

bool CGridGeo1d::SetupActiveBlend(NGridGeo::SBlendSet& blend, const float* parms) const {
  const float at = (parms[0] - mOffset) * mScale;
  if (at <= Positions()[0]) {
    FinishSingle(blend, 0);
    return true;
  }
  const long last = long(mPoints->GetCount()) - 1;
  if (at >= Positions()[last]) {
    FinishSingle(blend, last);
    return true;
  }
  uint first = 0;
  while (int(first) < last && !(at <= Positions()[first + 1])) {
    ++first;
  }
  const uint second = first + 1;
  if (__builtin_fabsf(Positions()[second] - at) < 0.00001f) {
    FinishSingle(blend, second);
    return true;
  }
  const float weight = (at - Positions()[first]) * FastReciprocalF(Positions()[second] - Positions()[first]);
  FinishPair(blend, first, second, 1.f - weight, weight);
  return true;
}

CGridGeo2d::CGridGeo2d(uchar nodeCount, uchar pointCount, uchar scaleCount)
: mOffset(0.f, 0.f)
, mScale(0.f, 0.f)
, mPointsOffset(sizeof(CGridGeo2d) + nodeCount * sizeof(TNode))
, mScalesOffset(mPointsOffset + pointCount * sizeof(CVector2f))
, mNodeCount(nodeCount)
, mPointCount(pointCount)
, mScaleCount(scaleCount)
, x27_(0) {}

CGridGeo2d::~CGridGeo2d() {}

CGridGeo2d* CGridGeo2d::New(uchar nodeCount, uchar pointCount, uchar scaleCount) {
  return ::new (AllocBytes((scaleCount + nodeCount) * int(sizeof(float)) + pointCount * int(sizeof(CVector2f)) +
                           int(sizeof(CGridGeo2d)))) CGridGeo2d(nodeCount, pointCount, scaleCount);
}

void CGridGeo2d::ReadIntoMemory(CDataStream& in) {
  in.Read(&mOffset, sizeof(mOffset));
  in.Read(&mScale, sizeof(mScale));
  in.Read(Nodes(), mNodeCount * int(sizeof(TNode)));
  in.Read(const_cast< CVector2f* >(GetPoints()), mPointCount * int(sizeof(CVector2f)));
  in.Read(const_cast< float* >(GetScales()), mScaleCount * int(sizeof(float)));
}

const uchar* CGridGeo2d::FindTri(const CVector2f& at) const {
  const CVector2f* const points = GetPoints();
  const uchar* node = Nodes()[0];
  uint next;
  do {
    const CVector2f& from = points[node[0]];
    const CVector2f& direction = points[node[1]];
    const float side =
        direction.GetX() * (at.GetY() - from.GetY()) - (at.GetX() - from.GetX()) * direction.GetY();
    next = node[2 + (__builtin_bit_cast(uint, side) >> 31)];
    node = Nodes()[next & 0x7f];
  } while ((next & 0x80) == 0);
  return node;
}

// Every bit of the exponent. The name is a guess.
static inline bool IsInfOrNan(float v) { return (__builtin_bit_cast(uint, v) & 0x7f800000) == 0x7f800000; }

bool CGridGeo2d::SetupActiveBlend(NGridGeo::SBlendSet& blend, const float* parms) const {
  const CVector2f at(CMath::Clamp(0.f, (parms[0] - mOffset.GetX()) * mScale.GetX(), 1.f),
                     CMath::Clamp(0.f, (parms[1] - mOffset.GetY()) * mScale.GetY(), 1.f));
  const uchar* const tri = FindTri(at);
  const uchar a = tri[0], b = tri[1], c = tri[2];
  const float scale = GetScales()[tri[3]];
  const CVector2f& pa = GetPoints()[a];
  const CVector2f& pb = GetPoints()[b];
  const CVector2f& pc = GetPoints()[c];
  const float weightA = scale * ((at.GetY() - pb.GetY()) * (pc.GetX() - pb.GetX()) -
                                 (at.GetX() - pb.GetX()) * (pc.GetY() - pb.GetY()));
  const float weightB = scale * ((pa.GetX() - pc.GetX()) * (at.GetY() - pc.GetY()) -
                                 (at.GetX() - pc.GetX()) * (pa.GetY() - pc.GetY()));
  const float weightC = scale * ((at.GetY() - pa.GetY()) * (pb.GetX() - pa.GetX()) -
                                 (at.GetX() - pa.GetX()) * (pb.GetY() - pa.GetY()));
  if (IsInfOrNan(weightC) || IsInfOrNan(weightB) || IsInfOrNan(weightA)) {
    return false;
  }

  // Which ones have any weight worth mentioning.
  const float epsilon = 1.f / 65536.f;
  const uint noA = __builtin_bit_cast(uint, weightA - epsilon) >> 31;
  const uint noB = __builtin_bit_cast(uint, weightB - epsilon) >> 31;
  const uint noC = __builtin_bit_cast(uint, weightC - epsilon) >> 31;
  if ((noA | noB | noC) != 0) {
    uchar used[4];
    uint count = 0;
    used[count] = a;
    count += noA ^ 1;
    used[count] = b;
    count += noB ^ 1;
    used[count] = c;
    count += noC ^ 1;
    FinishActiveBlendSetFallback(blend, count, used, at);
    return true;
  }

  blend.mPoints.mCount = 3;
  blend.mPoints.mPoints[0] = a;
  blend.mPoints.mPoints[1] = b;
  blend.mPoints.mPoints[2] = c;
  blend.mPoints.mWeights[0] = weightA;
  blend.mPoints.mWeights[1] = weightB;
  blend.mPoints.mWeights[2] = weightC;
  blend.mAnims = blend.mPoints;
  if (blend.mMerge != 0) {
    blend.BuildAsRefSet_3(blend, mPoints->GetAnims());
  }
  return true;
}

bool CGridGeo2d::FinishActiveBlendSetFallback(NGridGeo::SBlendSet& blend, int count, const uchar* points,
                                              const CVector2f& at) const {
  const float epsilon = 1.f / 65536.f;
  const uchar first = points[0];
  if (count > 1) {
    const CVector2f& a = GetPoints()[first];
    const float ax = at.GetX() - a.GetX(), ay = at.GetY() - a.GetY();
    const float distanceA = ax * ax + ay * ay;
    if (!(distanceA < epsilon * epsilon)) {
      const uchar second = points[1];
      const CVector2f& b = GetPoints()[second];
      const float bx = at.GetX() - b.GetX(), by = at.GetY() - b.GetY();
      const float distanceB = bx * bx + by * by;
      if (distanceB < epsilon * epsilon) {
        FinishSingle(blend, second);
        return true;
      }
      const float toA = CMath::SqrtF(distanceA);
      const float toB = CMath::SqrtF(distanceB);
      const float weight = toB / (toA + toB);
      FinishPair(blend, first, second, weight, 1.f - weight);
      return true;
    }
  }
  FinishSingle(blend, first);
  return true;
}
