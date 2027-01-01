#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinatorOperationAverage.hpp"
#include "MetroidPrime/Typedefs/PhaseCombinatorOperation/IPhaseCombinatorOperation.hpp"

class CPhaseCombinatorOperationAverage : public IPhaseCombinatorOperation {
public:
  CPhaseCombinatorOperationAverage(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPhaseCombinatorOperationAverage() override;

  TYPEDEF_CLASS(PhaseCombinatorOperationAverage);

  float CombinePhases(const rstl::vector< NPhaseCombinator::SPhaseData >& phases) const override;
};
CHECK_SIZEOF(CPhaseCombinatorOperationAverage, 0x18);
