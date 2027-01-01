#include "MetroidPrime/Typedefs/ConvergenceData/CVelocityConvergenceData.hpp"

#include "Kyoto/Math/CConvergence.hpp"

CVelocityConvergenceData::CVelocityConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IConvergenceData(properties) {}

CVelocityConvergenceData::~CVelocityConvergenceData() {}

TYPEDEF_CLASS_SOURCE(VelocityConvergenceData, 0xc538d36f)
TYPEDEF_CLASS_BUILDS(VelocityConvergenceData, ConvergenceData)

CConvergence* CVelocityConvergenceData::CreateConvergence() const {
  const SLdrVelocityConvergenceData& data = GetData();
  return NEW CVelocityConvergence(0.f, 0.f, data.mAcceleration, data.mMaxVelocity, data.mMaxDistance);
}
