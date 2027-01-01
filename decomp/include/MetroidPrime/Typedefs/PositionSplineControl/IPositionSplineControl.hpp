#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPositionSplineControl.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CGameSplineTimeData;
class CStateManager;
class CTransform4f;
class ISplineMotionContext;

// Where something that follows a spline motion is.
class IPositionSplineControl : public ITypedefInterface {
public:
  IPositionSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IPositionSplineControl() override;

  TYPEDEF_INTERFACE(PositionSplineControl);

  enum ERequestFinalPosition { kRFP_No, kRFP_Yes };

  virtual void AreaEntitiesLoaded(CStateManager& mgr, const ISplineMotionContext& context);
  virtual void Update(CStateManager& mgr, const ISplineMotionContext& context);
  // xf is where it is now. The final position is the one at the end of the motion.
  virtual CVector3f CalculatePosition(const CStateManager& mgr, const ISplineMotionContext& context,
                                      const CTransform4f& initialXf, const CTransform4f& xf,
                                      ERequestFinalPosition requestFinal) const = 0;
  virtual CVector3f CalculatePostRotationOffset(const CStateManager& mgr, const ISplineMotionContext& context,
                                                const CTransform4f& xf) const;
  virtual CGameSplineTimeData* GameSplineTimeData();
  virtual bool HasUserDefinedMaxTime() const = 0;
  virtual float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const = 0;
};
CHECK_SIZEOF(IPositionSplineControl, 0x18);
