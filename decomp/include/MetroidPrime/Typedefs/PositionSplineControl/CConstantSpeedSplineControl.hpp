#pragma once

#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CGameSplineTimeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConstantSpeedSplineControl.hpp"
#include "MetroidPrime/Typedefs/PositionSplineControl/IPositionSplineControl.hpp"

// Along the path of the motion, always as fast.
class CConstantSpeedSplineControl : public IPositionSplineControl {
public:
  CConstantSpeedSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CConstantSpeedSplineControl() override;

  TYPEDEF_CLASS(ConstantSpeedSplineControl);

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
  const SLdrConstantSpeedSplineControl& GetData() const {
    return static_cast< const SLdrConstantSpeedSplineControl& >(*mProperties);
  }

  void Rebuild(CStateManager& mgr, const ISplineMotionContext& context);

  CMayaSpline mControl; // from the time to the part of the path
  CGameSplineTimeDataManager mTimeData;
  float mLength; // of the path that was built for
};
CHECK_SIZEOF(CConstantSpeedSplineControl, 0x60);
