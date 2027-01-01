// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTransitionActionPayload.hpp"

SLdrTransitionActionPayload::SLdrTransitionActionPayload()
: x8_(CDataEnumValue::Invalid()) {}

SLdrTransitionActionPayload::~SLdrTransitionActionPayload() {}

ETypedefInterfaceType SLdrTransitionActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb3070511); }

void SLdrTransitionActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTransitionActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrTransitionActionPayload > copy = rstl::make_ncrc_ptr< SLdrTransitionActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTransitionActionPayload::Load(SLdrTransitionActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x192d438e:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTransitionActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTransitionActionPayload::DeepCopyTo(const SLdrTransitionActionPayload& from, SLdrTransitionActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrTransitionActionPayload SLdrTransitionActionPayload::MakeCopy(const SLdrTransitionActionPayload& from) {
  SLdrTransitionActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTransitionActionPayload);
