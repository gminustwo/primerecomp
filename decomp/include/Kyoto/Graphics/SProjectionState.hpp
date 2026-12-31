#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "types.h"

class CAABox;

// How a camera projects what it sees. The names of the type's values are guesses.
struct SProjectionState {
  enum EType { kT_None = -1, kT_Perspective, kT_PerspectivePlanes, kT_Orthographic };

  SProjectionState();

  static SProjectionState BuildPerspective(const CAbsAngle& fovY, float aspect, float near,
                                           float far);
  static SProjectionState BuildPerspective(float right, float left, float bottom, float top,
                                           float near, float far);
  static SProjectionState BuildOrthographic(float right, float left, float bottom, float top,
                                            float near, float far);
  static SProjectionState BuildOrthographic(const CAABox& box);
  static SProjectionState BuildNormalizedOrthographic();
  static SProjectionState BuildOriginCenteredOrthographic(float width, float height, float near,
                                                          float far);

  EType mType;
  CAbsAngle mFovY;
  float mAspect;
  float mRight;
  float mLeft;
  float mBottom;
  float mTop;
  float mNear;
  float mFar;

private:
  SProjectionState(EType type, const CAbsAngle& fovY, float aspect, float right, float left,
                   float bottom, float top, float near, float far)
  : mType(type)
  , mFovY(fovY)
  , mAspect(aspect)
  , mRight(right)
  , mLeft(left)
  , mBottom(bottom)
  , mTop(top)
  , mNear(near)
  , mFar(far) {}
};
CHECK_SIZEOF(SProjectionState, 0x24);
