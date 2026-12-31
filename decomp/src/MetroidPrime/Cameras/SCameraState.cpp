#include "MetroidPrime/Cameras/SCameraState.hpp"

SCameraState::SCameraState(TUniqueId watched, const CTransform4f& xf, CAbsAngle verticalFov,
                           float clipNear, float clipFar)
: mWatchedObject(watched)
, mTransform(xf)
, mVerticalFov(verticalFov)
, mClipNear(clipNear)
, mClipFar(clipFar)
, mFreelookState(NCameraData::kFS_Inactive)
, mNeedsReset(false)
, mFreelookDone(false)
, mFreelook(false)
, mFinished(false)
, mTargetInCombat(false)
, mLineOfSightBlocked(false) {}
