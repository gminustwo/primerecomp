// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrReverbSettings.hpp"

SLdrReverbSettings::SLdrReverbSettings()
: mReverbEarlyMode(ELdrReverbEarlyMode(3))
, mReverbLateMode(ELdrReverbLateMode(5))
, x158_(9e+01f)
, x15c_(12.0f)
, x160_(0.65f)
, x164_(1.0f)
, x168_(0.2f)
, x16c_(0.5f) {}

SLdrReverbSettings::~SLdrReverbSettings() {}

void SLdrReverbSettings::Load(SLdrReverbSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6a21e4b1:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x11b84dff:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x1ec9752a:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0xfacd2945:
      to.xa8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x764bde84:
      to.xe0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xa296d988:
      to.x118_.AssignFromStream(in, context.GetArena());
      break;
    case 0x813126ba:
      to.mReverbEarlyMode = LdrToEnum_ReverbEarlyMode(in);
      break;
    case 0xa7796884:
      to.mReverbLateMode = LdrToEnum_ReverbLateMode(in);
      break;
    case 0xf4f87597:
      to.x158_ = in.ReadReal32();
      break;
    case 0x3264bb66:
      to.x15c_ = in.ReadReal32();
      break;
    case 0x304dcb27:
      to.x160_ = in.ReadReal32();
      break;
    case 0x34185c9a:
      to.x164_ = in.ReadReal32();
      break;
    case 0xb1db5376:
      to.x168_ = in.ReadReal32();
      break;
    case 0x54882c23:
      to.x16c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrReverbSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6a21e4b1:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x11b84dff:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x1ec9752a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xfacd2945:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x764bde84:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xa296d988:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrReverbSettings::DeepCopyTo(const SLdrReverbSettings& from, SLdrReverbSettings& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.x70_ = from.x70_;
  to.xa8_ = from.xa8_;
  to.xe0_ = from.xe0_;
  to.x118_ = from.x118_;
  to.mReverbEarlyMode = from.mReverbEarlyMode;
  to.mReverbLateMode = from.mReverbLateMode;
  to.x158_ = from.x158_;
  to.x15c_ = from.x15c_;
  to.x160_ = from.x160_;
  to.x164_ = from.x164_;
  to.x168_ = from.x168_;
  to.x16c_ = from.x16c_;
}

SLdrReverbSettings SLdrReverbSettings::MakeCopy(const SLdrReverbSettings& from) {
  SLdrReverbSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
