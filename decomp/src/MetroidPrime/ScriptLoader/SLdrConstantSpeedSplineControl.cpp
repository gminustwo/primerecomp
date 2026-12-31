// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrConstantSpeedSplineControl.hpp"

SLdrConstantSpeedSplineControl::SLdrConstantSpeedSplineControl()
: mSpeed(0.0f) {}

SLdrConstantSpeedSplineControl::~SLdrConstantSpeedSplineControl() {}

ETypedefInterfaceType SLdrConstantSpeedSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1c8a8b6c); }

void SLdrConstantSpeedSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrConstantSpeedSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrConstantSpeedSplineControl > copy = rstl::make_ncrc_ptr< SLdrConstantSpeedSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrConstantSpeedSplineControl::Load(SLdrConstantSpeedSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeadcfe44:
      to.mSpeed = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrConstantSpeedSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrConstantSpeedSplineControl::DeepCopyTo(const SLdrConstantSpeedSplineControl& from, SLdrConstantSpeedSplineControl& to) {
  to.mSpeed = from.mSpeed;
}

SLdrConstantSpeedSplineControl SLdrConstantSpeedSplineControl::MakeCopy(const SLdrConstantSpeedSplineControl& from) {
  SLdrConstantSpeedSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrConstantSpeedSplineControl);
