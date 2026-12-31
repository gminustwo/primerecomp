// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMotionSplineControl.hpp"

SLdrMotionSplineControl::SLdrMotionSplineControl()
: mPostRotationOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mLocalOffset(true)
, mRelativeToStart(false) {}

SLdrMotionSplineControl::~SLdrMotionSplineControl() {}

ETypedefInterfaceType SLdrMotionSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x64e405e8); }

void SLdrMotionSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMotionSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrMotionSplineControl > copy = rstl::make_ncrc_ptr< SLdrMotionSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMotionSplineControl::Load(SLdrMotionSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01530049:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xdce1cfdf:
      to.mPostRotationOffset = CVector3f(in);
      break;
    case 0x8350f3a1:
      to.mLocalOffset = in.ReadBool();
      break;
    case 0x9690a08f:
      to.mRelativeToStart = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMotionSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01530049:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMotionSplineControl::DeepCopyTo(const SLdrMotionSplineControl& from, SLdrMotionSplineControl& to) {
  to.mSpline = from.mSpline;
  to.mPostRotationOffset = from.mPostRotationOffset;
  to.mLocalOffset = from.mLocalOffset;
  to.mRelativeToStart = from.mRelativeToStart;
}

SLdrMotionSplineControl SLdrMotionSplineControl::MakeCopy(const SLdrMotionSplineControl& from) {
  SLdrMotionSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMotionSplineControl);
