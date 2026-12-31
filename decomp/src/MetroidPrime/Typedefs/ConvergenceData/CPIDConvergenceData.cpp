#include "MetroidPrime/Typedefs/ConvergenceData/CPIDConvergenceData.hpp"

#include "Kyoto/Math/CConvergence.hpp"

CPIDConvergenceData::CPIDConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IConvergenceData(properties) {}

CPIDConvergenceData::~CPIDConvergenceData() {}

TYPEDEF_CLASS_SOURCE(PIDConvergenceData, 0x435c7f1c)
TYPEDEF_CLASS_BUILDS(PIDConvergenceData, ConvergenceData)

CConvergence* CPIDConvergenceData::CreateConvergence() const {
  const SLdrPIDConvergenceData& data = GetData();
  return NEW CPIDConvergence(0.f, 0.f, data.mPIDType, data.mProportional, data.mIntegral, data.mDerivative,
                             data.mTolerance);
}
