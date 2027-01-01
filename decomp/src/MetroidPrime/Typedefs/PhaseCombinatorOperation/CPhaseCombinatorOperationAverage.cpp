#include "MetroidPrime/Typedefs/PhaseCombinatorOperation/CPhaseCombinatorOperationAverage.hpp"

CPhaseCombinatorOperationAverage::CPhaseCombinatorOperationAverage(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPhaseCombinatorOperation(properties) {}

CPhaseCombinatorOperationAverage::~CPhaseCombinatorOperationAverage() {}

TYPEDEF_CLASS_SOURCE(PhaseCombinatorOperationAverage, 0x6a93535d)
TYPEDEF_CLASS_BUILDS(PhaseCombinatorOperationAverage, PhaseCombinatorOperation)

float CPhaseCombinatorOperationAverage::CombinePhases(
    const rstl::vector< NPhaseCombinator::SPhaseData >& phases) const {
  if (phases.empty()) {
    return 0.f;
  }
  float sum = 0.f;
  for (const NPhaseCombinator::SPhaseData& phase : phases) {
    sum += phase.mPhase;
  }
  return sum / float(phases.size());
}
