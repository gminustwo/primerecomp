// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureSniperBehavior.hpp"

SLdrCreatureSniperBehavior::SLdrCreatureSniperBehavior()
: x8_(1e+01f)
, xc_(4.5f)
, x10_(2.0f)
, x14_(6.0f)
, x18_(2e+01f)
, x1c_(1.0f)
, x20_(3e+01f)
, x24_(1.0f)
, x28_(2.0f)
, x2c_(false) {}

SLdrCreatureSniperBehavior::~SLdrCreatureSniperBehavior() {}

void SLdrCreatureSniperBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureSniperBehavior::Load(SLdrCreatureSniperBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x831a2b45:
      to.x8_ = in.ReadReal32();
      break;
    case 0x510665db:
      to.xc_ = in.ReadReal32();
      break;
    case 0x0f6917a2:
      to.x10_ = in.ReadReal32();
      break;
    case 0x1eb7de27:
      to.x14_ = in.ReadReal32();
      break;
    case 0x998af539:
      to.x18_ = in.ReadReal32();
      break;
    case 0x1eee04df:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x150898dd:
      to.x20_ = in.ReadReal32();
      break;
    case 0x62949475:
      to.x24_ = in.ReadReal32();
      break;
    case 0xceb83bdf:
      to.x28_ = in.ReadReal32();
      break;
    case 0x0432082e:
      to.x2c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureSniperBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureSniperBehavior::DeepCopyTo(const SLdrCreatureSniperBehavior& from, SLdrCreatureSniperBehavior& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
}

SLdrCreatureSniperBehavior SLdrCreatureSniperBehavior::MakeCopy(const SLdrCreatureSniperBehavior& from) {
  SLdrCreatureSniperBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureSniperBehavior);
