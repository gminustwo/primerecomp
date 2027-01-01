// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureFallBehavior.hpp"

SLdrCreatureFallBehavior::SLdrCreatureFallBehavior()
: mLiquidDrag(0.0f)
, xc_(1e+01f)
, x10_(1e+02f)
, x14_(true)
, x15_(true) {}

SLdrCreatureFallBehavior::~SLdrCreatureFallBehavior() {}

void SLdrCreatureFallBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureFallBehavior::Load(SLdrCreatureFallBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc046ec8a:
      to.mLiquidDrag = in.ReadReal32();
      break;
    case 0x25226479:
      to.xc_ = in.ReadReal32();
      break;
    case 0x2833b6fb:
      to.x10_ = in.ReadReal32();
      break;
    case 0x6b04c09f:
      to.x14_ = in.ReadBool();
      break;
    case 0xc49a2803:
      to.x15_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureFallBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureFallBehavior::DeepCopyTo(const SLdrCreatureFallBehavior& from, SLdrCreatureFallBehavior& to) {
  to.mLiquidDrag = from.mLiquidDrag;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x15_ = from.x15_;
}

SLdrCreatureFallBehavior SLdrCreatureFallBehavior::MakeCopy(const SLdrCreatureFallBehavior& from) {
  SLdrCreatureFallBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureFallBehavior);
