// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCRC32ActionPayload.hpp"

SLdrCRC32ActionPayload::SLdrCRC32ActionPayload()
: x8_(CStringCRC32(0xffffffff, "")) {}

SLdrCRC32ActionPayload::~SLdrCRC32ActionPayload() {}

ETypedefInterfaceType SLdrCRC32ActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xce5607a2); }

void SLdrCRC32ActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCRC32ActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrCRC32ActionPayload > copy = rstl::make_ncrc_ptr< SLdrCRC32ActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCRC32ActionPayload::Load(SLdrCRC32ActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa9c3c376:
      to.x8_.FromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCRC32ActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCRC32ActionPayload::DeepCopyTo(const SLdrCRC32ActionPayload& from, SLdrCRC32ActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrCRC32ActionPayload SLdrCRC32ActionPayload::MakeCopy(const SLdrCRC32ActionPayload& from) {
  SLdrCRC32ActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCRC32ActionPayload);
