// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSetAnimVisibilityState.hpp"

SLdrSetAnimVisibilityState::SLdrSetAnimVisibilityState()
: x8_(rstl::string_l(""))
, x20_(rstl::string_l(""))
, x38_(rstl::string_l(""))
, x50_(rstl::string_l(""))
, x68_(rstl::string_l(""))
, x80_(rstl::string_l(""))
, x98_(rstl::string_l(""))
, xb0_(rstl::string_l(""))
, xc8_(rstl::string_l(""))
, xe0_(rstl::string_l("")) {}

SLdrSetAnimVisibilityState::~SLdrSetAnimVisibilityState() {}

void SLdrSetAnimVisibilityState::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSetAnimVisibilityState::Load(SLdrSetAnimVisibilityState& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x008fd8b3:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x98017093:
      to.x20_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x354696a1:
      to.x38_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x55f61135:
      to.x50_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb66dcd1b:
      to.x68_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc0743e4a:
      to.x80_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf5b2a8e1:
      to.x98_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x6c8e24d7:
      to.xb0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xaa4eb649:
      to.xc8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x32d9fae4:
      to.xe0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSetAnimVisibilityState::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSetAnimVisibilityState::DeepCopyTo(const SLdrSetAnimVisibilityState& from, SLdrSetAnimVisibilityState& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  NScriptLoader::DeepCopy(from.x38_, to.x38_);
  NScriptLoader::DeepCopy(from.x50_, to.x50_);
  NScriptLoader::DeepCopy(from.x68_, to.x68_);
  NScriptLoader::DeepCopy(from.x80_, to.x80_);
  NScriptLoader::DeepCopy(from.x98_, to.x98_);
  NScriptLoader::DeepCopy(from.xb0_, to.xb0_);
  NScriptLoader::DeepCopy(from.xc8_, to.xc8_);
  NScriptLoader::DeepCopy(from.xe0_, to.xe0_);
}

SLdrSetAnimVisibilityState SLdrSetAnimVisibilityState::MakeCopy(const SLdrSetAnimVisibilityState& from) {
  SLdrSetAnimVisibilityState copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSetAnimVisibilityState);
