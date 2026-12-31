// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionControl_RotateViaSpline.hpp"

SLdrScriptedMotionControl_RotateViaSpline::SLdrScriptedMotionControl_RotateViaSpline()
: mScriptedMotionRelativeAxis(ELdrScriptedMotionRelativeAxis(0)) {}

SLdrScriptedMotionControl_RotateViaSpline::~SLdrScriptedMotionControl_RotateViaSpline() {}

ETypedefInterfaceType SLdrScriptedMotionControl_RotateViaSpline::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x91adf011); }

void SLdrScriptedMotionControl_RotateViaSpline::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionControl_RotateViaSpline::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionControl_RotateViaSpline > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionControl_RotateViaSpline >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionControl_RotateViaSpline::Load(SLdrScriptedMotionControl_RotateViaSpline& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf9a44f06:
      SLdrScriptedMotionCommonDefiniteData::Load(to.mScriptedMotionCommonDefiniteData, in, context);
      break;
    case 0x8727d084:
      SLdrScriptedMotionCoordinateSpaceBundle::Load(to.mScriptedMotionCoordinateSpaceBundle, in, context);
      break;
    case 0x043d013d:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x6b7065de:
      to.mScriptedMotionRelativeAxis = LdrToEnum_ScriptedMotionRelativeAxis(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionControl_RotateViaSpline::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf9a44f06:
      size += SLdrScriptedMotionCommonDefiniteData::CalculateAllocatedMemorySize(in);
      break;
    case 0x8727d084:
      size += SLdrScriptedMotionCoordinateSpaceBundle::CalculateAllocatedMemorySize(in);
      break;
    case 0x043d013d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptedMotionControl_RotateViaSpline::DeepCopyTo(const SLdrScriptedMotionControl_RotateViaSpline& from, SLdrScriptedMotionControl_RotateViaSpline& to) {
  SLdrScriptedMotionCommonDefiniteData::DeepCopyTo(from.mScriptedMotionCommonDefiniteData, to.mScriptedMotionCommonDefiniteData);
  SLdrScriptedMotionCoordinateSpaceBundle::DeepCopyTo(from.mScriptedMotionCoordinateSpaceBundle, to.mScriptedMotionCoordinateSpaceBundle);
  to.mSpline = from.mSpline;
  to.mScriptedMotionRelativeAxis = from.mScriptedMotionRelativeAxis;
}

SLdrScriptedMotionControl_RotateViaSpline SLdrScriptedMotionControl_RotateViaSpline::MakeCopy(const SLdrScriptedMotionControl_RotateViaSpline& from) {
  SLdrScriptedMotionControl_RotateViaSpline copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionControl_RotateViaSpline);
