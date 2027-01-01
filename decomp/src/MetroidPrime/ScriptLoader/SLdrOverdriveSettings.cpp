// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOverdriveSettings.hpp"

SLdrOverdriveSettings::SLdrOverdriveSettings()
: mDistortionType(ELdrDistortionType(0))
, x74_(0)
, x78_(0) {}

SLdrOverdriveSettings::~SLdrOverdriveSettings() {}

void SLdrOverdriveSettings::Load(SLdrOverdriveSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfb8831e3:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x912c0611:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x7f3e1bf1:
      to.mDistortionType = LdrToEnum_DistortionType(in);
      break;
    case 0xbd0a5801:
      to.x74_ = in.ReadUint32();
      break;
    case 0x83404661:
      to.x78_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOverdriveSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfb8831e3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x912c0611:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrOverdriveSettings::DeepCopyTo(const SLdrOverdriveSettings& from, SLdrOverdriveSettings& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.mDistortionType = from.mDistortionType;
  to.x74_ = from.x74_;
  to.x78_ = from.x78_;
}

SLdrOverdriveSettings SLdrOverdriveSettings::MakeCopy(const SLdrOverdriveSettings& from) {
  SLdrOverdriveSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
