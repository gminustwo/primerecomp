// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteria.hpp"

SLdrMIDINoteEventCriteria::SLdrMIDINoteEventCriteria()
: x30_(0) {}

SLdrMIDINoteEventCriteria::~SLdrMIDINoteEventCriteria() {}

ETypedefInterfaceType SLdrMIDINoteEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xab15c81a); }

void SLdrMIDINoteEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMIDINoteEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrMIDINoteEventCriteria > copy = rstl::make_ncrc_ptr< SLdrMIDINoteEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMIDINoteEventCriteria::Load(SLdrMIDINoteEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4e14356d:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x3278474a:
      to.x30_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDINoteEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4e14356d:
      NScriptLoader::AddListSize< SLdrMIDINoteEventCriteriaElement >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMIDINoteEventCriteria::DeepCopyTo(const SLdrMIDINoteEventCriteria& from, SLdrMIDINoteEventCriteria& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
}

SLdrMIDINoteEventCriteria SLdrMIDINoteEventCriteria::MakeCopy(const SLdrMIDINoteEventCriteria& from) {
  SLdrMIDINoteEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMIDINoteEventCriteria);
