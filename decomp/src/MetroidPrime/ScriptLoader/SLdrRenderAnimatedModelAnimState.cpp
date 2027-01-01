// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelAnimState.hpp"

SLdrRenderAnimatedModelAnimState::SLdrRenderAnimatedModelAnimState()
: x0_(rstl::string_l(""))
, x18_(true) {}

SLdrRenderAnimatedModelAnimState::~SLdrRenderAnimatedModelAnimState() {}

void SLdrRenderAnimatedModelAnimState::Load(SLdrRenderAnimatedModelAnimState& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x313f0004:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf084159d:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderAnimatedModelAnimState::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderAnimatedModelAnimState::DeepCopyTo(const SLdrRenderAnimatedModelAnimState& from, SLdrRenderAnimatedModelAnimState& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.x18_ = from.x18_;
}

SLdrRenderAnimatedModelAnimState SLdrRenderAnimatedModelAnimState::MakeCopy(const SLdrRenderAnimatedModelAnimState& from) {
  SLdrRenderAnimatedModelAnimState copy;
  DeepCopyTo(from, copy);
  return copy;
}
