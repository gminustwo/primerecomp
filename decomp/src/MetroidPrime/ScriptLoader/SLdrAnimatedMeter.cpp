// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimatedMeter.hpp"

SLdrAnimatedMeter::SLdrAnimatedMeter()
: x8_(CDataEnumValue::Invalid())
, x48_(0)
, x4c_(0)
, x50_(0)
, x54_(false)
, x55_(false)
, x56_(true)
, x57_(false)
, x58_(true)
, x59_(true) {}

SLdrAnimatedMeter::~SLdrAnimatedMeter() {}

void SLdrAnimatedMeter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimatedMeter::Load(SLdrAnimatedMeter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x748997b2:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x5f3c20fd:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xc356f3d8:
      to.x48_ = in.ReadUint32();
      break;
    case 0x9c3db511:
      to.x4c_ = in.ReadUint32();
      break;
    case 0xa05be221:
      to.x50_ = in.ReadUint32();
      break;
    case 0x090cbe2f:
      to.x54_ = in.ReadBool();
      break;
    case 0x27f10cca:
      to.x55_ = in.ReadBool();
      break;
    case 0x77a2224f:
      to.x56_ = in.ReadBool();
      break;
    case 0x739a0bfa:
      to.x57_ = in.ReadBool();
      break;
    case 0x9b2ae5b1:
      to.x58_ = in.ReadBool();
      break;
    case 0x26b1b0cc:
      to.x59_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimatedMeter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5f3c20fd:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimatedMeter::DeepCopyTo(const SLdrAnimatedMeter& from, SLdrAnimatedMeter& to) {
  to.x8_ = from.x8_;
  to.mSpline = from.mSpline;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x55_ = from.x55_;
  to.x56_ = from.x56_;
  to.x57_ = from.x57_;
  to.x58_ = from.x58_;
  to.x59_ = from.x59_;
}

SLdrAnimatedMeter SLdrAnimatedMeter::MakeCopy(const SLdrAnimatedMeter& from) {
  SLdrAnimatedMeter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimatedMeter);
