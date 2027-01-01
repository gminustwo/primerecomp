#include "Kyoto/Graphics/SProjectionState.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "libm.h"

SProjectionState::SProjectionState()
: mType(kT_None)
, mFovY(CAbsAngle::FromRadians(0.0f))
, mAspect(1.0f)
, mRight(0.0f)
, mLeft(0.0f)
, mBottom(0.0f)
, mTop(0.0f)
, mNear(1.0f)
, mFar(1.0f) {}

SProjectionState SProjectionState::BuildPerspective(const CAbsAngle& fovY, float aspect, float near,
                                                    float far) {
  const float top = tanf(fovY.AsRadians() * 0.5f) * near;
  const float right = top * aspect;
  return SProjectionState(kT_Perspective, fovY, aspect, right, -right, -top, top, near, far);
}

SProjectionState SProjectionState::BuildPerspective(float right, float left, float bottom,
                                                    float top, float near, float far) {
  return SProjectionState(kT_PerspectivePlanes, CAbsAngle::FromRadians(0.0f), 1.0f, right, left,
                          bottom, top, near, far);
}

SProjectionState SProjectionState::BuildOrthographic(float right, float left, float bottom,
                                                     float top, float near, float far) {
  return SProjectionState(kT_Orthographic, CAbsAngle::FromRadians(0.0f), 1.0f, right, left, bottom,
                          top, near, far);
}

SProjectionState SProjectionState::BuildOrthographic(const CAABox& box) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  return BuildOrthographic(max.GetX(), min.GetX(), min.GetY(), max.GetY(), min.GetZ(), max.GetZ());
}

SProjectionState SProjectionState::BuildNormalizedOrthographic() {
  return BuildOrthographic(1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
}

SProjectionState SProjectionState::BuildOriginCenteredOrthographic(float width, float height,
                                                                   float near, float far) {
  return BuildOrthographic(width * 0.5f, width * -0.5f, height * -0.5f, height * 0.5f, near, far);
}
