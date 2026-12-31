// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMinMaxRealActionPayload.hpp"

SLdrMinMaxRealActionPayload::SLdrMinMaxRealActionPayload() {}

SLdrMinMaxRealActionPayload::~SLdrMinMaxRealActionPayload() {}

ETypedefInterfaceType SLdrMinMaxRealActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x35227470); }

void SLdrMinMaxRealActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMinMaxRealActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrMinMaxRealActionPayload > copy = rstl::make_ncrc_ptr< SLdrMinMaxRealActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMinMaxRealActionPayload::Load(SLdrMinMaxRealActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbc31444f:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMinMaxRealActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbc31444f:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMinMaxRealActionPayload::DeepCopyTo(const SLdrMinMaxRealActionPayload& from, SLdrMinMaxRealActionPayload& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
}

SLdrMinMaxRealActionPayload SLdrMinMaxRealActionPayload::MakeCopy(const SLdrMinMaxRealActionPayload& from) {
  SLdrMinMaxRealActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMinMaxRealActionPayload);
