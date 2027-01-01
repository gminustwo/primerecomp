// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestampActionPayload.hpp"

SLdrScriptedMotionTimestampActionPayload::SLdrScriptedMotionTimestampActionPayload() {}

SLdrScriptedMotionTimestampActionPayload::~SLdrScriptedMotionTimestampActionPayload() {}

ETypedefInterfaceType SLdrScriptedMotionTimestampActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf6c87229); }

void SLdrScriptedMotionTimestampActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionTimestampActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionTimestampActionPayload > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionTimestampActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionTimestampActionPayload::Load(SLdrScriptedMotionTimestampActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6d949298:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionTimestampActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6d949298:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionTimestampActionPayload::DeepCopyTo(const SLdrScriptedMotionTimestampActionPayload& from, SLdrScriptedMotionTimestampActionPayload& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrScriptedMotionTimestampActionPayload SLdrScriptedMotionTimestampActionPayload::MakeCopy(const SLdrScriptedMotionTimestampActionPayload& from) {
  SLdrScriptedMotionTimestampActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionTimestampActionPayload);
