// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrStringActionPayload.hpp"

SLdrStringActionPayload::SLdrStringActionPayload()
: x8_(rstl::string_l("")) {}

SLdrStringActionPayload::~SLdrStringActionPayload() {}

ETypedefInterfaceType SLdrStringActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x4f0cd05e); }

void SLdrStringActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrStringActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrStringActionPayload > copy = rstl::make_ncrc_ptr< SLdrStringActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrStringActionPayload::Load(SLdrStringActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa50f25c3:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrStringActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrStringActionPayload::DeepCopyTo(const SLdrStringActionPayload& from, SLdrStringActionPayload& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrStringActionPayload SLdrStringActionPayload::MakeCopy(const SLdrStringActionPayload& from) {
  SLdrStringActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrStringActionPayload);
