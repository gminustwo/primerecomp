#include "MetroidPrime/Typedefs/ConvergenceData/CGaussianConvergenceData.hpp"

#include "Kyoto/Math/CConvergence.hpp"

CGaussianConvergenceData::CGaussianConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IConvergenceData(properties) {}

CGaussianConvergenceData::~CGaussianConvergenceData() {}

TYPEDEF_CLASS_SOURCE(GaussianConvergenceData, 0xfc929767)
TYPEDEF_CLASS_BUILDS(GaussianConvergenceData, ConvergenceData)

CConvergence* CGaussianConvergenceData::CreateConvergence() const {
  return NEW CGaussianConvergenceReal32(GetData().mSigma, 0.f, 0.f);
}
