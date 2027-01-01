// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelector_NOT.hpp"

SLdrTargetSelector_NOT::SLdrTargetSelector_NOT() {}

SLdrTargetSelector_NOT::~SLdrTargetSelector_NOT() {}

ETypedefInterfaceType SLdrTargetSelector_NOT::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x40392935); }

void SLdrTargetSelector_NOT::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelector_NOT::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelector_NOT > copy = rstl::make_ncrc_ptr< SLdrTargetSelector_NOT >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelector_NOT::Load(SLdrTargetSelector_NOT& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x93b1a5c6:
      to.mSelector = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelector_NOT::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x93b1a5c6:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetSelector_NOT::DeepCopyTo(const SLdrTargetSelector_NOT& from, SLdrTargetSelector_NOT& to) {
  NScriptLoader::DeepCopy(from.mSelector, to.mSelector);
}

SLdrTargetSelector_NOT SLdrTargetSelector_NOT::MakeCopy(const SLdrTargetSelector_NOT& from) {
  SLdrTargetSelector_NOT copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelector_NOT);
