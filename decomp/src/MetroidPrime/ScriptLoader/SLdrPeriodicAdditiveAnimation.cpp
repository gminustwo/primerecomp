// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPeriodicAdditiveAnimation.hpp"

SLdrPeriodicAdditiveAnimation::SLdrPeriodicAdditiveAnimation()
: x0_(rstl::string_l(""))
, x18_(rstl::string_l(""))
, x30_(0)
, x34_(1e+05f)
, x38_(true) {}

SLdrPeriodicAdditiveAnimation::~SLdrPeriodicAdditiveAnimation() {}

void SLdrPeriodicAdditiveAnimation::Load(SLdrPeriodicAdditiveAnimation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa0454ea4:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x6b0c2e2a:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xfeefbd59:
      to.x30_ = in.ReadUint32();
      break;
    case 0x4b5eff8c:
      to.x34_ = in.ReadReal32();
      break;
    case 0x78d0f781:
      to.x38_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPeriodicAdditiveAnimation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPeriodicAdditiveAnimation::DeepCopyTo(const SLdrPeriodicAdditiveAnimation& from, SLdrPeriodicAdditiveAnimation& to) {
  to.x0_ = from.x0_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
}

SLdrPeriodicAdditiveAnimation SLdrPeriodicAdditiveAnimation::MakeCopy(const SLdrPeriodicAdditiveAnimation& from) {
  SLdrPeriodicAdditiveAnimation copy;
  DeepCopyTo(from, copy);
  return copy;
}
