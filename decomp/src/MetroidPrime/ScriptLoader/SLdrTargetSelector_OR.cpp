// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelector_OR.hpp"

SLdrTargetSelector_OR::SLdrTargetSelector_OR() {}

SLdrTargetSelector_OR::~SLdrTargetSelector_OR() {}

ETypedefInterfaceType SLdrTargetSelector_OR::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcfdb713d); }

void SLdrTargetSelector_OR::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelector_OR::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelector_OR > copy = rstl::make_ncrc_ptr< SLdrTargetSelector_OR >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelector_OR::Load(SLdrTargetSelector_OR& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5d1bebaa:
      NScriptLoader::LoadTypedefs(to.mSelectors, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelector_OR::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5d1bebaa:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrITargetSelector > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetSelector_OR::DeepCopyTo(const SLdrTargetSelector_OR& from, SLdrTargetSelector_OR& to) {
  NScriptLoader::DeepCopy(from.mSelectors, to.mSelectors);
}

SLdrTargetSelector_OR SLdrTargetSelector_OR::MakeCopy(const SLdrTargetSelector_OR& from) {
  SLdrTargetSelector_OR copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelector_OR);
