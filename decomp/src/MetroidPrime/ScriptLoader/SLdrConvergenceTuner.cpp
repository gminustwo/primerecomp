// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrConvergenceTuner.hpp"

SLdrConvergenceTuner::SLdrConvergenceTuner()
: x0_(rstl::string_l("Convergence"))
, x18_(1.0f)
, x1c_(false) {}

SLdrConvergenceTuner::~SLdrConvergenceTuner() {}

void SLdrConvergenceTuner::Load(SLdrConvergenceTuner& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0bb4b38a:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3713029e:
      to.x18_ = in.ReadReal32();
      break;
    case 0xd5dc8112:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrConvergenceTuner::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrConvergenceTuner::DeepCopyTo(const SLdrConvergenceTuner& from, SLdrConvergenceTuner& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrConvergenceTuner SLdrConvergenceTuner::MakeCopy(const SLdrConvergenceTuner& from) {
  SLdrConvergenceTuner copy;
  DeepCopyTo(from, copy);
  return copy;
}
