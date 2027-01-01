// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinatorOperationAverage.hpp"

SLdrPhaseCombinatorOperationAverage::SLdrPhaseCombinatorOperationAverage() {}

SLdrPhaseCombinatorOperationAverage::~SLdrPhaseCombinatorOperationAverage() {}

ETypedefInterfaceType SLdrPhaseCombinatorOperationAverage::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6a93535d); }

void SLdrPhaseCombinatorOperationAverage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPhaseCombinatorOperationAverage::Clone() const {
  rstl::ncrc_ptr< SLdrPhaseCombinatorOperationAverage > copy = rstl::make_ncrc_ptr< SLdrPhaseCombinatorOperationAverage >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPhaseCombinatorOperationAverage::Load(SLdrPhaseCombinatorOperationAverage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPhaseCombinatorOperationAverage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPhaseCombinatorOperationAverage::DeepCopyTo(const SLdrPhaseCombinatorOperationAverage& from, SLdrPhaseCombinatorOperationAverage& to) {
}

SLdrPhaseCombinatorOperationAverage SLdrPhaseCombinatorOperationAverage::MakeCopy(const SLdrPhaseCombinatorOperationAverage& from) {
  SLdrPhaseCombinatorOperationAverage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPhaseCombinatorOperationAverage);
