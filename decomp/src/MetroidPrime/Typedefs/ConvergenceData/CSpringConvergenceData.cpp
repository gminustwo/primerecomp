#include "MetroidPrime/Typedefs/ConvergenceData/CSpringConvergenceData.hpp"

#include "Kyoto/Math/CConvergence.hpp"

CSpringConvergenceData::CSpringConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IConvergenceData(properties) {}

CSpringConvergenceData::~CSpringConvergenceData() {}

TYPEDEF_CLASS_SOURCE(SpringConvergenceData, 0x66596967)
TYPEDEF_CLASS_BUILDS(SpringConvergenceData, ConvergenceData)

CConvergence* CSpringConvergenceData::CreateConvergence() const {
  const float damping = GetData().mCriticalDamping
                            ? CSpringConvergence::CalculateCriticalDampingConstant(GetData().mSpringConstant)
                            : GetData().mDampingConstant;
  return NEW CSpringConvergence(0.f, 0.f, GetData().mSpringConstant, damping, GetData().mTimeScale,
                                GetData().mMaxDistance, CSpringConvergence::kWP_Yes);
}
