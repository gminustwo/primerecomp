#include "MetroidPrime/Typedefs/ConvergenceData/CProportionalConvergenceData.hpp"

#include "Kyoto/Math/CConvergence.hpp"

CProportionalConvergenceData::CProportionalConvergenceData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IConvergenceData(properties) {}

CProportionalConvergenceData::~CProportionalConvergenceData() {}

TYPEDEF_CLASS_SOURCE(ProportionalConvergenceData, 0xfce7c683)
TYPEDEF_CLASS_BUILDS(ProportionalConvergenceData, ConvergenceData)

CConvergence* CProportionalConvergenceData::CreateConvergence() const {
  return NEW CProportionalConvergence(0.f, 0.f, GetData().mSpeed, GetData().mSpline);
}
