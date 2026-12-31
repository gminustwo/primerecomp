// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_Absolute.hpp"

SLdrScriptedMotionTimestamp_Absolute::SLdrScriptedMotionTimestamp_Absolute()
: mTime(0.0f) {}

SLdrScriptedMotionTimestamp_Absolute::~SLdrScriptedMotionTimestamp_Absolute() {}

ETypedefInterfaceType SLdrScriptedMotionTimestamp_Absolute::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x53ca6e7d); }

void SLdrScriptedMotionTimestamp_Absolute::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionTimestamp_Absolute::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionTimestamp_Absolute > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionTimestamp_Absolute >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionTimestamp_Absolute::Load(SLdrScriptedMotionTimestamp_Absolute& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x504ecfee:
      to.mTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionTimestamp_Absolute::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedMotionTimestamp_Absolute::DeepCopyTo(const SLdrScriptedMotionTimestamp_Absolute& from, SLdrScriptedMotionTimestamp_Absolute& to) {
  to.mTime = from.mTime;
}

SLdrScriptedMotionTimestamp_Absolute SLdrScriptedMotionTimestamp_Absolute::MakeCopy(const SLdrScriptedMotionTimestamp_Absolute& from) {
  SLdrScriptedMotionTimestamp_Absolute copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionTimestamp_Absolute);
