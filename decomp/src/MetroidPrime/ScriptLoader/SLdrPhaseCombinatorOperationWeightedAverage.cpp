// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinatorOperationWeightedAverage.hpp"

SLdrPhaseCombinatorOperationWeightedAverage::SLdrPhaseCombinatorOperationWeightedAverage()
: mDefaultWeight(1.0f) {}

SLdrPhaseCombinatorOperationWeightedAverage::~SLdrPhaseCombinatorOperationWeightedAverage() {}

ETypedefInterfaceType SLdrPhaseCombinatorOperationWeightedAverage::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5befa257); }

void SLdrPhaseCombinatorOperationWeightedAverage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPhaseCombinatorOperationWeightedAverage::Clone() const {
  rstl::ncrc_ptr< SLdrPhaseCombinatorOperationWeightedAverage > copy = rstl::make_ncrc_ptr< SLdrPhaseCombinatorOperationWeightedAverage >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPhaseCombinatorOperationWeightedAverage::Load(SLdrPhaseCombinatorOperationWeightedAverage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8c9315c0:
      NScriptLoader::LoadStructures(to.mWeights, in, context);
      break;
    case 0x5e43453a:
      to.mDefaultWeight = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseCombinatorOperationWeightedAverage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8c9315c0:
      NScriptLoader::AddListSize< SLdrPhaseCombinatorWeights >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhaseCombinatorOperationWeightedAverage::DeepCopyTo(const SLdrPhaseCombinatorOperationWeightedAverage& from, SLdrPhaseCombinatorOperationWeightedAverage& to) {
  NScriptLoader::DeepCopy(from.mWeights, to.mWeights);
  to.mDefaultWeight = from.mDefaultWeight;
}

SLdrPhaseCombinatorOperationWeightedAverage SLdrPhaseCombinatorOperationWeightedAverage::MakeCopy(const SLdrPhaseCombinatorOperationWeightedAverage& from) {
  SLdrPhaseCombinatorOperationWeightedAverage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPhaseCombinatorOperationWeightedAverage);
