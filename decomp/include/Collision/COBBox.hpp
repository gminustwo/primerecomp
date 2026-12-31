#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

class CAABox;
class CLineSeg;
class CQuad;
class CTri;

class COBBox {
public:
  // Names are guesses. X is left, Y is up and Z is forward.
  enum EBoxFaceId { kBF_Front, kBF_Back, kBF_Left, kBF_Right, kBF_Top, kBF_Bottom };
  enum EBoxEdgeId {
    kBE_Edge0, kBE_Edge1, kBE_Edge2, kBE_Edge3, kBE_Edge4, kBE_Edge5,
    kBE_Edge6, kBE_Edge7, kBE_Edge8, kBE_Edge9, kBE_Edge10, kBE_Edge11,
  };

  COBBox(const CTransform4f& xf, const CVector3f& extents);
  COBBox(const COBBox& box, const CTransform4f& xf);
  COBBox(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static COBBox FromAABox(const CAABox& box, const CTransform4f& xf);
  static COBBox FromAABox(const CAABox& box);

  CAABox CalculateAABox(const CTransform4f& xf) const;
  CAABox CalculateAABox() const;
  CQuad GetFace(EBoxFaceId face) const;
  CTri GetTri(EBoxFaceId face, int windOffset) const;
  CLineSeg GetEdge(EBoxEdgeId edge) const;
  bool IntersectsAABox(const CAABox& box) const;
  bool OBBIntersectsBox(const COBBox& other) const;
  bool PointInside(const CVector3f& point, float epsilon) const;
  bool PointInside(const CVector3f& point) const;
  CVector3f ClampToAxis(int axis, const CVector3f& point) const;
  CVector3f ClampToBox(const CVector3f& point) const;

  const CTransform4f& GetTransform() const { return mTransform; }
  const CVector3f& GetSize() const { return mExtents; }

private:
  friend class CEvalCharId;

  // Name is a guess: always inlined. The signs pick a corner.
  inline CVector3f GetCorner(float x, float y, float z) const {
    return mTransform * CVector3f(x, y, z);
  }

  CTransform4f mTransform;
  CVector3f mExtents; // half the size
};
CHECK_SIZEOF(COBBox, 0x3c);
