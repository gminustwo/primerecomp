#pragma once

#include "MetroidPrime/CGameSplineTimeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionSplineControl.hpp"
#include "MetroidPrime/Typedefs/PositionSplineControl/IPositionSplineControl.hpp"

// Along the path of the motion as a spline says.
class CMotionSplineControl : public IPositionSplineControl {
public:
  CMotionSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMotionSplineControl() override;

  TYPEDEF_CLASS(MotionSplineControl);

  void AreaEntitiesLoaded(CStateManager& mgr, const ISplineMotionContext& context) override;
  void Update(CStateManager& mgr, const ISplineMotionContext& context) override;
  CVector3f CalculatePosition(const CStateManager& mgr, const ISplineMotionContext& context,
                              const CTransform4f& initialXf, const CTransform4f& xf,
                              ERequestFinalPosition requestFinal) const override;
  CVector3f CalculatePostRotationOffset(const CStateManager& mgr, const ISplineMotionContext& context,
                                        const CTransform4f& xf) const override;
  CGameSplineTimeData* GameSplineTimeData() override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const override;

private:
  const SLdrMotionSplineControl& GetData() const { return static_cast< const SLdrMotionSplineControl& >(*mProperties); }

  CGameSplineTimeDataManager mTimeData;
};
CHECK_SIZEOF(CMotionSplineControl, 0x20);
