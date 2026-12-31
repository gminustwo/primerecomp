#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CDataStream;
class COutputStream;

// The names of the fields in this file are guesses.
namespace NGridGeo {
// Up to three points of a grid, and how much of each.
struct SPointSet {
  inline SPointSet() : mCount(0), mPoints{}, mWeights{} {}

  // The sum of the points' values.
  inline double Blend(const float* values) const {
    double sum = mWeights[0] * values[mPoints[0]];
    for (uint i = 1; i < mCount; ++i) {
      sum += static_cast< double >(mWeights[i]) * static_cast< double >(values[mPoints[i]]);
    }
    return sum;
  }

  uint FindMostSignificant() const;

  uchar mCount;
  uchar mPoints[3];
  float mWeights[3];
};
CHECK_SIZEOF(SPointSet, 0x10);

// Where in a grid something is.
struct SBlendSet {
  inline explicit SBlendSet(bool merge = false) : mTimes{}, mMerge(merge) {}

  // These make mAnims of one, two or three points. The second and third use the other set's mPoints.
  void BuildAsRefSet_1(int point, const uchar* anims);
  void BuildAsRefSet_2(const SBlendSet& points, const uchar* anims);
  void BuildAsRefSet_3(const SBlendSet& points, const uchar* anims);

  SPointSet mPoints;
  SPointSet mAnims; // the same, or with mMerge the animations of the points, each of them only once
  float mTimes[3]; // where these animations are
  uint mMerge;
};
CHECK_SIZEOF(SBlendSet, 0x30);
// A triangle's corners and the number of its scale.
struct SGridTri {
  // How much of each corner a point is made of.
  CVector3f CalculateBarycentricCoords(const CVector2f& at, const CVector2f* points, const float* scales) const;

  uchar mPoints[3];
  uchar mScale;
};
CHECK_SIZEOF(SGridTri, 0x4);
} // namespace NGridGeo

// Which animation each point of a grid plays, and how long they are.
class CGridPointData {
public:
  CGridPointData(uchar count, bool sameDuration);
  static CGridPointData* New(uchar count, bool sameDuration);
  static CGridPointData* Load(CDataStream& in);
  void ReadIntoMemory(CDataStream& in);
  void PutTo(COutputStream& out) const;

  // The game inlines these; the names are guesses.
  inline int GetCount() const { return mCount; }
  inline int GetMainAnim() const { return mMainAnim; }
  inline bool HasSameDuration() const { return mSameDuration; }
  inline bool GetMerge() const { return mMerge; }
  inline uchar GetMovementParts() const { return mMovementParts; }
  inline uchar GetAnim(int point) const { return Anims()[point]; }
  inline const uchar* GetAnims() const { return Anims(); }
  inline const float* GetDurations() const {
    return reinterpret_cast< const float* >(reinterpret_cast< const char* >(this) + mDurationsOffset);
  }

private:
  static inline int SizeOf(uchar count, bool sameDuration) {
    return 4 + count + (sameDuration ? 1 : count) * int(sizeof(float));
  }
  inline uchar* Anims() const { return reinterpret_cast< uchar* >(const_cast< CGridPointData* >(this) + 1); }
  inline int GetDurationsSize() const { return (mSameDuration ? 1 : mCount) * int(sizeof(float)); }

  uchar mCount;
  signed char mMainAnim; // whose events come and which moves the character, or -1
  uchar mSameDuration : 1;
  uchar mMerge : 1;
  uchar mMovementParts : 3;
  uchar x2_5_ : 3;
  uchar mDurationsOffset;
  // The animation of each point follows, then the durations.
};
CHECK_SIZEOF(CGridPointData, 0x4);

// Where the points of a grid are.
class CGridGeoInfo {
public:
  CGridGeoInfo();
  virtual ~CGridGeoInfo();
  virtual bool SetupActiveBlend(NGridGeo::SBlendSet& blend, const float* parms) const = 0;

  static CGridGeoInfo* Load(CDataStream& in);
  void SetPointData(CGridPointData* points); // now owns it

  inline const CGridPointData& GetPointData() const { return *mPoints; }

protected:
  inline void FinishSingle(NGridGeo::SBlendSet& blend, uchar point) const;
  inline void FinishPair(NGridGeo::SBlendSet& blend, uchar first, uchar second, float firstWeight, float weight) const;

  rstl::single_ptr< CGridPointData > mPoints;
};
CHECK_SIZEOF(CGridGeoInfo, 0x10);

// On a line.
class CGridGeo1d : public CGridGeoInfo {
public:
  CGridGeo1d();
  ~CGridGeo1d() override;
  static CGridGeo1d* New(int count);
  static CGridGeo1d* Load(CDataStream& in);
  void ReadIntoMemory(CDataStream& in);

  bool SetupActiveBlend(NGridGeo::SBlendSet& blend, const float* parms) const override;

private:
  inline float* Positions() const { return reinterpret_cast< float* >(const_cast< CGridGeo1d* >(this) + 1); }

  float mOffset;
  float mScale;
  // The positions of the points follow, in order.
};
CHECK_SIZEOF(CGridGeo1d, 0x18);

// In a plane, with triangles between them.
class CGridGeo2d : public CGridGeoInfo {
public:
  CGridGeo2d(uchar nodeCount, uchar pointCount, uchar scaleCount);
  ~CGridGeo2d() override;
  static CGridGeo2d* New(uchar nodeCount, uchar pointCount, uchar scaleCount);
  static CGridGeo2d* Load(CDataStream& in);
  void ReadIntoMemory(CDataStream& in);

  // Four bytes: its corners and the number of its scale.
  const uchar* FindTri(const CVector2f& at) const;
  bool SetupActiveBlend(NGridGeo::SBlendSet& blend, const float* parms) const override;
  bool FinishActiveBlendSetFallback(NGridGeo::SBlendSet& blend, int count, const uchar* points, const CVector2f& at) const;

private:
  // A tree: a line from a point in the direction of another one, and the nodes on both sides of it. Those with the
  // highest bit are triangles.
  typedef uchar TNode[4];

  inline TNode* Nodes() const { return reinterpret_cast< TNode* >(const_cast< CGridGeo2d* >(this) + 1); }
  inline const CVector2f* GetPoints() const {
    return reinterpret_cast< const CVector2f* >(reinterpret_cast< const char* >(this) + mPointsOffset);
  }
  inline const float* GetScales() const {
    return reinterpret_cast< const float* >(reinterpret_cast< const char* >(this) + mScalesOffset);
  }

  CVector2f mOffset;
  CVector2f mScale;
  ushort mPointsOffset;
  ushort mScalesOffset; // one divided by twice the area of a triangle
  uchar mNodeCount;
  uchar mPointCount;
  uchar mScaleCount;
  uchar x27_;
  // The nodes follow, then the points and the scales.
};
CHECK_SIZEOF(CGridGeo2d, 0x28);
