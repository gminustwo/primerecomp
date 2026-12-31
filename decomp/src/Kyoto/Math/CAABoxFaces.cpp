// The rest of CAABox: what its faces and edges are. Apart from CAABox.cpp so that its sidecar can keep
// the checker's int arguments in range (a vertex offset past 3 reads the stack).
#include "Kyoto/Math/CAABox.hpp"

#include "Kyoto/Math/CLineSeg.hpp"
#include "Kyoto/Math/CQuad.hpp"
#include "Kyoto/Math/CTri.hpp"

const CAABox::SEdgeVertices& CAABox::GetEdgeVertexIndices(int edge) {
  static const SEdgeVertices kEdges[12] = {
      SEdgeVertices(4, 0), SEdgeVertices(0, 1), SEdgeVertices(1, 5), SEdgeVertices(5, 4),
      SEdgeVertices(7, 3), SEdgeVertices(3, 2), SEdgeVertices(2, 6), SEdgeVertices(6, 7),
      SEdgeVertices(4, 6), SEdgeVertices(0, 2), SEdgeVertices(1, 3), SEdgeVertices(5, 7),
  };
  return kEdges[edge];
}

// Left (+X) comes before right here, but GetFace's face 2 is the one at min.x.
const CVector3f& CAABox::GetFaceNormal(int face) {
  static const CVector3f kNormals[6] = {
      CVector3f::skBackVector,  CVector3f::skForwardVector, CVector3f::skLeftVector,
      CVector3f::skRightVector, CVector3f::skUpVector,      CVector3f::skDownVector,
  };
  return kNormals[face];
}

CLineSeg CAABox::GetEdge(EBoxEdgeId edge) const {
  const CVector3f& a = mMin;
  const CVector3f& b = mMax;
  switch (edge) {
  default:
  case kBE_Edge0:
    return CLineSeg(CVector3f(a.GetX(), b.GetY(), a.GetZ()), a);
  case kBE_Edge1:
    return CLineSeg(a, CVector3f(b.GetX(), a.GetY(), a.GetZ()));
  case kBE_Edge2:
    return CLineSeg(CVector3f(b.GetX(), a.GetY(), a.GetZ()), CVector3f(b.GetX(), b.GetY(), a.GetZ()));
  case kBE_Edge3:
    return CLineSeg(CVector3f(b.GetX(), b.GetY(), a.GetZ()), CVector3f(a.GetX(), b.GetY(), a.GetZ()));
  case kBE_Edge4:
    return CLineSeg(b, CVector3f(b.GetX(), a.GetY(), b.GetZ()));
  case kBE_Edge5:
    return CLineSeg(CVector3f(b.GetX(), a.GetY(), b.GetZ()), CVector3f(a.GetX(), a.GetY(), b.GetZ()));
  case kBE_Edge6:
    return CLineSeg(CVector3f(a.GetX(), a.GetY(), b.GetZ()), CVector3f(a.GetX(), b.GetY(), b.GetZ()));
  case kBE_Edge7:
    return CLineSeg(CVector3f(a.GetX(), b.GetY(), b.GetZ()), b);
  case kBE_Edge8:
    return CLineSeg(CVector3f(a.GetX(), b.GetY(), a.GetZ()), CVector3f(a.GetX(), b.GetY(), b.GetZ()));
  case kBE_Edge9:
    return CLineSeg(a, CVector3f(a.GetX(), a.GetY(), b.GetZ()));
  case kBE_Edge10:
    return CLineSeg(CVector3f(b.GetX(), a.GetY(), a.GetZ()), CVector3f(b.GetX(), a.GetY(), b.GetZ()));
  case kBE_Edge11:
    return CLineSeg(CVector3f(b.GetX(), b.GetY(), a.GetZ()), b);
  }
}

// Name is a guess: GetFace and GetTri each have a copy.
static inline void GetFacePoints(const CVector3f& a, const CVector3f& b, CAABox::EBoxFaceId face,
                                 CVector3f* points) {
  switch (face) {
  default:
  case CAABox::kBF_Front:
    points[0] = CVector3f(a.GetX(), b.GetY(), a.GetZ());
    points[1] = CVector3f(b.GetX(), b.GetY(), a.GetZ());
    points[2] = CVector3f(b.GetX(), a.GetY(), a.GetZ());
    points[3] = CVector3f(a.GetX(), a.GetY(), a.GetZ());
    break;
  case CAABox::kBF_Back:
    points[0] = CVector3f(b.GetX(), b.GetY(), b.GetZ());
    points[1] = CVector3f(a.GetX(), b.GetY(), b.GetZ());
    points[2] = CVector3f(a.GetX(), a.GetY(), b.GetZ());
    points[3] = CVector3f(b.GetX(), a.GetY(), b.GetZ());
    break;
  case CAABox::kBF_Right:
    points[0] = CVector3f(a.GetX(), b.GetY(), b.GetZ());
    points[1] = CVector3f(a.GetX(), b.GetY(), a.GetZ());
    points[2] = CVector3f(a.GetX(), a.GetY(), a.GetZ());
    points[3] = CVector3f(a.GetX(), a.GetY(), b.GetZ());
    break;
  case CAABox::kBF_Left:
    points[0] = CVector3f(b.GetX(), b.GetY(), a.GetZ());
    points[1] = CVector3f(b.GetX(), b.GetY(), b.GetZ());
    points[2] = CVector3f(b.GetX(), a.GetY(), b.GetZ());
    points[3] = CVector3f(b.GetX(), a.GetY(), a.GetZ());
    break;
  case CAABox::kBF_Top:
    points[0] = CVector3f(a.GetX(), b.GetY(), b.GetZ());
    points[1] = CVector3f(b.GetX(), b.GetY(), b.GetZ());
    points[2] = CVector3f(b.GetX(), b.GetY(), a.GetZ());
    points[3] = CVector3f(a.GetX(), b.GetY(), a.GetZ());
    break;
  case CAABox::kBF_Bottom:
    points[0] = CVector3f(a.GetX(), a.GetY(), a.GetZ());
    points[1] = CVector3f(b.GetX(), a.GetY(), a.GetZ());
    points[2] = CVector3f(b.GetX(), a.GetY(), b.GetZ());
    points[3] = CVector3f(a.GetX(), a.GetY(), b.GetZ());
    break;
  }
}

CQuad CAABox::GetFace(EBoxFaceId face) const {
  CVector3f points[4];
  GetFacePoints(mMin, mMax, face, points);
  return CQuad(points[0], points[1], points[2], points[3]);
}

CTri CAABox::GetTri(EBoxFaceId face, int windOffset) const {
  CVector3f points[4];
  GetFacePoints(mMin, mMax, face, points);
  return CTri(points[windOffset], points[(windOffset + 1) % 4], points[(windOffset + 2) % 4]);
}
