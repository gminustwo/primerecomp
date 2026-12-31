#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/NActorUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetOrientationSplineControl.hpp"
#include "MetroidPrime/Typedefs/OrientationSplineControl/IOrientationSplineControl.hpp"
#include "rstl/single_ptr.hpp"

// Turned to a target.
class CTargetOrientationSplineControl : public IOrientationSplineControl {
public:
  CTargetOrientationSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetOrientationSplineControl() override;

  TYPEDEF_CLASS(TargetOrientationSplineControl);

  void Update(CStateManager& mgr, const ISplineMotionContext& context) override;
  void CalculateRotation(const CStateManager& mgr, const ISplineMotionContext& context, const CTransform4f& initialXf,
                         const CTransform4f& xf, ERequestFinalRotation requestFinal,
                         CAxisAngle& rotation) const override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const override;
  bool SupportsRotationAsAngularVelocity() const override;

private:
  const SLdrTargetOrientationSplineControl& GetData() const {
    return static_cast< const SLdrTargetOrientationSplineControl& >(*mProperties);
  }

  TUniqueId mTargetId;
  CVector3f mTargetPosition;
  rstl::single_ptr< CConvergence > mConvergence;
  NActorUtils::EOrientationAxisFlags mAxes; // it turns around
};
CHECK_SIZEOF(CTargetOrientationSplineControl, 0x38);
