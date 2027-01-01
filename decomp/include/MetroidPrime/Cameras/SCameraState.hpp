#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Where a camera is, and what its behaviors want of it. One after the other changes the next frame's.
struct SCameraState {
  SCameraState(TUniqueId watched, const CTransform4f& xf, CAbsAngle verticalFov, float clipNear,
               float clipFar);

  TUniqueId mWatchedObject;
  rstl::optional_object< CEulerAngles > mFreelookAngles;
  rstl::optional_object< CVector3f > mDesiredPosition;
  rstl::optional_object< CVector3f > mDesiredLookAtPosition;
  CTransform4f mTransform;
  CAbsAngle mVerticalFov;
  float mClipNear;
  float mClipFar;
  NCameraData::EFreelookState mFreelookState; // only the free look that overrides others sets it
  bool mNeedsReset : 1; // the camera stays as it is until the manager resets it
  bool mFreelookDone : 1; // guess: it looks where the target goes again
  bool mFreelook : 1;
  bool mFinished : 1; // the shot or the interpolation is over
  bool mTargetInCombat : 1;
  bool mLineOfSightBlocked : 1; // the only one that lasts
};
CHECK_SIZEOF(SCameraState, 0x7c);
CHECK_OFFSETOF(SCameraState, mFreelookAngles, 0x4);
CHECK_OFFSETOF(SCameraState, mDesiredPosition, 0x18);
CHECK_OFFSETOF(SCameraState, mDesiredLookAtPosition, 0x28);
CHECK_OFFSETOF(SCameraState, mTransform, 0x38);
CHECK_OFFSETOF(SCameraState, mVerticalFov, 0x68);
CHECK_OFFSETOF(SCameraState, mFreelookState, 0x74);
