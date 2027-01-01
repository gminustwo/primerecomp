// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEffect.hpp"

SLdrEffect::SLdrEffect()
: x8_(CObjectId::Invalid())
, x58_(3)
, mUpdateTimeOffset(0.0f)
, mRenderTargetScene(ELdrRenderTargetScene(0))
, x64_(true)
, x65_(true)
, x66_(false)
, x67_(false)
, x68_(true)
, x69_(false)
, x6a_(false)
, x6b_(true) {}

SLdrEffect::~SLdrEffect() {}

void SLdrEffect::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEffect::Load(SLdrEffect& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaf601872:
      to.x8_ = CObjectId(in);
      break;
    case 0xd24c340f:
      SLdrModelLightingData::Load(to.mModelLightingData, in, context);
      break;
    case 0x6ed1e567:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    case 0xea5cadcd:
      to.x58_ = in.ReadInt32();
      break;
    case 0xefdb6d35:
      to.mUpdateTimeOffset = in.ReadReal32();
      break;
    case 0x525eb050:
      to.mRenderTargetScene = LdrToEnum_RenderTargetScene(in);
      break;
    case 0x91fbd957:
      to.x64_ = in.ReadBool();
      break;
    case 0x5fb19aea:
      to.x65_ = in.ReadBool();
      break;
    case 0x05b34082:
      to.x66_ = in.ReadBool();
      break;
    case 0x40a4ae1f:
      to.x67_ = in.ReadBool();
      break;
    case 0xe5614e35:
      to.x68_ = in.ReadBool();
      break;
    case 0x8028eaf0:
      to.x69_ = in.ReadBool();
      break;
    case 0x06949136:
      to.x6a_ = in.ReadBool();
      break;
    case 0xc91d4ecc:
      to.x6b_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEffect::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd24c340f:
      size += SLdrModelLightingData::CalculateAllocatedMemorySize(in);
      break;
    case 0x6ed1e567:
      NScriptLoader::AddListSize< SLdrEffectExternalVariableDefaultInfo >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEffect::DeepCopyTo(const SLdrEffect& from, SLdrEffect& to) {
  to.x8_ = from.x8_;
  SLdrModelLightingData::DeepCopyTo(from.mModelLightingData, to.mModelLightingData);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.x58_ = from.x58_;
  to.mUpdateTimeOffset = from.mUpdateTimeOffset;
  to.mRenderTargetScene = from.mRenderTargetScene;
  to.x64_ = from.x64_;
  to.x65_ = from.x65_;
  to.x66_ = from.x66_;
  to.x67_ = from.x67_;
  to.x68_ = from.x68_;
  to.x69_ = from.x69_;
  to.x6a_ = from.x6a_;
  to.x6b_ = from.x6b_;
}

SLdrEffect SLdrEffect::MakeCopy(const SLdrEffect& from) {
  SLdrEffect copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEffect);
