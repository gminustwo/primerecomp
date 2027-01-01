// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaypointOrientationSplineControl.hpp"

SLdrWaypointOrientationSplineControl::SLdrWaypointOrientationSplineControl() {}

SLdrWaypointOrientationSplineControl::~SLdrWaypointOrientationSplineControl() {}

ETypedefInterfaceType SLdrWaypointOrientationSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5402f59b); }

void SLdrWaypointOrientationSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrWaypointOrientationSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrWaypointOrientationSplineControl > copy = rstl::make_ncrc_ptr< SLdrWaypointOrientationSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrWaypointOrientationSplineControl::Load(SLdrWaypointOrientationSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrWaypointOrientationSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaypointOrientationSplineControl::DeepCopyTo(const SLdrWaypointOrientationSplineControl& from, SLdrWaypointOrientationSplineControl& to) {
}

SLdrWaypointOrientationSplineControl SLdrWaypointOrientationSplineControl::MakeCopy(const SLdrWaypointOrientationSplineControl& from) {
  SLdrWaypointOrientationSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrWaypointOrientationSplineControl);
