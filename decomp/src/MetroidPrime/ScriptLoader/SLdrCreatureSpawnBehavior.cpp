// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureSpawnBehavior.hpp"

SLdrCreatureSpawnBehavior::SLdrCreatureSpawnBehavior()
: x10_(0)
, mInitialDelay(0.0f)
, mInitialDelayVariance(0.0f)
, mJumpHeight(0.0f)
, x20_(false)
, x21_(false)
, x22_(false)
, x23_(false) {}

SLdrCreatureSpawnBehavior::~SLdrCreatureSpawnBehavior() {}

void SLdrCreatureSpawnBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureSpawnBehavior::Load(SLdrCreatureSpawnBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x322b2b5a:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0x4225ce16:
      to.x10_ = in.ReadUint32();
      break;
    case 0xe8fabf70:
      to.mInitialDelay = in.ReadReal32();
      break;
    case 0xbdac6768:
      to.mInitialDelayVariance = in.ReadReal32();
      break;
    case 0x34c9e530:
      to.mJumpHeight = in.ReadReal32();
      break;
    case 0x876e3387:
      to.x20_ = in.ReadBool();
      break;
    case 0x6b46ccf9:
      to.x21_ = in.ReadBool();
      break;
    case 0x65fd10a5:
      to.x22_ = in.ReadBool();
      break;
    case 0x22ea9c0d:
      to.x23_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureSpawnBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x322b2b5a:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureSpawnBehavior::DeepCopyTo(const SLdrCreatureSpawnBehavior& from, SLdrCreatureSpawnBehavior& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  to.x10_ = from.x10_;
  to.mInitialDelay = from.mInitialDelay;
  to.mInitialDelayVariance = from.mInitialDelayVariance;
  to.mJumpHeight = from.mJumpHeight;
  to.x20_ = from.x20_;
  to.x21_ = from.x21_;
  to.x22_ = from.x22_;
  to.x23_ = from.x23_;
}

SLdrCreatureSpawnBehavior SLdrCreatureSpawnBehavior::MakeCopy(const SLdrCreatureSpawnBehavior& from) {
  SLdrCreatureSpawnBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureSpawnBehavior);
