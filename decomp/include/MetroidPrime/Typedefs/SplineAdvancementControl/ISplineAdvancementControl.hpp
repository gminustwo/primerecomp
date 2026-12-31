#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/NGameSpline.hpp"
#include "MetroidPrime/ScriptLoader/SLdrISplineAdvancementControl.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CMotionSpline;
class CStateManager;

// How something gets on along a path, from 0 at its start to 1 at its end.
class ISplineAdvancementControl : public ITypedefInterface {
public:
  ISplineAdvancementControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ISplineAdvancementControl() override;

  TYPEDEF_INTERFACE(SplineAdvancementControl);

  virtual void Configure(CStateManager& mgr, const CMotionSpline& path, const TUniqueId& pathControlId) = 0;
  virtual void Reset(CStateManager& mgr) = 0;
  virtual void Advance(CStateManager& mgr, float dt) = 0;
  virtual float CalculateDeltaPercentage(float dt) const = 0;
  virtual float GetCurrentLengthPercentage() const = 0;
  virtual NGameSpline::EDirection GetCurrentDirection() const = 0;
  virtual void SetCurrentDirection(NGameSpline::EDirection direction) = 0;
};
CHECK_SIZEOF(ISplineAdvancementControl, 0x18);
