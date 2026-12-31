// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSequenceObjectSelectionMethod.hpp"

SLdrSequenceObjectSelectionMethod::SLdrSequenceObjectSelectionMethod()
: mLoop(false) {}

SLdrSequenceObjectSelectionMethod::~SLdrSequenceObjectSelectionMethod() {}

ETypedefInterfaceType SLdrSequenceObjectSelectionMethod::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc912948c); }

void SLdrSequenceObjectSelectionMethod::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSequenceObjectSelectionMethod::Clone() const {
  rstl::ncrc_ptr< SLdrSequenceObjectSelectionMethod > copy = rstl::make_ncrc_ptr< SLdrSequenceObjectSelectionMethod >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSequenceObjectSelectionMethod::Load(SLdrSequenceObjectSelectionMethod& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbc60e8ba:
      to.mLoop = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSequenceObjectSelectionMethod::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSequenceObjectSelectionMethod::DeepCopyTo(const SLdrSequenceObjectSelectionMethod& from, SLdrSequenceObjectSelectionMethod& to) {
  to.mLoop = from.mLoop;
}

SLdrSequenceObjectSelectionMethod SLdrSequenceObjectSelectionMethod::MakeCopy(const SLdrSequenceObjectSelectionMethod& from) {
  SLdrSequenceObjectSelectionMethod copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSequenceObjectSelectionMethod);
