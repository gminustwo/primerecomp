#include "Kyoto/Graphics/CGraphicsMath.hpp"

#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2d.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "libm.h"

static const float skGamma = 2.2f;
static const float skSmallest = 1.1920929e-07f;
static const CTransform4f skRetroToGfxSpace = CTransform4f::Scale(CVector3f(-1.0f, 1.0f, -1.0f));

static inline int RoundToInt(float value) { return int(__builtin_floorf(value + 0.5f)); }

float CGraphicsMath::SRGB_To_Linear(float value) { return powf(value, skGamma); }

float CGraphicsMath::SRGB_To_Linear(uchar value) { return powf(float(value) / 255.0f, skGamma); }

CColor4f CGraphicsMath::SRGB_To_Linear(const CColor4f& color) {
  return CColor4f(powf(color.GetRed(), skGamma), powf(color.GetGreen(), skGamma), powf(color.GetBlue(), skGamma),
                  color.GetAlpha());
}

CColor4f CGraphicsMath::Linear_To_SRGB(const CColor4f& color) {
  return CColor4f(powf(color.GetRed(), 1.0f / skGamma), powf(color.GetGreen(), 1.0f / skGamma),
                  powf(color.GetBlue(), 1.0f / skGamma), color.GetAlpha());
}

float CGraphicsMath::SRGB_MidValue() { return 0.7294118f; }

CVector2f CGraphicsMath::GetViewFrustumNearPlaneDimensions(const SProjectionState& state) {
  switch (state.mType) {
  case SProjectionState::kT_PerspectivePlanes:
  case SProjectionState::kT_Orthographic:
    return CVector2f(state.mRight - state.mLeft, state.mTop - state.mBottom);
  case SProjectionState::kT_Perspective: {
    const float top = state.mNear * tanf(state.mFovY.AsRadians() * 0.5f);
    const float right = top * state.mAspect;
    return CVector2f(right + right, top + top);
  }
  default:
    return CVector2f(0.0f, 0.0f);
  }
}

CVector2d CGraphicsMath::GetViewFrustumNearPlaneDimensionsD(const SProjectionState& state) {
  switch (state.mType) {
  case SProjectionState::kT_PerspectivePlanes:
  case SProjectionState::kT_Orthographic:
    return CVector2d(state.mRight - state.mLeft, state.mTop - state.mBottom);
  case SProjectionState::kT_Perspective: {
    const double near = state.mNear;
    const double top = tan(double(state.mFovY.AsRadians()) * 0.5) * near;
    const double right = top * state.mAspect;
    return CVector2d(right + right, top + top);
  }
  default:
    return CVector2d::skZeroVector;
  }
}

CAABox2f CGraphicsMath::GetNearPlaneFromProj(const SProjectionState& state) {
  switch (state.mType) {
  case SProjectionState::kT_PerspectivePlanes:
  case SProjectionState::kT_Orthographic:
    return CAABox2f(CVector2f(state.mLeft, state.mBottom), CVector2f(state.mRight, state.mTop));
  case SProjectionState::kT_Perspective: {
    const float top = state.mNear * tanf(state.mFovY.AsRadians() * 0.5f);
    const float right = top * state.mAspect;
    return CAABox2f(CVector2f(-right, -top), CVector2f(right, top));
  }
  default:
    return CAABox2f(CVector2f::skZeroVector, CVector2f::skZeroVector);
  }
}

CRelAngle CGraphicsMath::GetHorizontalFovFromVerticalFov(const CAbsAngle& fov, float aspect) {
  const float half = float(atan(double(tanf(fov.AsRadians() * 0.5f) * aspect)));
  return CRelAngle::FromRadians(half + half);
}

CFrustumPlanes CGraphicsMath::RebuildFrustumFromState(const CTransform4f& xf, const SProjectionState& state) {
  switch (state.mType) {
  case SProjectionState::kT_Orthographic:
    return CFrustumPlanes::BuildOrthographic(xf, CAABox2f(state.mLeft, state.mBottom, state.mRight, state.mTop),
                                             state.mNear, state.mFar, CFrustumPlanes::TPlaneMask(0xff));
  case SProjectionState::kT_PerspectivePlanes:
    return CFrustumPlanes::BuildPerspectiveFromNearPlane(
        xf, CAABox2f(state.mLeft, state.mBottom, state.mRight, state.mTop), state.mNear, state.mFar,
        CFrustumPlanes::TPlaneMask(0xff));
  case SProjectionState::kT_Perspective:
    return CFrustumPlanes::BuildPerspectiveFromFOV(xf, state.mFovY, state.mAspect, state.mNear, state.mFar,
                                                   CFrustumPlanes::TPlaneMask(0xff));
  default:
    return CFrustumPlanes();
  }
}

CFrustumPlanes CGraphicsMath::RebuildFrustumWithClipPlanes(const CTransform4f& xf, const SProjectionState& state,
                                                           float near, float far) {
  switch (state.mType) {
  case SProjectionState::kT_Orthographic:
    return CFrustumPlanes::BuildOrthographic(xf, GetNearPlaneFromProj(state), near, far,
                                             CFrustumPlanes::TPlaneMask(0xff));
  case SProjectionState::kT_PerspectivePlanes: {
    const CVector3f topRight = CVector3f(state.mRight, state.mTop, state.mNear).AsNormalizedOrZero();
    const CVector3f bottomLeft = CVector3f(state.mLeft, state.mBottom, state.mNear).AsNormalizedOrZero();
    const float scaleMin = near / bottomLeft.GetZ();
    const CVector2f min(bottomLeft.GetX() * scaleMin, bottomLeft.GetY() * scaleMin);
    const float scaleMax = near / topRight.GetZ();
    const CVector2f max(topRight.GetX() * scaleMax, topRight.GetY() * scaleMax);
    return CFrustumPlanes::BuildPerspectiveFromNearPlane(xf, CAABox2f(min, max), near, far,
                                                         CFrustumPlanes::TPlaneMask(0xff));
  }
  case SProjectionState::kT_Perspective: {
    const CAbsAngle fov = state.mFovY;
    return CFrustumPlanes::BuildPerspectiveFromFOV(xf, fov, state.mAspect, near, far, CFrustumPlanes::TPlaneMask(0xff));
  }
  default:
    return CFrustumPlanes();
  }
}

void CGraphicsMath::SetupOrthoScreenSpaceDraw(CGraphicsTransformCache& transforms, const CAABox2f& box) {
  SetupOrthoScreenSpaceDraw(transforms, box.GetMinPoint().GetX(), box.GetMinPoint().GetY(), box.GetMaxPoint().GetX(),
                            box.GetMaxPoint().GetY());
}

void CGraphicsMath::SetupOrthoScreenSpaceDraw(CGraphicsTransformCache& transforms, float left, float bottom,
                                              float right, float top) {
  const float width = right - left;
  const float height = top - bottom;
  CTransform4f viewToWorld = CTransform4f::RotateY(CRelAngle::FromRadians(3.1415927f));
  viewToWorld.SetTranslation(CVector3f((left + right) * 0.5f, (bottom + top) * 0.5f, 0.0f));
  const SProjectionState projection =
      SProjectionState::BuildOrthographic(width * 0.5f, width * -0.5f, height * -0.5f, height * 0.5f, -1.0f, 1.0f);
  transforms.BindRetroViewToWorld(viewToWorld);
  transforms.BindProjectionState(projection);
}

uint CGraphicsMath::GetPrimitiveCountFromIndexCount(EPrimitive primitive, uint indexCount) {
  switch (int(primitive)) {
  case 0:
    return indexCount;
  case 1:
    return indexCount / 2;
  case 2:
    return indexCount - 1;
  case kPrim_Triangles:
    return indexCount / 3;
  case kPrim_TriangleStrip:
    return indexCount - 2;
  default:
    return 0;
  }
}

static inline CVector2f ScreenToView(const CVector2f& point, const CVector2f& min, const CVector2f& scale,
                                     const CVector2f& planeSize) {
  return CVector2f(planeSize.GetX() * 0.5f - (point.GetX() - min.GetX()) * scale.GetX() * planeSize.GetX(),
                   planeSize.GetY() * ((point.GetY() - min.GetY()) * scale.GetY()) - planeSize.GetY() * 0.5f);
}

CVector2f CGraphicsMath::ConvertScreenToViewSpace(const CVector2f& point, const CVector2f& min, const CVector2f& max,
                                                  const CVector2f& planeSize) {
  const CVector2f scale(FastReciprocalF(max.GetX() - min.GetX()), FastReciprocalF(max.GetY() - min.GetY()));
  return ScreenToView(point, min, scale, planeSize);
}

CVector2d CGraphicsMath::ConvertScreenToViewSpace(const CVector2d& point, const CVector2d& min, const CVector2d& max,
                                                  const CVector2d& planeSize) {
  const double x = 1.0 / (max.GetX() - min.GetX()) * (point.GetX() - min.GetX());
  const double y = 1.0 / (max.GetY() - min.GetY()) * (point.GetY() - min.GetY());
  return CVector2d(planeSize.GetX() * 0.5 - planeSize.GetX() * x, planeSize.GetY() * y - planeSize.GetY() * 0.5);
}

CAABox2f CGraphicsMath::ConvertScreenToViewSpace(const CAABox2f& box, const CVector2f& min, const CVector2f& max,
                                                 const CVector2f& planeSize) {
  const CVector2f scale(FastReciprocalF(max.GetX() - min.GetX()), FastReciprocalF(max.GetY() - min.GetY()));
  const CVector2f a = ScreenToView(box.GetMinPoint(), min, scale, planeSize);
  const CVector2f b = ScreenToView(box.GetMaxPoint(), min, scale, planeSize);
  return CAABox2f(CVector2f(b.GetX(), a.GetY()), CVector2f(a.GetX(), b.GetY()));
}

CMatrix4f CGraphicsMath::BuildProjectionMatrix(const SProjectionState& state) {
  switch (state.mType) {
  case SProjectionState::kT_Orthographic: {
    const float invWidth = 1.0f / (state.mRight - state.mLeft);
    const float invHeight = 1.0f / (state.mTop - state.mBottom);
    const float invDepth = 1.0f / (state.mFar - state.mNear);
    return CMatrix4f(invWidth + invWidth, 0.0f, 0.0f, (state.mRight + state.mLeft) * invWidth, 0.0f,
                     invHeight + invHeight, 0.0f, invHeight * -(state.mTop + state.mBottom), 0.0f, 0.0f,
                     invDepth * -2.0f, invDepth * -(state.mFar + state.mNear), 0.0f, 0.0f, 0.0f, 1.0f);
  }
  case SProjectionState::kT_PerspectivePlanes: {
    const float width = state.mRight - state.mLeft;
    const float height = state.mTop - state.mBottom;
    const float near = state.mNear;
    const float far = state.mFar;
    return CMatrix4f((near + near) / width, 0.0f, -(state.mRight + state.mLeft) / width, 0.0f, 0.0f,
                     (near + near) / height, (state.mTop + state.mBottom) / height, 0.0f, 0.0f, 0.0f,
                     -(far + near) / (far - near), (far * near * -2.0f) / (far - near), 0.0f, 0.0f, -1.0f, 0.0f);
  }
  case SProjectionState::kT_Perspective: {
    const float scale = 1.0f / tanf(state.mFovY.AsRadians() * 0.5f);
    const float near = state.mNear;
    const float far = state.mFar;
    const float invDepth = 1.0f / (near - far);
    return CMatrix4f(scale / state.mAspect, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 0.0f,
                     (near + far) * invDepth, near * (far + far) * invDepth, 0.0f, 0.0f, -1.0f, 0.0f);
  }
  default:
    return CMatrix4f(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
  }
}

CMatrix4f CGraphicsMath::BuildProjectionMatrixInverse(const SProjectionState& state) {
  switch (state.mType) {
  case SProjectionState::kT_Orthographic:
    return CMatrix4f((state.mRight - state.mLeft) * 0.5f, 0.0f, 0.0f, (state.mRight + state.mLeft) * -0.5f, 0.0f,
                     (state.mTop - state.mBottom) * 0.5f, 0.0f, (state.mTop + state.mBottom) * 0.5f, 0.0f, 0.0f,
                     (state.mNear - state.mFar) * 0.5f, (state.mNear + state.mFar) * -0.5f, 0.0f, 0.0f, 0.0f, 1.0f);
  case SProjectionState::kT_PerspectivePlanes: {
    const float near = state.mNear;
    const float far = state.mFar;
    const float scale = 0.5f / near;
    const float depthScale = 0.5f / (near * far);
    return CMatrix4f((state.mRight - state.mLeft) * scale, 0.0f, 0.0f, scale * -(state.mRight + state.mLeft), 0.0f,
                     (state.mTop - state.mBottom) * scale, 0.0f, (state.mTop + state.mBottom) * scale, 0.0f, 0.0f, 0.0f,
                     -1.0f, 0.0f, 0.0f, (near - far) * depthScale, (near + far) * depthScale);
  }
  case SProjectionState::kT_Perspective: {
    const float scale = tanf(state.mFovY.AsRadians() * 0.5f);
    const float near = state.mNear;
    const float far = state.mFar;
    const float depthScale = 0.5f / (near * far);
    return CMatrix4f(scale * state.mAspect, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f,
                     0.0f, (near - far) * depthScale, (near + far) * depthScale);
  }
  default:
    return CMatrix4f(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
  }
}

CAABox CGraphicsMath::ProjectToNormalizedSpace(const CTransform4f& xf, const SProjectionState& state,
                                               const CAABox& box) {
  const CMatrix4f projection = BuildProjectionMatrix(state);
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  CAABox out = CAABox::skInvertedBox;
  const auto add = [&](float x, float y, float z) __attribute__((always_inline)) {
    const CVector3f local = xf.TransposeRotate(CVector3f(x, y, z) - xf.GetTranslation());
    out.AccumulateBounds(projection.MultiplyOneOverW(CVector3f(-local.GetX(), local.GetY(), -local.GetZ())));
  };
  add(min.GetX(), max.GetY(), min.GetZ());
  add(min.GetX(), min.GetY(), min.GetZ());
  add(max.GetX(), min.GetY(), min.GetZ());
  add(max.GetX(), max.GetY(), min.GetZ());
  add(max.GetX(), max.GetY(), max.GetZ());
  add(max.GetX(), min.GetY(), max.GetZ());
  add(min.GetX(), min.GetY(), max.GetZ());
  add(min.GetX(), max.GetY(), max.GetZ());
  return out;
}

const CTransform4f& CGraphicsMath::GetRetroToGfxSpaceTransform() { return skRetroToGfxSpace; }

const CTransform4f& CGraphicsMath::GetGfxToRetroSpaceTransform() { return skRetroToGfxSpace; }

static inline int ClampInt(int value, int min, int max) { return value < min ? min : (value > max ? max : value); }

static inline CVector2i NormalizedToViewport(const CAABox2i& viewport, float x, float y) {
  const int width = viewport.GetWidth();
  const int height = viewport.GetHeight();
  const CVector2i& min = viewport.GetMinPoint();
  const CVector2i& max = viewport.GetMaxPoint();
  return CVector2i(
      ClampInt(RoundToInt((x + 1.0f) * 0.5f * float(width) + float(min.GetX())), min.GetX(), max.GetX()),
      ClampInt(RoundToInt((y + 1.0f) * 0.5f * float(height) + float(min.GetY())), min.GetY(), max.GetY()));
}

// The part of an edge in front of the camera, before the division by W.
static void AccumulateProjectedEdge(CAABox2f& bounds, const CVector4f& a, const CVector4f& b) {
  if (a.GetW() > 0.0f && b.GetW() > 0.0f) {
    const CVector2f start(a.GetX() / a.GetW(), a.GetY() / a.GetW());
    const CVector2f end(b.GetX() / b.GetW(), b.GetY() / b.GetW());
    bounds.AccumulateBounds(start);
    bounds.AccumulateBounds(end);
  } else if ((a.GetW() > 0.0f) != (b.GetW() > 0.0f)) {
    const CVector2f start(a.GetX() / a.GetW(), a.GetY() / a.GetW());
    const float t = a.GetW() / (a.GetW() - b.GetW());
    const CVector2f cut(a.GetX() + t * (b.GetX() - a.GetX()), a.GetY() + t * (b.GetY() - a.GetY()));
    const CVector2f end(b.GetX() / b.GetW(), b.GetY() / b.GetW());
    const float s = -a.GetW() / (b.GetW() - a.GetW());
    const CVector2f mirrored(s * (a.GetX() - b.GetX()) - a.GetX(), s * (a.GetY() - b.GetY()) - a.GetY());
    bounds.AccumulateBounds(start);
    bounds.AccumulateBounds(cut);
    bounds.AccumulateBounds(end);
    bounds.AccumulateBounds(mirrored);
  }
}

static inline CAABox2i NormalizedToViewport(const CAABox2i& viewport, const CAABox2f& box, CAABox2i& out) {
  if (box.GetWidth() > 0.0f && box.GetHeight() > 0.0f) {
    out.AccumulateBounds(NormalizedToViewport(viewport, box.GetMinPoint().GetX(), box.GetMinPoint().GetY()));
    out.AccumulateBounds(NormalizedToViewport(viewport, box.GetMaxPoint().GetX(), box.GetMaxPoint().GetY()));
  }
  return out;
}

CVector2i CGraphicsMath::ProjectToViewportSpace(const CAABox2i& viewport, const CMatrix4f& projection,
                                                const CTransform4f& view, const CVector3f& point) {
  const CVector3f projected = (projection * view).MultiplyOneOverW(point);
  return NormalizedToViewport(viewport, projected.GetX(), projected.GetY());
}

CAABox2i CGraphicsMath::ProjectToViewportSpace(const CAABox2i& viewport, const CMatrix4f& projection,
                                               const CTransform4f& view, const CAABox& box) {
  const CMatrix4f matrix = projection * view;
  CAABox2i out = CAABox2i::BuildInvertedBox();
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  const CVector4f corner0(min.GetX(), max.GetY(), min.GetZ(), 1.0f);
  const CVector4f corner1(min.GetX(), min.GetY(), min.GetZ(), 1.0f);
  const CVector4f corner2(max.GetX(), min.GetY(), min.GetZ(), 1.0f);
  const CVector4f corner3(max.GetX(), max.GetY(), min.GetZ(), 1.0f);
  const CVector4f corner4(max.GetX(), max.GetY(), max.GetZ(), 1.0f);
  const CVector4f corner5(max.GetX(), min.GetY(), max.GetZ(), 1.0f);
  const CVector4f corner6(min.GetX(), min.GetY(), max.GetZ(), 1.0f);
  const CVector4f corner7(min.GetX(), max.GetY(), max.GetZ(), 1.0f);
  const CVector4f a = matrix * corner0;
  const CVector4f b = matrix * corner1;
  const CVector4f c = matrix * corner2;
  const CVector4f d = matrix * corner3;
  const CVector4f e = matrix * corner4;
  const CVector4f f = matrix * corner5;
  const CVector4f g = matrix * corner6;
  const CVector4f h = matrix * corner7;
  CAABox2f bounds = CAABox2f::BuildInvertedBox();
  AccumulateProjectedEdge(bounds, a, b);
  AccumulateProjectedEdge(bounds, b, c);
  AccumulateProjectedEdge(bounds, c, d);
  AccumulateProjectedEdge(bounds, d, a);
  AccumulateProjectedEdge(bounds, a, h);
  AccumulateProjectedEdge(bounds, b, g);
  AccumulateProjectedEdge(bounds, c, f);
  AccumulateProjectedEdge(bounds, d, e);
  AccumulateProjectedEdge(bounds, e, f);
  AccumulateProjectedEdge(bounds, f, g);
  AccumulateProjectedEdge(bounds, g, h);
  AccumulateProjectedEdge(bounds, h, e);
  return NormalizedToViewport(viewport, bounds, out);
}

CAABox2i CGraphicsMath::ProjectToViewportSpace(const CAABox2i& viewport, const CMatrix4f& projection,
                                               const CTransform4f& view, const CSphere& sphere) {
  return ProjectToViewportSpace(viewport, projection, view, sphere.CalculateAABox());
}

CAABox2i CGraphicsMath::ProjectToViewportSpace(const CAABox2i& viewport, const CMatrix4f& projection,
                                               const CTransform4f& view, const CFrustumPlanes& frustum) {
  const CMatrix4f matrix = projection * view;
  CAABox2i out = CAABox2i::BuildInvertedBox();
  const auto& corners = frustum.GetCorners();
  const CVector4f corner0(corners[0].GetX(), corners[0].GetY(), corners[0].GetZ(), 1.0f);
  const CVector4f corner1(corners[1].GetX(), corners[1].GetY(), corners[1].GetZ(), 1.0f);
  const CVector4f corner2(corners[2].GetX(), corners[2].GetY(), corners[2].GetZ(), 1.0f);
  const CVector4f corner3(corners[3].GetX(), corners[3].GetY(), corners[3].GetZ(), 1.0f);
  const CVector4f corner4(corners[4].GetX(), corners[4].GetY(), corners[4].GetZ(), 1.0f);
  const CVector4f corner5(corners[5].GetX(), corners[5].GetY(), corners[5].GetZ(), 1.0f);
  const CVector4f corner6(corners[6].GetX(), corners[6].GetY(), corners[6].GetZ(), 1.0f);
  const CVector4f corner7(corners[7].GetX(), corners[7].GetY(), corners[7].GetZ(), 1.0f);
  const CVector4f a = matrix * corner0;
  const CVector4f b = matrix * corner1;
  const CVector4f c = matrix * corner2;
  const CVector4f d = matrix * corner3;
  const CVector4f e = matrix * corner4;
  const CVector4f f = matrix * corner5;
  const CVector4f g = matrix * corner6;
  const CVector4f h = matrix * corner7;
  CAABox2f bounds = CAABox2f::BuildInvertedBox();
  AccumulateProjectedEdge(bounds, a, b);
  AccumulateProjectedEdge(bounds, b, c);
  AccumulateProjectedEdge(bounds, c, d);
  AccumulateProjectedEdge(bounds, d, a);
  AccumulateProjectedEdge(bounds, e, f);
  AccumulateProjectedEdge(bounds, f, g);
  AccumulateProjectedEdge(bounds, g, h);
  AccumulateProjectedEdge(bounds, h, e);
  AccumulateProjectedEdge(bounds, a, e);
  AccumulateProjectedEdge(bounds, b, f);
  AccumulateProjectedEdge(bounds, c, g);
  AccumulateProjectedEdge(bounds, d, h);
  return NormalizedToViewport(viewport, bounds, out);
}

CTransform4f CGraphicsMath::BuildCameraOrientedTransform(const CTransform4f& camera, const CTransform4f& object) {
  if (object.HasScale()) {
    const float scaleX = (-object.GetColumn(0)).Magnitude();
    const float scaleZ = -object.GetColumn(2).Magnitude();
    const float scaleY = object.GetColumn(1).Magnitude();
    return CTransform4f::FromColumns(-camera.GetColumn(0) * scaleX, camera.GetColumn(1) * scaleY,
                                     camera.GetColumn(2) * scaleZ, object.GetColumn(3));
  }
  return CTransform4f::FromColumns(-camera.GetColumn(0), camera.GetColumn(1), -camera.GetColumn(2),
                                   object.GetColumn(3));
}

CTransform4f CGraphicsMath::BuildCameraTransformToFocusOnObject(const CTransform4f& camera,
                                                                const SProjectionState& state, const CAABox& box) {
  const CAABox local = box.GetTransformedAABox(camera.GetInverse());
  const CVector3f center = local.GetCenterPoint();
  const float halfFovY = state.mFovY.AsRadians() * 0.5f;
  const float halfFovX = float(atan(double(state.mAspect * tanf(halfFovY))));
  const float distanceY =
      (local.GetMaxPoint().GetY() - local.GetMinPoint().GetY()) * 0.5f * FastReciprocalF(tanf(halfFovY));
  const float distanceX = (local.GetMaxPoint().GetX() - local.GetMinPoint().GetX()) * 0.5f *
                          FastReciprocalF(tanf((halfFovX + halfFovX) * 0.5f));
  float distance = distanceX < distanceY ? distanceY : distanceX;
  distance = distance < state.mNear ? state.mNear : distance;
  const CVector3f eye(center.GetX() - distance * 0.0f, center.GetY() - distance * 0.0f,
                      local.GetMinPoint().GetZ() - distance * 1.0f);
  const CVector3f position = camera * eye;
  return CTransform4f(camera.BuildMatrix3f(), position);
}

CTransform4f CGraphicsMath::BuildCameraTransformForCubeFace(const CVector3f& position, ETextureSelection face) {
  const CVector3f up(0.0f, 1.0f, 0.0f);
  const CVector3f forward(0.0f, 0.0f, 1.0f);
  const CVector3f back(0.0f, 0.0f, -1.0f);
  switch (face) {
  case kTSel_CubeFace0:
    return CTransform4f::LookAt(position, position + CVector3f(1.0f, 0.0f, 0.0f), up, 1.9073486e-06f);
  case kTSel_CubeFace1:
    return CTransform4f::LookAt(position, position + CVector3f(-1.0f, 0.0f, 0.0f), up, 1.9073486e-06f);
  case kTSel_CubeFace2:
    return CTransform4f::LookAt(position, position + CVector3f(0.0f, 1.0f, 0.0f), back, 1.9073486e-06f);
  case kTSel_CubeFace3:
    return CTransform4f::LookAt(position, position + CVector3f(0.0f, -1.0f, 0.0f), forward, 1.9073486e-06f);
  case kTSel_CubeFace4:
    return CTransform4f::LookAt(position, position + CVector3f(0.0f, 0.0f, 1.0f), up, 1.9073486e-06f);
  case kTSel_CubeFace5:
    return CTransform4f::LookAt(position, position + CVector3f(0.0f, 0.0f, -1.0f), up, 1.9073486e-06f);
  default:
    return CTransform4f(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
  }
}

CVector3f CGraphicsMath::ProjectToNormalizedSpace(const CTransform4f& xf, const SProjectionState& state,
                                                  const CVector3f& point) {
  const CVector3f local = xf.TransposeRotate(point - xf.GetTranslation());
  const CVector3f view(-local.GetX(), local.GetY(), -local.GetZ());
  return BuildProjectionMatrix(state).MultiplyOneOverW(view);
}

CVector3f CGraphicsMath::ProjectToNormalizedSpace(const CTransform4f& xf, const CMatrix4f& projection,
                                                  const CVector3f& point) {
  const CVector3f local = xf.TransposeRotate(point - xf.GetTranslation());
  return projection.MultiplyOneOverW(CVector3f(-local.GetX(), local.GetY(), -local.GetZ()));
}

CMatrix4f CGraphicsMath::BuildShadowMapViewportMatrix() {
  return CMatrix4f(0.5f, 0.0f, 0.0f, 0.5f, 0.0f, 0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f);
}

CMatrix4f CGraphicsMath::BuildDepthRangeMatrix(float near, float far) {
  return CMatrix4f(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, far - near, near, 0.0f, 0.0f, 0.0f,
                   1.0f);
}

CMatrix4f CGraphicsMath::BuildDepthRangeMatrixInverse(float near, float far) {
  const float scale = 1.0f / (far - near);
  return CMatrix4f(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, scale, scale * -near, 0.0f, 0.0f, 0.0f,
                   1.0f);
}

CAABox CGraphicsMath::BuildBoundsFromFrustum(const CFrustumPlanes& frustum) {
  CAABox bounds = CAABox::skInvertedBox;
  for (int i = 0; i < frustum.GetCorners().size(); ++i) {
    bounds.AccumulateBounds(frustum.GetCorners()[i]);
  }
  return bounds;
}

CAABox CGraphicsMath::BuildBoundsFromFrustum(const CFrustumPlanes& frustum, const CMatrix4f& projection) {
  CAABox bounds = CAABox::skInvertedBox;
  for (int i = 0; i < frustum.GetCorners().size(); ++i) {
    bounds.AccumulateBounds(projection.MultiplyOneOverW(frustum.GetCorners()[i]));
  }
  return bounds;
}

CAABox CGraphicsMath::BuildBoundsFromFrustum(const CFrustumPlanes& frustum, const CTransform4f& xf) {
  CAABox bounds = CAABox::skInvertedBox;
  for (int i = 0; i < frustum.GetCorners().size(); ++i) {
    bounds.AccumulateBounds(xf * frustum.GetCorners()[i]);
  }
  return bounds;
}

void CGraphicsMath::CreateNativeWorldToViewRotation(const CTransform4f& viewToWorld, CTransform4f& worldToView) {
  worldToView = CTransform4f(-viewToWorld.Get(0, 0), -viewToWorld.Get(1, 0), -viewToWorld.Get(2, 0), 0.0f,
                             viewToWorld.Get(0, 1), viewToWorld.Get(1, 1), viewToWorld.Get(2, 1), 0.0f,
                             -viewToWorld.Get(0, 2), -viewToWorld.Get(1, 2), -viewToWorld.Get(2, 2), 0.0f);
}

void CGraphicsMath::CreateNativeWorldToView(const CTransform4f& viewToWorld, CTransform4f& worldToView) {
  CreateNativeWorldToViewRotation(viewToWorld, worldToView);
  const CVector3f origin = viewToWorld.GetTranslation();
  worldToView.SetTranslation(-worldToView.Rotate(origin));
}

float CGraphicsMath::ExtractRetroViewNearDepth(const CMatrix4f& projection) {
  const float scale = projection.Get(2, 2) + projection.Get(3, 2);
  return (projection.Get(3, 3) + projection.Get(2, 3)) / (__builtin_fabsf(scale) < 1e-05f ? skSmallest : scale);
}

float CGraphicsMath::ComputeNdcDepthFromRetroDepth(const CMatrix4f& projection, float depth) {
  const float w = projection.Get(3, 3) - projection.Get(3, 2) * depth;
  return (projection.Get(2, 3) - projection.Get(2, 2) * depth) / (w - skSmallest >= 0.0f ? w : skSmallest);
}

SProjectionState CGraphicsMath::BuildProjectionStateForCube(float near, float far) {
  return SProjectionState::BuildPerspective(CAbsAngle::FromRadians(1.5707964f), 1.0f, near, far);
}

ECullMode CGraphicsMath::PickOppositeCullMode(ECullMode mode) {
  switch (mode) {
  case kCM_None:
    return kCM_None;
  case kCM_Back:
    return kCM_Front;
  default:
    return kCM_Back;
  }
}

float CGraphicsMath::CalculateTangentSpaceScalar(const CVector3f& normal, const CVector3f& tangent,
                                                 const CVector3f& binormal) {
  const float x = normal.GetY() * tangent.GetZ() - normal.GetZ() * tangent.GetY();
  const float y = normal.GetZ() * tangent.GetX() - normal.GetX() * tangent.GetZ();
  const float z = normal.GetX() * tangent.GetY() - normal.GetY() * tangent.GetX();
  return binormal.GetX() * x + y * binormal.GetY() + z * binormal.GetZ() < 0.0f ? -1.0f : 1.0f;
}

float CGraphicsMath::PixelsPerUnit(const CVector2i& viewport, const SProjectionState& state) {
  const float half = tanf(state.mFovY.AsRadians() * 0.5f);
  return float(viewport.GetY()) / (half + half);
}

uchar CGraphicsMath::CalcMipCount(uint size) { return CMath::LogBase2(size) + 1; }

uchar CGraphicsMath::CalcMipCount(uint width, uint height) {
  const uchar across = CMath::LogBase2(width) + 1;
  const uchar down = CMath::LogBase2(height) + 1;
  return across <= down ? down : across;
}

uchar CGraphicsMath::CalcMipCount(uint width, uint height, uint depth) {
  const uchar deep = CMath::LogBase2(depth) + 1;
  const uchar flat = CalcMipCount(width, height);
  return flat <= deep ? deep : flat;
}

CAABox2i CGraphicsMath::ConvertBox2fTo2i(const CAABox2f& box) {
  return CAABox2i(RoundToInt(box.GetMinPoint().GetX()), RoundToInt(box.GetMinPoint().GetY()),
                  RoundToInt(box.GetMaxPoint().GetX()), RoundToInt(box.GetMaxPoint().GetY()));
}

CAABox2f CGraphicsMath::ConvertBox2iTo2f(const CAABox2i& box) {
  return CAABox2f(float(box.GetMinPoint().GetX()), float(box.GetMinPoint().GetY()), float(box.GetMaxPoint().GetX()),
                  float(box.GetMaxPoint().GetY()));
}

CVector4i CGraphicsMath::ConvertVec4fTo4i(const CVector4f& v) {
  return CVector4i(RoundToInt(v.GetX()), RoundToInt(v.GetY()), RoundToInt(v.GetZ()), RoundToInt(v.GetW()));
}

CAABox2i CGraphicsMath::ConvertTopLeftViewportBoxToRetroI(const CAABox2i& box, uint targetHeight) {
  const int x = box.GetMinPoint().GetX();
  const int y = box.GetMinPoint().GetY();
  const int width = box.GetWidth();
  const int height = box.GetHeight();
  const int top = int(targetHeight) - y;
  return CAABox2i(x, top - height, width + x, top);
}

CAABox2i CGraphicsMath::ConvertBottomLeftViewportBoxToRetroI(const CAABox2i& box, uint targetHeight) { return box; }

CAABox2i CGraphicsMath::ConvertViewportBoxToNativeI(const CAABox2i& box, uint targetHeight) {
  const int x = box.GetMinPoint().GetX();
  const int y = box.GetMinPoint().GetY();
  const int width = box.GetWidth();
  const int height = box.GetHeight();
  return CAABox2i(x, y, width + x, height + y);
}

CAABox2i CGraphicsMath::ConvertBottomLeftOriginBoxToNativeI(const CAABox2i& box, uint targetHeight) {
  const int x = box.GetMinPoint().GetX();
  const int y = box.GetMinPoint().GetY();
  const int width = box.GetWidth();
  const int height = box.GetHeight();
  return CAABox2i(x, y, width + x, height + y);
}

CAABox2f CGraphicsMath::ConvertViewportBoxToNativeF(const CAABox2f& box, float targetHeight) {
  const float x = box.GetMinPoint().GetX();
  const float y = box.GetMinPoint().GetY();
  const float width = box.GetWidth();
  const float height = box.GetHeight();
  return CAABox2f(x, y, x + width, y + height);
}

CAABox2i CGraphicsMath::ConvertTopLeftOriginBoxToNativeI(const CAABox2i& box, uint targetHeight) {
  const int x = box.GetMinPoint().GetX();
  const int y = box.GetMinPoint().GetY();
  const int width = box.GetWidth();
  const int height = box.GetHeight();
  const int top = int(targetHeight) - y;
  return CAABox2i(x, top - height, width + x, top);
}

CColor4f CGraphicsMath::BuildPackedMetalValue(float metalness, float roughness, float occlusion) {
  return CColor4f(occlusion, roughness, metalness, 1.0f);
}

float CGraphicsMath::GetMetallicFromMetalValue(const CColor4f& value) { return value.GetBlue(); }

float CGraphicsMath::GetRoughnessFromMetalValue(const CColor4f& value) { return value.GetGreen(); }

float CGraphicsMath::GetDetailAOFromMetalValue(const CColor4f& value) { return value.GetRed(); }

float CGraphicsMath::CalculateGlossFromRoughness(float roughness) { return 1.0f - roughness; }

CColor4f CGraphicsMath::CalculateDiffuseFromBaseColorMetal(const CColor4f& baseColor, const CColor4f& metal) {
  const CColor4f diffuse = CColor4f::ScaleRGB(baseColor, metal.GetRed() * (1.0f - metal.GetBlue()));
  return CColor4f(diffuse.GetRed(), diffuse.GetGreen(), diffuse.GetBlue(), baseColor.GetAlpha());
}

CColor4f CGraphicsMath::CalculateSpecularFromBaseColorMetal(const CColor4f& baseColor, const CColor4f& metal) {
  const float metallic = metal.GetBlue();
  const float dielectric = (1.0f - metallic) * 0.04f;
  return CColor4f::FromVector3f(CVector3f(dielectric + metallic * baseColor.GetRed(),
                                          dielectric + metallic * baseColor.GetGreen(),
                                          dielectric + metallic * baseColor.GetBlue()),
                                1.0f - metal.GetGreen());
}
