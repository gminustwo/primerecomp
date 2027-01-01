// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAdoptSplineOrientationSplineControl.hpp"

SLdrAdoptSplineOrientationSplineControl::SLdrAdoptSplineOrientationSplineControl()
: x78_(CVector3f(0.0f, 1.0f, 0.0f))
, mUsePathTime(false)
, x85_(false)
, x86_(false) {}

SLdrAdoptSplineOrientationSplineControl::~SLdrAdoptSplineOrientationSplineControl() {}

ETypedefInterfaceType SLdrAdoptSplineOrientationSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xffc90130); }

void SLdrAdoptSplineOrientationSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAdoptSplineOrientationSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrAdoptSplineOrientationSplineControl > copy = rstl::make_ncrc_ptr< SLdrAdoptSplineOrientationSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAdoptSplineOrientationSplineControl::Load(SLdrAdoptSplineOrientationSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ff94e86:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xb7f6ce9c:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0x3adc9e04:
      to.x78_ = CVector3f(in);
      break;
    case 0x69476eec:
      to.mUsePathTime = in.ReadBool();
      break;
    case 0xcbb3fa18:
      to.x85_ = in.ReadBool();
      break;
    case 0x4391bcb2:
      to.x86_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAdoptSplineOrientationSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ff94e86:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xb7f6ce9c:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAdoptSplineOrientationSplineControl::DeepCopyTo(const SLdrAdoptSplineOrientationSplineControl& from, SLdrAdoptSplineOrientationSplineControl& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  to.mUsePathTime = from.mUsePathTime;
  to.x85_ = from.x85_;
  to.x86_ = from.x86_;
}

SLdrAdoptSplineOrientationSplineControl SLdrAdoptSplineOrientationSplineControl::MakeCopy(const SLdrAdoptSplineOrientationSplineControl& from) {
  SLdrAdoptSplineOrientationSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAdoptSplineOrientationSplineControl);
