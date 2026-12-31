#include "MetroidPrime/Typedefs/PhaseCombinatorOperation/CPhaseCombinatorOperationWeightedAverage.hpp"

#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinatorWeights.hpp"

typedef rstl::vector< CDataEnumValue, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > > TTagVector;

static bool HasAllTags(const TTagVector& tags, const TTagVector& wanted) {
  const CDataEnumValue* const end = tags.data() + tags.size();
  for (const CDataEnumValue& tag : wanted) {
    const CDataEnumValue* at = tags.data();
    while (at != end && !(*at == tag)) {
      ++at;
    }
    if (at == end) {
      return false;
    }
  }
  return true;
}

CPhaseCombinatorOperationWeightedAverage::CPhaseCombinatorOperationWeightedAverage(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPhaseCombinatorOperation(properties) {}

CPhaseCombinatorOperationWeightedAverage::~CPhaseCombinatorOperationWeightedAverage() {}

TYPEDEF_CLASS_SOURCE(PhaseCombinatorOperationWeightedAverage, 0x5befa257)
TYPEDEF_CLASS_BUILDS(PhaseCombinatorOperationWeightedAverage, PhaseCombinatorOperation)

float CPhaseCombinatorOperationWeightedAverage::CombinePhases(
    const rstl::vector< NPhaseCombinator::SPhaseData >& phases) const {
  float sum = 0.f;
  float weights = 0.f;
  for (const NPhaseCombinator::SPhaseData& phase : phases) {
    const float weight = GetWeightForTags(phase.mTags);
    sum += weight * phase.mPhase;
    weights += weight;
  }
  return weights > 0.f ? sum / weights : 0.f;
}

float CPhaseCombinatorOperationWeightedAverage::GetWeightForTags(
    const rstl::vector< CDataEnumValue, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >& tags) const {
  // The game looks in a copy, surely the one in a function object of rstl::find_if's.
  const rstl::vector< CDataEnumValue, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > > wanted = tags;
  for (const SLdrPhaseCombinatorWeights& weights : GetData().mWeights) {
    if (HasAllTags(wanted, weights.mTags)) {
      return weights.mWeight;
    }
  }
  return GetData().mDefaultWeight;
}
