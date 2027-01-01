#pragma once

#include "Kyoto/Math/CAxisAngle.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIOrientationSplineControl.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CStateManager;
class CTransform4f;
class ISplineMotionContext;

// How something that follows a spline motion is turned.
class IOrientationSplineControl : public ITypedefInterface {
public:
  IOrientationSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IOrientationSplineControl() override;

  TYPEDEF_INTERFACE(OrientationSplineControl);

  enum ERequestFinalRotation { kRFR_No, kRFR_Yes };

  virtual void Update(CStateManager& mgr, const ISplineMotionContext& context);
  // xf is how it is now. The final rotation is the one at the end of the motion. Keeps the rotation if there is none.
  virtual void CalculateRotation(const CStateManager& mgr, const ISplineMotionContext& context,
                                 const CTransform4f& initialXf, const CTransform4f& xf,
                                 ERequestFinalRotation requestFinal, CAxisAngle& rotation) const = 0;
  virtual bool HasUserDefinedMaxTime() const = 0;
  virtual float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const = 0;
  virtual bool SupportsRotationAsAngularVelocity() const = 0;

  // When the motion ends, or the spline if that is sooner.
  float CalculateActualTime(const CStateManager& mgr, const ISplineMotionContext& context) const;
};
CHECK_SIZEOF(IOrientationSplineControl, 0x18);
