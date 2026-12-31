// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrQueryPlayerStateActionPayload.hpp"

SLdrQueryPlayerStateActionPayload::SLdrQueryPlayerStateActionPayload() {}

SLdrQueryPlayerStateActionPayload::~SLdrQueryPlayerStateActionPayload() {}

ETypedefInterfaceType SLdrQueryPlayerStateActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x7ea320c4); }

void SLdrQueryPlayerStateActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrQueryPlayerStateActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrQueryPlayerStateActionPayload > copy = rstl::make_ncrc_ptr< SLdrQueryPlayerStateActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrQueryPlayerStateActionPayload::Load(SLdrQueryPlayerStateActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfc739be4:
      SLdrTriggerDetectionModifiers::Load(to.x8_, in, context);
      break;
    case 0xfdc016aa:
      SLdrTriggerDetectionModifiers::Load(to.xb_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrQueryPlayerStateActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfc739be4:
      size += SLdrTriggerDetectionModifiers::CalculateAllocatedMemorySize(in);
      break;
    case 0xfdc016aa:
      size += SLdrTriggerDetectionModifiers::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrQueryPlayerStateActionPayload::DeepCopyTo(const SLdrQueryPlayerStateActionPayload& from, SLdrQueryPlayerStateActionPayload& to) {
  SLdrTriggerDetectionModifiers::DeepCopyTo(from.x8_, to.x8_);
  SLdrTriggerDetectionModifiers::DeepCopyTo(from.xb_, to.xb_);
}

SLdrQueryPlayerStateActionPayload SLdrQueryPlayerStateActionPayload::MakeCopy(const SLdrQueryPlayerStateActionPayload& from) {
  SLdrQueryPlayerStateActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrQueryPlayerStateActionPayload);
