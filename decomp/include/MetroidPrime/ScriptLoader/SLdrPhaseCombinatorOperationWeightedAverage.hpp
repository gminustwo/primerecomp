#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPhaseCombinatorOperation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinatorWeights.hpp"

class CPhaseCombinatorOperationWeightedAverage;

struct SLdrPhaseCombinatorOperationWeightedAverage final : SLdrIPhaseCombinatorOperation {
  TSLdrVector< SLdrPhaseCombinatorWeights > mWeights;
  float mDefaultWeight;

  SLdrPhaseCombinatorOperationWeightedAverage();
  SLdrPhaseCombinatorOperationWeightedAverage(SLdrPhaseCombinatorOperationWeightedAverage&& other) = default;
  ~SLdrPhaseCombinatorOperationWeightedAverage() override;
  SLdrPhaseCombinatorOperationWeightedAverage& operator=(SLdrPhaseCombinatorOperationWeightedAverage&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhaseCombinatorOperation > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhaseCombinatorOperation >& self) const override;
  rstl::auto_ptr< CPhaseCombinatorOperationWeightedAverage > BuildTypedef(const rstl::rc_ptr< SLdrPhaseCombinatorOperationWeightedAverage >& self) const;

  static void Load(SLdrPhaseCombinatorOperationWeightedAverage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseCombinatorOperationWeightedAverage& from, SLdrPhaseCombinatorOperationWeightedAverage& to);
  static SLdrPhaseCombinatorOperationWeightedAverage MakeCopy(const SLdrPhaseCombinatorOperationWeightedAverage& from);
};
CHECK_SIZEOF(SLdrPhaseCombinatorOperationWeightedAverage, 0x38);
