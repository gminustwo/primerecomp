// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelector_AND.hpp"

SLdrTargetSelector_AND::SLdrTargetSelector_AND() {}

SLdrTargetSelector_AND::~SLdrTargetSelector_AND() {}

ETypedefInterfaceType SLdrTargetSelector_AND::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x44ab82ac); }

void SLdrTargetSelector_AND::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelector_AND::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelector_AND > copy = rstl::make_ncrc_ptr< SLdrTargetSelector_AND >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelector_AND::Load(SLdrTargetSelector_AND& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd4fb3e75:
      NScriptLoader::LoadTypedefs(to.mSelectors, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelector_AND::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd4fb3e75:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrITargetSelector > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetSelector_AND::DeepCopyTo(const SLdrTargetSelector_AND& from, SLdrTargetSelector_AND& to) {
  NScriptLoader::DeepCopy(from.mSelectors, to.mSelectors);
}

SLdrTargetSelector_AND SLdrTargetSelector_AND::MakeCopy(const SLdrTargetSelector_AND& from) {
  SLdrTargetSelector_AND copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelector_AND);
