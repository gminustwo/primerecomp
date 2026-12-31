// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScaleSplineControl.hpp"

SLdrScaleSplineControl::SLdrScaleSplineControl() {}

SLdrScaleSplineControl::~SLdrScaleSplineControl() {}

ETypedefInterfaceType SLdrScaleSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x198cb0a2); }

void SLdrScaleSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScaleSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrScaleSplineControl > copy = rstl::make_ncrc_ptr< SLdrScaleSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScaleSplineControl::Load(SLdrScaleSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6d527a9f:
      to.mX.AssignFromStream(in, context.GetArena());
      break;
    case 0xd7a45edb:
      to.mY.AssignFromStream(in, context.GetArena());
      break;
    case 0x5865942b:
      to.mZ.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScaleSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6d527a9f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xd7a45edb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x5865942b:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScaleSplineControl::DeepCopyTo(const SLdrScaleSplineControl& from, SLdrScaleSplineControl& to) {
  to.mX = from.mX;
  to.mY = from.mY;
  to.mZ = from.mZ;
}

SLdrScaleSplineControl SLdrScaleSplineControl::MakeCopy(const SLdrScaleSplineControl& from) {
  SLdrScaleSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScaleSplineControl);
