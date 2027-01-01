// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestampActionPayloadWithTag.hpp"

SLdrScriptedMotionTimestampActionPayloadWithTag::SLdrScriptedMotionTimestampActionPayloadWithTag()
: x8_(CDataEnumValue::Invalid()) {}

SLdrScriptedMotionTimestampActionPayloadWithTag::~SLdrScriptedMotionTimestampActionPayloadWithTag() {}

ETypedefInterfaceType SLdrScriptedMotionTimestampActionPayloadWithTag::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6ff9a00f); }

void SLdrScriptedMotionTimestampActionPayloadWithTag::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionTimestampActionPayloadWithTag::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionTimestampActionPayloadWithTag > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionTimestampActionPayloadWithTag >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionTimestampActionPayloadWithTag::Load(SLdrScriptedMotionTimestampActionPayloadWithTag& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc20428b6:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x8b6d1221:
      to.x10_ = NScriptLoader::LoadTypedef< SLdrScriptedMotionTimestampActionPayload >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionTimestampActionPayloadWithTag::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8b6d1221:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionTimestampActionPayloadWithTag::DeepCopyTo(const SLdrScriptedMotionTimestampActionPayloadWithTag& from, SLdrScriptedMotionTimestampActionPayloadWithTag& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
}

SLdrScriptedMotionTimestampActionPayloadWithTag SLdrScriptedMotionTimestampActionPayloadWithTag::MakeCopy(const SLdrScriptedMotionTimestampActionPayloadWithTag& from) {
  SLdrScriptedMotionTimestampActionPayloadWithTag copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionTimestampActionPayloadWithTag);
