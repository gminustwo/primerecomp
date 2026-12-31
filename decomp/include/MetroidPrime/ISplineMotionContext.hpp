#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CEntityGOC;
class CGameSplineTimeData;
class CPathControlGOC;
class CStateManager;

namespace NSplineMotionGOC {
enum EAllowInactiveTargets { kAIT_No, kAIT_Yes };
enum ETargetPreference { kTP_Unknown0, kTP_Unknown1 }; // the two kinds of target a spline motion can look for
} // namespace NSplineMotionGOC

// What a spline control may know of the motion it belongs to.
class ISplineMotionContext {
public:
  virtual ~ISplineMotionContext() {}
  virtual float GetTime() const = 0;
  virtual float GetDeltaTime() const = 0;
  virtual float GetInitialTime() const = 0;
  virtual float GetDuration() const = 0;
  virtual TUniqueId GetUniqueId() const = 0;
  virtual TUniqueId GetTargetObjectId(const CStateManager& mgr, NSplineMotionGOC::ETargetPreference preference,
                                      NSplineMotionGOC::EAllowInactiveTargets allowInactive) const = 0;
  virtual const CEntityGOC* GetEntityGOC() const = 0;
  virtual const CPathControlGOC* GetPathControl(const CStateManager& mgr) const = 0;
  virtual const CGameSplineTimeData* GetGameSplineTimeData() const = 0;
  virtual CVector3f GetCentroidOfMovedObjects(const CStateManager& mgr) const = 0;
  virtual bool IsLooping() const = 0;
  virtual bool ReversesAtEnd() const = 0;
  virtual bool IsMovingForward() const = 0;
  virtual bool ReachedEndPoint() const = 0;
  virtual bool ApplyRotationAsAngularVelocity() const = 0;
  virtual bool LocalSpaceRotation() const = 0;
};
