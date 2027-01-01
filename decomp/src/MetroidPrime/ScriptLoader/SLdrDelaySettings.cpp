// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDelaySettings.hpp"

SLdrDelaySettings::SLdrDelaySettings()
: xe0_(4e+02f)
, xe4_(0.6f)
, xe8_(0.1f)
, xec_(1.0f)
, xf0_(0.0f)
, xf4_(-96.0f) {}

SLdrDelaySettings::~SLdrDelaySettings() {}

void SLdrDelaySettings::Load(SLdrDelaySettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x07732279:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xdc26d4c0:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0xc9cd34c4:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0xec60c370:
      to.xa8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x79989168:
      to.xe0_ = in.ReadReal32();
      break;
    case 0x3d2a2144:
      to.xe4_ = in.ReadReal32();
      break;
    case 0xc5acf95b:
      to.xe8_ = in.ReadReal32();
      break;
    case 0x7dc20fe7:
      to.xec_ = in.ReadReal32();
      break;
    case 0xf9877b96:
      to.xf0_ = in.ReadReal32();
      break;
    case 0x61ee193a:
      to.xf4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDelaySettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x07732279:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xdc26d4c0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xc9cd34c4:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xec60c370:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDelaySettings::DeepCopyTo(const SLdrDelaySettings& from, SLdrDelaySettings& to) {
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
}

SLdrDelaySettings SLdrDelaySettings::MakeCopy(const SLdrDelaySettings& from) {
  SLdrDelaySettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
