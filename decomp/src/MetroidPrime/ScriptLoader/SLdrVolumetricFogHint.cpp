// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogHint.hpp"

SLdrVolumetricFogHint::SLdrVolumetricFogHint()
: x30_(true) {}

SLdrVolumetricFogHint::~SLdrVolumetricFogHint() {}

void SLdrVolumetricFogHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrVolumetricFogHint::Load(SLdrVolumetricFogHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf49eb82a:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0x1666a3dc:
      to.x10_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x7528254e:
      to.x20_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x2928fabd:
      to.x30_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFogHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf49eb82a:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    case 0x1666a3dc:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x7528254e:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrVolumetricFogHint::DeepCopyTo(const SLdrVolumetricFogHint& from, SLdrVolumetricFogHint& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  to.x30_ = from.x30_;
}

SLdrVolumetricFogHint SLdrVolumetricFogHint::MakeCopy(const SLdrVolumetricFogHint& from) {
  SLdrVolumetricFogHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrVolumetricFogHint);
