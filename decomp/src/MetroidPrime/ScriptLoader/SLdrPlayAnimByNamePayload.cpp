// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayAnimByNamePayload.hpp"

SLdrPlayAnimByNamePayload::SLdrPlayAnimByNamePayload()
: x8_(rstl::string_l(""))
, x20_(false) {}

SLdrPlayAnimByNamePayload::~SLdrPlayAnimByNamePayload() {}

ETypedefInterfaceType SLdrPlayAnimByNamePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x508cb36b); }

void SLdrPlayAnimByNamePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPlayAnimByNamePayload::Clone() const {
  rstl::ncrc_ptr< SLdrPlayAnimByNamePayload > copy = rstl::make_ncrc_ptr< SLdrPlayAnimByNamePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPlayAnimByNamePayload::Load(SLdrPlayAnimByNamePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb9c60c42:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb60ffaae:
      to.x20_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayAnimByNamePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayAnimByNamePayload::DeepCopyTo(const SLdrPlayAnimByNamePayload& from, SLdrPlayAnimByNamePayload& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
}

SLdrPlayAnimByNamePayload SLdrPlayAnimByNamePayload::MakeCopy(const SLdrPlayAnimByNamePayload& from) {
  SLdrPlayAnimByNamePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPlayAnimByNamePayload);
