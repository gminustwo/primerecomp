// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCRC32EventCriteria.hpp"

SLdrCRC32EventCriteria::SLdrCRC32EventCriteria()
: x8_(CStringCRC32(0xffffffff, "")) {}

SLdrCRC32EventCriteria::~SLdrCRC32EventCriteria() {}

ETypedefInterfaceType SLdrCRC32EventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf4a7d0d6); }

void SLdrCRC32EventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCRC32EventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrCRC32EventCriteria > copy = rstl::make_ncrc_ptr< SLdrCRC32EventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCRC32EventCriteria::Load(SLdrCRC32EventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x508fc104:
      to.x8_.FromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCRC32EventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCRC32EventCriteria::DeepCopyTo(const SLdrCRC32EventCriteria& from, SLdrCRC32EventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrCRC32EventCriteria SLdrCRC32EventCriteria::MakeCopy(const SLdrCRC32EventCriteria& from) {
  SLdrCRC32EventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCRC32EventCriteria);
