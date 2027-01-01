// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCompressorSettings.hpp"

SLdrCompressorSettings::SLdrCompressorSettings()
: xe0_(0.0f)
, xe4_(1.0f)
, xe8_(1.0f)
, xec_(1.0f)
, xf0_(0.0f)
, xf4_(0.0f)
, xf8_(false) {}

SLdrCompressorSettings::~SLdrCompressorSettings() {}

void SLdrCompressorSettings::Load(SLdrCompressorSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x58e490d5:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x72e6592b:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x7f551403:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe6206bce:
      to.xa8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x3d9424e3:
      to.xe0_ = in.ReadReal32();
      break;
    case 0x0764dccb:
      to.xe4_ = in.ReadReal32();
      break;
    case 0x622ae3b2:
      to.xe8_ = in.ReadReal32();
      break;
    case 0xb481fb06:
      to.xec_ = in.ReadReal32();
      break;
    case 0xf8542f13:
      to.xf0_ = in.ReadReal32();
      break;
    case 0x103e7acc:
      to.xf4_ = in.ReadReal32();
      break;
    case 0xfbe4acf1:
      to.xf8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCompressorSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x58e490d5:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x72e6592b:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x7f551403:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe6206bce:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCompressorSettings::DeepCopyTo(const SLdrCompressorSettings& from, SLdrCompressorSettings& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.x70_ = from.x70_;
  to.xa8_ = from.xa8_;
  to.xe0_ = from.xe0_;
  to.xe4_ = from.xe4_;
  to.xe8_ = from.xe8_;
  to.xec_ = from.xec_;
  to.xf0_ = from.xf0_;
  to.xf4_ = from.xf4_;
  to.xf8_ = from.xf8_;
}

SLdrCompressorSettings SLdrCompressorSettings::MakeCopy(const SLdrCompressorSettings& from) {
  SLdrCompressorSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
