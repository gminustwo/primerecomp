#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPositionSplineControl.hpp"
#include "MetroidPrime/Typedefs/PositionSplineControl/IPositionSplineControl.hpp"
#include "rstl/single_ptr.hpp"

// After a target.
class CTargetPositionSplineControl : public IPositionSplineControl {
public:
  CTargetPositionSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPositionSplineControl() override;

  TYPEDEF_CLASS(TargetPositionSplineControl);

  void Update(CStateManager& mgr, const ISplineMotionContext& context) override;
  CVector3f CalculatePosition(const CStateManager& mgr, const ISplineMotionContext& context,
                              const CTransform4f& initialXf, const CTransform4f& xf,
                              ERequestFinalPosition requestFinal) const override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const override;

private:
  const SLdrTargetPositionSplineControl& GetData() const {
    return static_cast< const SLdrTargetPositionSplineControl& >(*mProperties);
  }

  TUniqueId mTargetId;
  CVector3f mTargetPosition;
  rstl::single_ptr< CConvergence > mConvergence;
};
CHECK_SIZEOF(CTargetPositionSplineControl, 0x30);
