// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPitchshiftSettings.hpp"

SLdrPitchshiftSettings::SLdrPitchshiftSettings()
: x38_(0) {}

SLdrPitchshiftSettings::~SLdrPitchshiftSettings() {}

void SLdrPitchshiftSettings::Load(SLdrPitchshiftSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3683379a:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x94e4c03e:
      to.x38_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPitchshiftSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3683379a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPitchshiftSettings::DeepCopyTo(const SLdrPitchshiftSettings& from, SLdrPitchshiftSettings& to) {
  to.mSpline = from.mSpline;
  to.x38_ = from.x38_;
}

SLdrPitchshiftSettings SLdrPitchshiftSettings::MakeCopy(const SLdrPitchshiftSettings& from) {
  SLdrPitchshiftSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
