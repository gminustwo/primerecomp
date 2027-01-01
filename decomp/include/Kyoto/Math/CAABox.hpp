#pragma once

#include "Kyoto/Math/CVector3f.hpp"

class CLineSeg;
class CPlane;
class CQuad;
class CTransform4f;
class CTri;

// Y is up in Remastered's boxes (GetCenterTop and GetCenterBottom take max.y and min.y);
// the GameCube game is Z-up.
class CAABox {
public:
  // Guess: one bit per axis that is split, which gives GetNumOctTreeChildren's table.
  enum EAxisSplits {
    kAS_None, kAS_X, kAS_Y, kAS_XY, kAS_Z, kAS_XZ, kAS_YZ, kAS_XYZ,
  };

  // Names are guesses. X is left, Y is up and Z is forward.
  enum EBoxFaceId { kBF_Front, kBF_Back, kBF_Right, kBF_Left, kBF_Top, kBF_Bottom };
  enum EBoxEdgeId {
    kBE_Edge0, kBE_Edge1, kBE_Edge2, kBE_Edge3, kBE_Edge4, kBE_Edge5,
    kBE_Edge6, kBE_Edge7, kBE_Edge8, kBE_Edge9, kBE_Edge10, kBE_Edge11,
  };
  // Name is a guess. Corners are numbered as in GetPoint.
  struct SEdgeVertices {
    inline SEdgeVertices(int start, int end) : mStart(start), mEnd(end) {}

    int mStart;
    int mEnd;
  };

  CAABox(CInputStream& in);
  inline CAABox() {} // unset
  inline CAABox(const CVector3f& min, const CVector3f& max) : mMin(min), mMax(max) {}
  void PutTo(COutputStream& out) const;

  static const SEdgeVertices& GetEdgeVertexIndices(int edge);
  static const CVector3f& GetEdgeNormal(int edge);
  static const CVector3f& GetFaceNormal(int face);
  static float DistanceBetween(const CAABox& a, const CAABox& b);
  static int GetNumOctTreeChildren(EAxisSplits splits);

  bool DoBoundsOverlap(const CAABox& other) const;
  bool DoBoundsOverlapXY(const CAABox& other) const;
  bool DoBoundsOverlapXZ(const CAABox& other) const;
  bool DoBoundsOverlapYZ(const CAABox& other) const;
  void AccumulateBounds(const CVector3f& point);
  bool Inside(const CAABox& other) const;
  bool InsidePlane(const CPlane& plane) const;
  float GetHeightFromPlane(const CPlane& plane) const;
  CAABox GetTransformedAABox(const CTransform4f& xf) const;
  CAABox GetTranslatedAABox(const CVector3f& offset) const;
  CAABox MakeScaledAABox(const CVector3f& scale) const;
  CAABox MakeScaledAABoxAroundOrigin(const CVector3f& scale) const;
  CAABox MakePaddedAABox(const CVector3f& padding) const;
  CVector3f GetCenterPoint() const;
  CVector3f GetCenterTop() const;
  CVector3f GetCenterBottom() const;
  CVector3f ClampToBox(const CVector3f& point) const;
  CAABox GetBooleanIntersection(const CAABox& other) const;
  bool Invalid() const;
  float GetSurfaceArea() const;
  float GetVolume() const;
  CVector3f GetPoint(int point) const;
  CVector3f GetPointNormal(int point) const;
  bool PointInside(const CVector3f& point) const;
  CVector3f FurthestPointAlongVector(const CVector3f& dir) const;
  CVector3f ClosestPointAlongVector(const CVector3f& dir) const;
  float DistanceSquaredToPoint(const CVector3f& point) const;
  float GetBoundingRadius() const;
  float GetBoundingRadiusSquared() const;
  CLineSeg GetEdge(EBoxEdgeId edge) const;
  CQuad GetFace(EBoxFaceId face) const;
  CTri GetTri(EBoxFaceId face, int windOffset) const;
  bool TriangleOverlaps(const CVector3f& a, const CVector3f& b, const CVector3f& c) const;
  CAABox MakeOctTreeChildBox(EAxisSplits splits, int child) const;

  inline bool operator==(const CAABox& other) const { return mMin == other.mMin && mMax == other.mMax; }

  const CVector3f& GetMinPoint() const { return mMin; }
  const CVector3f& GetMaxPoint() const { return mMax; }

  static const CAABox skInvertedBox;
  static const CAABox skZeroBox;

private:
  CVector3f mMin;
  CVector3f mMax;
};
CHECK_SIZEOF(CAABox, 0x18);
