#include "MetroidPrime/Typedefs/PositionSplineControl/IPositionSplineControl.hpp"

IPositionSplineControl::IPositionSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IPositionSplineControl::~IPositionSplineControl() {}

TYPEDEF_INTERFACE_SOURCE(PositionSplineControl)

void IPositionSplineControl::AreaEntitiesLoaded(CStateManager& mgr, const ISplineMotionContext& context) {}

void IPositionSplineControl::Update(CStateManager& mgr, const ISplineMotionContext& context) {}

CVector3f IPositionSplineControl::CalculatePostRotationOffset(const CStateManager& mgr,
                                                              const ISplineMotionContext& context,
                                                              const CTransform4f& xf) const {
  return CVector3f::skZeroVector;
}

CGameSplineTimeData* IPositionSplineControl::GameSplineTimeData() { return nullptr; }
