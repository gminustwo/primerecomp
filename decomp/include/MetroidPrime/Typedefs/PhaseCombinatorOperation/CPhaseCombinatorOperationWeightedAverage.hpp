#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinatorOperationWeightedAverage.hpp"
#include "MetroidPrime/Typedefs/PhaseCombinatorOperation/IPhaseCombinatorOperation.hpp"

class CPhaseCombinatorOperationWeightedAverage : public IPhaseCombinatorOperation {
public:
  CPhaseCombinatorOperationWeightedAverage(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPhaseCombinatorOperationWeightedAverage() override;

  TYPEDEF_CLASS(PhaseCombinatorOperationWeightedAverage);

  float CombinePhases(const rstl::vector< NPhaseCombinator::SPhaseData >& phases) const override;

private:
  const SLdrPhaseCombinatorOperationWeightedAverage& GetData() const {
    return static_cast< const SLdrPhaseCombinatorOperationWeightedAverage& >(*mProperties);
  }

  float GetWeightForTags(
      const rstl::vector< CDataEnumValue, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >& tags) const;
};
CHECK_SIZEOF(CPhaseCombinatorOperationWeightedAverage, 0x18);
