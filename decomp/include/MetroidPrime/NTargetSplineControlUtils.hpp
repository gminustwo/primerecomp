#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CConvergence;
class CEntityGOC;
class CStateManager;

// For spline controls that go after a target or turn to it.
namespace NTargetSplineControlUtils {
enum ESplineTargetType : int; // opaque here
enum EPredictPositionFlags {  // names are guesses
  kPPF_None = -1,
  kPPF_Full,
  kPPF_KeepHeight,
};
enum EOffsetInLocalSpace { kOLS_No, kOLS_Yes };

TUniqueId FindTarget(const CStateManager& mgr, const ISplineMotionContext& context, ESplineTargetType type,
                     NSplineMotionGOC::EAllowInactiveTargets allowInactive);
// Stays with the old target unless the new one is closer by the threshold.
TUniqueId FilterTargetsByThreshold(const CStateManager& mgr, const ISplineMotionContext& context, TUniqueId target,
                                   TUniqueId oldTarget, float threshold);
CVector3f PredictTargetPosition(const CStateManager& mgr, const CEntityGOC* target, EPredictPositionFlags flags,
                                float time);
void ApplyConvergence(const ISplineMotionContext& context, CVector3f target, CVector3f& position,
                      rstl::single_ptr< CConvergence >& convergence);
// The way from something to the target; stays as it was if they are at the same place.
void AcquireHeading(const CEntityGOC* target, CTransform4f from, CVector3f position, CVector3f offset,
                    EOffsetInLocalSpace offsetInLocalSpace, CVector3f& heading);
} // namespace NTargetSplineControlUtils
