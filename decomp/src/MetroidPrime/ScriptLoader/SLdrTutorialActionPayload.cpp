// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTutorialActionPayload.hpp"

SLdrTutorialActionPayload::SLdrTutorialActionPayload()
: mTutorialTypes(ELdrTutorialTypes(0)) {}

SLdrTutorialActionPayload::~SLdrTutorialActionPayload() {}

ETypedefInterfaceType SLdrTutorialActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0844456c); }

void SLdrTutorialActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTutorialActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrTutorialActionPayload > copy = rstl::make_ncrc_ptr< SLdrTutorialActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTutorialActionPayload::Load(SLdrTutorialActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x407b9161:
      to.mTutorialTypes = LdrToEnum_TutorialTypes(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTutorialActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTutorialActionPayload::DeepCopyTo(const SLdrTutorialActionPayload& from, SLdrTutorialActionPayload& to) {
  to.mTutorialTypes = from.mTutorialTypes;
}

SLdrTutorialActionPayload SLdrTutorialActionPayload::MakeCopy(const SLdrTutorialActionPayload& from) {
  SLdrTutorialActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTutorialActionPayload);
