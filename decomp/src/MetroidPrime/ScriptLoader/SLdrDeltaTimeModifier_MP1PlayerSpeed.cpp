// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDeltaTimeModifier_MP1PlayerSpeed.hpp"

SLdrDeltaTimeModifier_MP1PlayerSpeed::SLdrDeltaTimeModifier_MP1PlayerSpeed() {}

SLdrDeltaTimeModifier_MP1PlayerSpeed::~SLdrDeltaTimeModifier_MP1PlayerSpeed() {}

ETypedefInterfaceType SLdrDeltaTimeModifier_MP1PlayerSpeed::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcf24ede1); }

void SLdrDeltaTimeModifier_MP1PlayerSpeed::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDeltaTimeModifier_MP1PlayerSpeed::Clone() const {
  rstl::ncrc_ptr< SLdrDeltaTimeModifier_MP1PlayerSpeed > copy = rstl::make_ncrc_ptr< SLdrDeltaTimeModifier_MP1PlayerSpeed >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDeltaTimeModifier_MP1PlayerSpeed::Load(SLdrDeltaTimeModifier_MP1PlayerSpeed& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x931f9bba:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDeltaTimeModifier_MP1PlayerSpeed::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x931f9bba:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDeltaTimeModifier_MP1PlayerSpeed::DeepCopyTo(const SLdrDeltaTimeModifier_MP1PlayerSpeed& from, SLdrDeltaTimeModifier_MP1PlayerSpeed& to) {
  to.mSpline = from.mSpline;
}

SLdrDeltaTimeModifier_MP1PlayerSpeed SLdrDeltaTimeModifier_MP1PlayerSpeed::MakeCopy(const SLdrDeltaTimeModifier_MP1PlayerSpeed& from) {
  SLdrDeltaTimeModifier_MP1PlayerSpeed copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDeltaTimeModifier_MP1PlayerSpeed);
