// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBloomEffectInterpolation_Time.hpp"

SLdrBloomEffectInterpolation_Time::SLdrBloomEffectInterpolation_Time()
: x8_(1.0f) {}

SLdrBloomEffectInterpolation_Time::~SLdrBloomEffectInterpolation_Time() {}

ETypedefInterfaceType SLdrBloomEffectInterpolation_Time::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf1be1936); }

void SLdrBloomEffectInterpolation_Time::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrBloomEffectInterpolation_Time::Clone() const {
  rstl::ncrc_ptr< SLdrBloomEffectInterpolation_Time > copy = rstl::make_ncrc_ptr< SLdrBloomEffectInterpolation_Time >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrBloomEffectInterpolation_Time::Load(SLdrBloomEffectInterpolation_Time& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x69c12c18:
      to.x8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBloomEffectInterpolation_Time::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBloomEffectInterpolation_Time::DeepCopyTo(const SLdrBloomEffectInterpolation_Time& from, SLdrBloomEffectInterpolation_Time& to) {
  to.x8_ = from.x8_;
}

SLdrBloomEffectInterpolation_Time SLdrBloomEffectInterpolation_Time::MakeCopy(const SLdrBloomEffectInterpolation_Time& from) {
  SLdrBloomEffectInterpolation_Time copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrBloomEffectInterpolation_Time);
