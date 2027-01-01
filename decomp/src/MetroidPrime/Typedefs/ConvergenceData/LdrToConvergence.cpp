#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/IConvergenceData.hpp"

CConvergence* LdrToConvergence(const SLdrConvergence& data) {
  if (data.mData.get() != nullptr) {
    return IConvergenceData::BuildFromScriptData(
               reinterpret_cast< const rstl::rc_ptr< SLdrIConvergenceData >& >(data.mData))
        ->CreateConvergence();
  }
  return NEW CInstantConvergence(0.f);
}
