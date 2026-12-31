// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionActionPayloadWithTag.hpp"

SLdrScriptedMotionDirectionActionPayloadWithTag::SLdrScriptedMotionDirectionActionPayloadWithTag()
: x8_(CDataEnumValue::Invalid()) {}

SLdrScriptedMotionDirectionActionPayloadWithTag::~SLdrScriptedMotionDirectionActionPayloadWithTag() {}

ETypedefInterfaceType SLdrScriptedMotionDirectionActionPayloadWithTag::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xce897384); }

void SLdrScriptedMotionDirectionActionPayloadWithTag::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionDirectionActionPayloadWithTag::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionDirectionActionPayloadWithTag > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionDirectionActionPayloadWithTag >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionDirectionActionPayloadWithTag::Load(SLdrScriptedMotionDirectionActionPayloadWithTag& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeb78866c:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x985688c9:
      to.x10_ = NScriptLoader::LoadTypedef< SLdrScriptedMotionDirectionActionPayload >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionDirectionActionPayloadWithTag::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x985688c9:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionDirectionActionPayloadWithTag::DeepCopyTo(const SLdrScriptedMotionDirectionActionPayloadWithTag& from, SLdrScriptedMotionDirectionActionPayloadWithTag& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
}

SLdrScriptedMotionDirectionActionPayloadWithTag SLdrScriptedMotionDirectionActionPayloadWithTag::MakeCopy(const SLdrScriptedMotionDirectionActionPayloadWithTag& from) {
  SLdrScriptedMotionDirectionActionPayloadWithTag copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionDirectionActionPayloadWithTag);
