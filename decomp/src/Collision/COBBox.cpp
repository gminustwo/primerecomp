#include "Collision/COBBox.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CLineSeg.hpp"
#include "Kyoto/Math/CQuad.hpp"
#include "Kyoto/Math/CTri.hpp"

COBBox::COBBox(const CTransform4f& xf, const CVector3f& extents)
: mTransform(xf), mExtents(extents) {}

COBBox::COBBox(const COBBox& box, const CTransform4f& xf)
: mTransform(xf * box.mTransform), mExtents(box.mExtents) {}

COBBox::COBBox(CInputStream& in) : mTransform(in), mExtents(in) {}

void COBBox::PutTo(COutputStream& out) const {
  mTransform.PutTo(out);
  mExtents.PutTo(out);
}

CAABox COBBox::CalculateAABox(const CTransform4f& xf) const {
  return CAABox(-mExtents, mExtents).GetTransformedAABox(xf * mTransform);
}

CAABox COBBox::CalculateAABox() const {
  return CAABox(-mExtents, mExtents).GetTransformedAABox(mTransform);
}

COBBox COBBox::FromAABox(const CAABox& box, const CTransform4f& xf) {
  const CVector3f center = box.GetCenterPoint();
  const CVector3f extents = box.GetMaxPoint() - center;
  return COBBox(xf * CTransform4f::Translate(center), extents);
}

COBBox COBBox::FromAABox(const CAABox& box) {
  const CVector3f center = box.GetCenterPoint();
  const CVector3f extents = box.GetMaxPoint() - center;
  return COBBox(CTransform4f::Translate(center), extents);
}

CQuad COBBox::GetFace(EBoxFaceId face) const {
  const float x = mExtents.GetX();
  const float y = mExtents.GetY();
  const float z = mExtents.GetZ();
  CVector3f points[4];
  switch (face) {
  default:
  case kBF_Front:
    points[0] = GetCorner(x, y, -z);
    points[1] = GetCorner(x, -y, -z);
    points[2] = GetCorner(-x, -y, -z);
    points[3] = GetCorner(-x, y, -z);
    break;
  case kBF_Back:
    points[0] = GetCorner(-x, y, z);
    points[1] = GetCorner(-x, -y, z);
    points[2] = GetCorner(x, -y, z);
    points[3] = GetCorner(x, y, z);
    break;
  case kBF_Left:
    points[0] = GetCorner(x, y, z);
    points[1] = GetCorner(x, -y, z);
    points[2] = GetCorner(x, -y, -z);
    points[3] = GetCorner(x, y, -z);
    break;
  case kBF_Right:
    points[0] = GetCorner(-x, y, -z);
    points[1] = GetCorner(-x, -y, -z);
    points[2] = GetCorner(-x, -y, z);
    points[3] = GetCorner(-x, y, z);
    break;
  case kBF_Top:
    points[0] = GetCorner(x, y, z);
    points[1] = GetCorner(x, y, -z);
    points[2] = GetCorner(-x, y, -z);
    points[3] = GetCorner(-x, y, z);
    break;
  case kBF_Bottom:
    points[0] = GetCorner(x, -y, -z);
    points[1] = GetCorner(x, -y, z);
    points[2] = GetCorner(-x, -y, z);
    points[3] = GetCorner(-x, -y, -z);
    break;
  }
  return CQuad(points[0], points[1], points[2], points[3]);
}

CTri COBBox::GetTri(EBoxFaceId face, int windOffset) const {
  const float x = mExtents.GetX();
  const float y = mExtents.GetY();
  const float z = mExtents.GetZ();
  CVector3f points[4] = {GetCorner(x, y, -z), GetCorner(x, -y, -z), GetCorner(-x, -y, -z),
                         GetCorner(-x, y, -z)};
  switch (face) {
  default:
  case kBF_Front:
    points[0] = GetCorner(x, y, -z);
    points[1] = GetCorner(x, -y, -z);
    points[2] = GetCorner(-x, -y, -z);
    points[3] = GetCorner(-x, y, -z);
    break;
  case kBF_Back:
    points[0] = GetCorner(-x, y, z);
    points[1] = GetCorner(-x, -y, z);
    points[2] = GetCorner(x, -y, z);
    points[3] = GetCorner(x, y, z);
    break;
  case kBF_Left:
    points[0] = GetCorner(x, y, z);
    points[1] = GetCorner(x, -y, z);
    points[2] = GetCorner(x, -y, -z);
    points[3] = GetCorner(x, y, -z);
    break;
  case kBF_Right:
    points[0] = GetCorner(-x, y, -z);
    points[1] = GetCorner(-x, -y, -z);
    points[2] = GetCorner(-x, -y, z);
    points[3] = GetCorner(-x, y, z);
    break;
  case kBF_Top:
    points[0] = GetCorner(x, y, z);
    points[1] = GetCorner(x, y, -z);
    points[2] = GetCorner(-x, y, -z);
    points[3] = GetCorner(-x, y, z);
    break;
  case kBF_Bottom:
    points[0] = GetCorner(x, -y, -z);
    points[1] = GetCorner(x, -y, z);
    points[2] = GetCorner(-x, -y, z);
    points[3] = GetCorner(-x, -y, -z);
    break;
  }
  return CTri(points[windOffset], points[(windOffset + 1) % 4], points[(windOffset + 2) % 4]);
}

CLineSeg COBBox::GetEdge(EBoxEdgeId edge) const {
  const float x = mExtents.GetX();
  const float y = mExtents.GetY();
  const float z = mExtents.GetZ();
  CVector3f start;
  CVector3f end;
  switch (edge) {
  default:
  case kBE_Edge0:
    start = GetCorner(x, y, -z);
    end = GetCorner(x, -y, -z);
    break;
  case kBE_Edge1:
    start = GetCorner(x, -y, -z);
    end = GetCorner(-x, -y, -z);
    break;
  case kBE_Edge2:
    start = GetCorner(-x, -y, -z);
    end = GetCorner(-x, y, -z);
    break;
  case kBE_Edge3:
    start = GetCorner(-x, y, -z);
    end = GetCorner(x, y, -z);
    break;
  case kBE_Edge4:
    start = GetCorner(-x, y, z);
    end = GetCorner(-x, -y, z);
    break;
  case kBE_Edge5:
    start = GetCorner(-x, -y, z);
    end = GetCorner(x, -y, z);
    break;
  case kBE_Edge6:
    start = GetCorner(x, -y, z);
    end = GetCorner(x, y, z);
    break;
  case kBE_Edge7:
    start = GetCorner(x, y, z);
    end = GetCorner(-x, y, z);
    break;
  case kBE_Edge8:
    start = GetCorner(x, y, -z);
    end = GetCorner(x, y, z);
    break;
  case kBE_Edge9:
    start = GetCorner(x, -y, -z);
    end = GetCorner(x, -y, z);
    break;
  case kBE_Edge10:
    start = GetCorner(-x, -y, -z);
    end = GetCorner(-x, -y, z);
    break;
  case kBE_Edge11:
    start = GetCorner(-x, y, -z);
    end = GetCorner(-x, y, z);
    break;
  }
  return CLineSeg(start, end);
}

bool COBBox::IntersectsAABox(const CAABox& box) const { return OBBIntersectsBox(FromAABox(box)); }

// Looks for a separating plane along each box's axes, then along their cross products.
bool COBBox::OBBIntersectsBox(const COBBox& other) const {
  const float kEpsilon = 1.1920929e-07f;
  const CVector3f axes[3] = {mTransform.GetColumn(0), mTransform.GetColumn(1),
                             mTransform.GetColumn(2)};
  const CVector3f otherAxes[3] = {other.mTransform.GetColumn(0), other.mTransform.GetColumn(1),
                                  other.mTransform.GetColumn(2)};
  const CVector3f delta = other.mTransform.GetColumn(3) - mTransform.GetColumn(3);
  const float t[3] = {CVector3f::Dot(delta, axes[0]), CVector3f::Dot(delta, axes[1]),
                      CVector3f::Dot(delta, axes[2])};
  const float* ea = mExtents.GetPtr();
  const float* eb = other.mExtents.GetPtr();

  float r[3][3];
  float a[3][3];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      r[i][j] = CVector3f::Dot(axes[i], otherAxes[j]);
      a[i][j] = __builtin_fabsf(r[i][j]);
    }
  }

  for (int i = 0; i < 3; ++i) {
    const float reach = ea[i] + (eb[0] * a[i][0] + eb[1] * a[i][1] + eb[2] * a[i][2]);
    if (__builtin_fabsf(t[i]) > reach + kEpsilon) {
      return false;
    }
  }
  for (int j = 0; j < 3; ++j) {
    const float reach = eb[j] + (ea[0] * a[0][j] + ea[1] * a[1][j] + ea[2] * a[2][j]);
    if (__builtin_fabsf(t[0] * r[0][j] + t[1] * r[1][j] + t[2] * r[2][j]) > reach + kEpsilon) {
      return false;
    }
  }
  for (int i = 0; i < 3; ++i) {
    const int i1 = (i + 1) % 3;
    const int i2 = (i + 2) % 3;
    for (int j = 0; j < 3; ++j) {
      const int j1 = (j + 1) % 3;
      const int j2 = (j + 2) % 3;
      const float reach = (ea[i1] * a[i2][j] + ea[i2] * a[i1][j]) +
                          (eb[j1] * a[i][j2] + eb[j2] * a[i][j1]);
      if (__builtin_fabsf(t[i2] * r[i1][j] - t[i1] * r[i2][j]) > reach + kEpsilon) {
        return false;
      }
    }
  }
  return true;
}

bool COBBox::PointInside(const CVector3f& point, float epsilon) const {
  const CVector3f delta = point - mTransform.GetColumn(3);
  for (int i = 0; i < 3; ++i) {
    const float reach = CVector3f::skOneVector.GetPtr()[i] * epsilon + mExtents.GetPtr()[i];
    if (__builtin_fabsf(CVector3f::Dot(delta, mTransform.GetColumn(i))) - reach > 0.f) {
      return false;
    }
  }
  return true;
}

bool COBBox::PointInside(const CVector3f& point) const { return PointInside(point, 0.f); }

CVector3f COBBox::ClampToAxis(int axis, const CVector3f& point) const {
  const CVector3f dir = mTransform.GetColumn(axis);
  const float extent = mExtents.GetPtr()[axis];
  const float distance = CVector3f::Dot(point - mTransform.GetColumn(3), dir);
  if (distance > extent) {
    return point - dir * (distance - extent);
  }
  if (extent < -distance) {
    return point - dir * (extent + distance);
  }
  return point;
}

CVector3f COBBox::ClampToBox(const CVector3f& point) const {
  return ClampToAxis(2, ClampToAxis(1, ClampToAxis(0, point)));
}
