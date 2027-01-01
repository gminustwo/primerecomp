// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaypointSpeedControl.hpp"

SLdrWaypointSpeedControl::SLdrWaypointSpeedControl()
: mInitialPercentage(0.0f)
, mWaypointSpeedInterpolationMode(ELdrWaypointSpeedInterpolationMode(0))
, mSplineAdvancementDirection(ELdrSplineAdvancementDirection(1)) {}

SLdrWaypointSpeedControl::~SLdrWaypointSpeedControl() {}

ETypedefInterfaceType SLdrWaypointSpeedControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd09b6eae); }

void SLdrWaypointSpeedControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrWaypointSpeedControl::Clone() const {
  rstl::ncrc_ptr< SLdrWaypointSpeedControl > copy = rstl::make_ncrc_ptr< SLdrWaypointSpeedControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrWaypointSpeedControl::Load(SLdrWaypointSpeedControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb6cd1e94:
      to.mInitialPercentage = in.ReadReal32();
      break;
    case 0x5dc07be6:
      to.mWaypointSpeedInterpolationMode = LdrToEnum_WaypointSpeedInterpolationMode(in);
      break;
    case 0x88eaffc2:
      to.mSplineAdvancementDirection = LdrToEnum_SplineAdvancementDirection(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaypointSpeedControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaypointSpeedControl::DeepCopyTo(const SLdrWaypointSpeedControl& from, SLdrWaypointSpeedControl& to) {
  to.mInitialPercentage = from.mInitialPercentage;
  to.mWaypointSpeedInterpolationMode = from.mWaypointSpeedInterpolationMode;
  to.mSplineAdvancementDirection = from.mSplineAdvancementDirection;
}

SLdrWaypointSpeedControl SLdrWaypointSpeedControl::MakeCopy(const SLdrWaypointSpeedControl& from) {
  SLdrWaypointSpeedControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrWaypointSpeedControl);
