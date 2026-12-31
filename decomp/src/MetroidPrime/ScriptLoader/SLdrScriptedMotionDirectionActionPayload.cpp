// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionActionPayload.hpp"

SLdrScriptedMotionDirectionActionPayload::SLdrScriptedMotionDirectionActionPayload()
: mScriptedMotionDirection(ELdrScriptedMotionDirection(0)) {}

SLdrScriptedMotionDirectionActionPayload::~SLdrScriptedMotionDirectionActionPayload() {}

ETypedefInterfaceType SLdrScriptedMotionDirectionActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2342d564); }

void SLdrScriptedMotionDirectionActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionDirectionActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionDirectionActionPayload > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionDirectionActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionDirectionActionPayload::Load(SLdrScriptedMotionDirectionActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4d0cb5d9:
      to.mScriptedMotionDirection = LdrToEnum_ScriptedMotionDirection(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionDirectionActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedMotionDirectionActionPayload::DeepCopyTo(const SLdrScriptedMotionDirectionActionPayload& from, SLdrScriptedMotionDirectionActionPayload& to) {
  to.mScriptedMotionDirection = from.mScriptedMotionDirection;
}

SLdrScriptedMotionDirectionActionPayload SLdrScriptedMotionDirectionActionPayload::MakeCopy(const SLdrScriptedMotionDirectionActionPayload& from) {
  SLdrScriptedMotionDirectionActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionDirectionActionPayload);
