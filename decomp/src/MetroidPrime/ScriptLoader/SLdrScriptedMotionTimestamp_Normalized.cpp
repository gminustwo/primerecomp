// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_Normalized.hpp"

SLdrScriptedMotionTimestamp_Normalized::SLdrScriptedMotionTimestamp_Normalized()
: mFraction(0.0f) {}

SLdrScriptedMotionTimestamp_Normalized::~SLdrScriptedMotionTimestamp_Normalized() {}

ETypedefInterfaceType SLdrScriptedMotionTimestamp_Normalized::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x3cca7bb9); }

void SLdrScriptedMotionTimestamp_Normalized::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionTimestamp_Normalized::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionTimestamp_Normalized > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionTimestamp_Normalized >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionTimestamp_Normalized::Load(SLdrScriptedMotionTimestamp_Normalized& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9d2b8f60:
      to.mFraction = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionTimestamp_Normalized::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedMotionTimestamp_Normalized::DeepCopyTo(const SLdrScriptedMotionTimestamp_Normalized& from, SLdrScriptedMotionTimestamp_Normalized& to) {
  to.mFraction = from.mFraction;
}

SLdrScriptedMotionTimestamp_Normalized SLdrScriptedMotionTimestamp_Normalized::MakeCopy(const SLdrScriptedMotionTimestamp_Normalized& from) {
  SLdrScriptedMotionTimestamp_Normalized copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionTimestamp_Normalized);
