// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayConditional.hpp"

SLdrRelayConditional::SLdrRelayConditional()
: xf8_(false) {}

SLdrRelayConditional::~SLdrRelayConditional() {}

void SLdrRelayConditional::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayConditional::Load(SLdrRelayConditional& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc2e39c54:
      SLdrRelayConditionalTest::Load(to.x8_, in, context);
      break;
    case 0x052eb2fa:
      SLdrRelayConditionalTest::Load(to.x44_, in, context);
      break;
    case 0x2292940a:
      SLdrRelayConditionalTest::Load(to.x80_, in, context);
      break;
    case 0x67249679:
      SLdrRelayConditionalTest::Load(to.xbc_, in, context);
      break;
    case 0x3ffe7883:
      to.xf8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayConditional::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc2e39c54:
      size += SLdrRelayConditionalTest::CalculateAllocatedMemorySize(in);
      break;
    case 0x052eb2fa:
      size += SLdrRelayConditionalTest::CalculateAllocatedMemorySize(in);
      break;
    case 0x2292940a:
      size += SLdrRelayConditionalTest::CalculateAllocatedMemorySize(in);
      break;
    case 0x67249679:
      size += SLdrRelayConditionalTest::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRelayConditional::DeepCopyTo(const SLdrRelayConditional& from, SLdrRelayConditional& to) {
  SLdrRelayConditionalTest::DeepCopyTo(from.x8_, to.x8_);
  SLdrRelayConditionalTest::DeepCopyTo(from.x44_, to.x44_);
  SLdrRelayConditionalTest::DeepCopyTo(from.x80_, to.x80_);
  SLdrRelayConditionalTest::DeepCopyTo(from.xbc_, to.xbc_);
  to.xf8_ = from.xf8_;
}

SLdrRelayConditional SLdrRelayConditional::MakeCopy(const SLdrRelayConditional& from) {
  SLdrRelayConditional copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayConditional);
