// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDeltaTimeModifier_PlayerSpeed.hpp"

SLdrDeltaTimeModifier_PlayerSpeed::SLdrDeltaTimeModifier_PlayerSpeed() {}

SLdrDeltaTimeModifier_PlayerSpeed::~SLdrDeltaTimeModifier_PlayerSpeed() {}

ETypedefInterfaceType SLdrDeltaTimeModifier_PlayerSpeed::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe2ac39e2); }

void SLdrDeltaTimeModifier_PlayerSpeed::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDeltaTimeModifier_PlayerSpeed::Clone() const {
  rstl::ncrc_ptr< SLdrDeltaTimeModifier_PlayerSpeed > copy = rstl::make_ncrc_ptr< SLdrDeltaTimeModifier_PlayerSpeed >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDeltaTimeModifier_PlayerSpeed::Load(SLdrDeltaTimeModifier_PlayerSpeed& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb1a95c3c:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDeltaTimeModifier_PlayerSpeed::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb1a95c3c:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDeltaTimeModifier_PlayerSpeed::DeepCopyTo(const SLdrDeltaTimeModifier_PlayerSpeed& from, SLdrDeltaTimeModifier_PlayerSpeed& to) {
  to.mSpline = from.mSpline;
}

SLdrDeltaTimeModifier_PlayerSpeed SLdrDeltaTimeModifier_PlayerSpeed::MakeCopy(const SLdrDeltaTimeModifier_PlayerSpeed& from) {
  SLdrDeltaTimeModifier_PlayerSpeed copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDeltaTimeModifier_PlayerSpeed);
