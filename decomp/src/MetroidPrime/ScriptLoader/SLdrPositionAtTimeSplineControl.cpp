// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPositionAtTimeSplineControl.hpp"

SLdrPositionAtTimeSplineControl::SLdrPositionAtTimeSplineControl()
: mDuration(5.0f)
, mInitialTime(0.0f)
, mSplineAdvancementDirection(ELdrSplineAdvancementDirection(1)) {}

SLdrPositionAtTimeSplineControl::~SLdrPositionAtTimeSplineControl() {}

ETypedefInterfaceType SLdrPositionAtTimeSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xba393d16); }

void SLdrPositionAtTimeSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPositionAtTimeSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrPositionAtTimeSplineControl > copy = rstl::make_ncrc_ptr< SLdrPositionAtTimeSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPositionAtTimeSplineControl::Load(SLdrPositionAtTimeSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9961f548:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xe32f0536:
      to.mDuration = in.ReadReal32();
      break;
    case 0x3dbd4be8:
      to.mInitialTime = in.ReadReal32();
      break;
    case 0xed969f0f:
      to.mSplineAdvancementDirection = LdrToEnum_SplineAdvancementDirection(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPositionAtTimeSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9961f548:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPositionAtTimeSplineControl::DeepCopyTo(const SLdrPositionAtTimeSplineControl& from, SLdrPositionAtTimeSplineControl& to) {
  to.mSpline = from.mSpline;
  to.mDuration = from.mDuration;
  to.mInitialTime = from.mInitialTime;
  to.mSplineAdvancementDirection = from.mSplineAdvancementDirection;
}

SLdrPositionAtTimeSplineControl SLdrPositionAtTimeSplineControl::MakeCopy(const SLdrPositionAtTimeSplineControl& from) {
  SLdrPositionAtTimeSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPositionAtTimeSplineControl);
