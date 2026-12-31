#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIScaleSplineControl.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CSplineMotionGOC;
class CStateManager;
class CVector3f;

// How big something that follows a spline motion is.
class IScaleSplineControl : public ITypedefInterface {
public:
  IScaleSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IScaleSplineControl() override;

  TYPEDEF_INTERFACE(ScaleSplineControl);

  // Changes the scale; false if it leaves it.
  virtual bool CalculateScale(const CStateManager& mgr, const CSplineMotionGOC& motion, CVector3f& scale) const = 0;
  virtual bool HasUserDefinedMaxTime() const = 0;
  virtual float CalculateMaxTime() const = 0;
};
CHECK_SIZEOF(IScaleSplineControl, 0x18);
