// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBloomEffectHint.hpp"

SLdrBloomEffectHint::SLdrBloomEffectHint()
: x30_(false) {}

SLdrBloomEffectHint::~SLdrBloomEffectHint() {}

void SLdrBloomEffectHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBloomEffectHint::Load(SLdrBloomEffectHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf9cd174e:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0x4de75955:
      to.x10_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x0cb26039:
      to.x20_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x684e5f4b:
      to.x30_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBloomEffectHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf9cd174e:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    case 0x4de75955:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x0cb26039:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBloomEffectHint::DeepCopyTo(const SLdrBloomEffectHint& from, SLdrBloomEffectHint& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  to.x30_ = from.x30_;
}

SLdrBloomEffectHint SLdrBloomEffectHint::MakeCopy(const SLdrBloomEffectHint& from) {
  SLdrBloomEffectHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBloomEffectHint);
