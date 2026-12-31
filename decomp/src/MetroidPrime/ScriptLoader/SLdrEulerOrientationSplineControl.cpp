// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEulerOrientationSplineControl.hpp"

SLdrEulerOrientationSplineControl::SLdrEulerOrientationSplineControl()
: mRotationOrder(ELdrRotationOrder(0)) {}

SLdrEulerOrientationSplineControl::~SLdrEulerOrientationSplineControl() {}

ETypedefInterfaceType SLdrEulerOrientationSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2c408d6b); }

void SLdrEulerOrientationSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrEulerOrientationSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrEulerOrientationSplineControl > copy = rstl::make_ncrc_ptr< SLdrEulerOrientationSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrEulerOrientationSplineControl::Load(SLdrEulerOrientationSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xee769e36:
      to.mX.AssignFromStream(in, context.GetArena());
      break;
    case 0x04a40b73:
      to.mY.AssignFromStream(in, context.GetArena());
      break;
    case 0x038aeeff:
      to.mZ.AssignFromStream(in, context.GetArena());
      break;
    case 0xf795d588:
      to.mRotationOrder = LdrToEnum_RotationOrder(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEulerOrientationSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xee769e36:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x04a40b73:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x038aeeff:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEulerOrientationSplineControl::DeepCopyTo(const SLdrEulerOrientationSplineControl& from, SLdrEulerOrientationSplineControl& to) {
  to.mX = from.mX;
  to.mY = from.mY;
  to.mZ = from.mZ;
  to.mRotationOrder = from.mRotationOrder;
}

SLdrEulerOrientationSplineControl SLdrEulerOrientationSplineControl::MakeCopy(const SLdrEulerOrientationSplineControl& from) {
  SLdrEulerOrientationSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrEulerOrientationSplineControl);
