// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHealthDisplay.hpp"

SLdrHealthDisplay::SLdrHealthDisplay()
: x8_(CObjectId::Invalid())
, x88_(CColor4f(0.0023065337f, 0.6877773f, 0.41339815f, 1.0f))
, x98_(CColor4f(0.823439f, 0.32137516f, 0.0f, 1.0f))
, xa8_(CColor4f(0.08794502f, 0.08794502f, 0.08794502f, 1.0f))
, mHealthDisplayMode(ELdrHealthDisplayMode(1))
, xbc_(5.0f)
, xc0_(1.0f)
, xc4_(0.33f)
, xc8_(true) {}

SLdrHealthDisplay::~SLdrHealthDisplay() {}

void SLdrHealthDisplay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHealthDisplay::Load(SLdrHealthDisplay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb42d5d28:
      to.x8_ = CObjectId(in);
      break;
    case 0x8b408deb:
      to.x18_.AssignFromStream(in, context.GetArena());
      break;
    case 0xd311dac7:
      to.x50_.AssignFromStream(in, context.GetArena());
      break;
    case 0x93d4c9e8:
      to.x88_ = CColor4f(in);
      break;
    case 0xafca4373:
      to.x98_ = CColor4f(in);
      break;
    case 0x13dc3210:
      to.xa8_ = CColor4f(in);
      break;
    case 0x9c418e08:
      to.mHealthDisplayMode = LdrToEnum_HealthDisplayMode(in);
      break;
    case 0x1ce1f6a5:
      to.xbc_ = in.ReadReal32();
      break;
    case 0x38fb9225:
      to.xc0_ = in.ReadReal32();
      break;
    case 0x0262a12b:
      to.xc4_ = in.ReadReal32();
      break;
    case 0x00fda2c0:
      to.xc8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHealthDisplay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8b408deb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xd311dac7:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrHealthDisplay::DeepCopyTo(const SLdrHealthDisplay& from, SLdrHealthDisplay& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x50_ = from.x50_;
  to.x88_ = from.x88_;
  to.x98_ = from.x98_;
  to.xa8_ = from.xa8_;
  to.mHealthDisplayMode = from.mHealthDisplayMode;
  to.xbc_ = from.xbc_;
  to.xc0_ = from.xc0_;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
}

SLdrHealthDisplay SLdrHealthDisplay::MakeCopy(const SLdrHealthDisplay& from) {
  SLdrHealthDisplay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHealthDisplay);
