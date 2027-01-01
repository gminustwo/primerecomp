// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChorusSettings.hpp"

SLdrChorusSettings::SLdrChorusSettings()
: x118_(3.0f)
, x11c_(0.2f)
, x120_(0.8f)
, x124_(0.7f)
, x128_(0) {}

SLdrChorusSettings::~SLdrChorusSettings() {}

void SLdrChorusSettings::Load(SLdrChorusSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x84c76fc3:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x80e7e009:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x4a47a853:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0xcb39b71f:
      to.xa8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x133f3be3:
      to.xe0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x6e117fa7:
      to.x118_ = in.ReadReal32();
      break;
    case 0x3f67129f:
      to.x11c_ = in.ReadReal32();
      break;
    case 0x9371fa9b:
      to.x120_ = in.ReadReal32();
      break;
    case 0xaefaa2b7:
      to.x124_ = in.ReadReal32();
      break;
    case 0x8728f935:
      to.x128_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChorusSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x84c76fc3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x80e7e009:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x4a47a853:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xcb39b71f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x133f3be3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrChorusSettings::DeepCopyTo(const SLdrChorusSettings& from, SLdrChorusSettings& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.x70_ = from.x70_;
  to.xa8_ = from.xa8_;
  to.xe0_ = from.xe0_;
  to.x118_ = from.x118_;
  to.x11c_ = from.x11c_;
  to.x120_ = from.x120_;
  to.x124_ = from.x124_;
  to.x128_ = from.x128_;
}

SLdrChorusSettings SLdrChorusSettings::MakeCopy(const SLdrChorusSettings& from) {
  SLdrChorusSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
