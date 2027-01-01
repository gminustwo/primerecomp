#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPhaseCombinatorOperation.hpp"

class CPhaseCombinatorOperationAverage;

struct SLdrPhaseCombinatorOperationAverage final : SLdrIPhaseCombinatorOperation {
  SLdrPhaseCombinatorOperationAverage();
  SLdrPhaseCombinatorOperationAverage(SLdrPhaseCombinatorOperationAverage&& other) = default;
  ~SLdrPhaseCombinatorOperationAverage() override;
  SLdrPhaseCombinatorOperationAverage& operator=(SLdrPhaseCombinatorOperationAverage&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhaseCombinatorOperation > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhaseCombinatorOperation >& self) const override;
  rstl::auto_ptr< CPhaseCombinatorOperationAverage > BuildTypedef(const rstl::rc_ptr< SLdrPhaseCombinatorOperationAverage >& self) const;

  static void Load(SLdrPhaseCombinatorOperationAverage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseCombinatorOperationAverage& from, SLdrPhaseCombinatorOperationAverage& to);
  static SLdrPhaseCombinatorOperationAverage MakeCopy(const SLdrPhaseCombinatorOperationAverage& from);
};
CHECK_SIZEOF(SLdrPhaseCombinatorOperationAverage, 0x8);
