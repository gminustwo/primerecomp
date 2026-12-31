// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimationController.hpp"

SLdrAnimationController::SLdrAnimationController()
: x30_(3.6e+02f)
, x34_(0.1f)
, x38_(0.1f)
, x3c_(true) {}

SLdrAnimationController::~SLdrAnimationController() {}

void SLdrAnimationController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimationController::Load(SLdrAnimationController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5435052a:
      to.x8_ = NScriptLoader::LoadTypedef< SLdrRenderCharacterModel >(in, context);
      break;
    case 0x7d832d2b:
      SLdrModelLightingData::Load(to.mModelLightingData, in, context);
      break;
    case 0x5d757e94:
      to.x30_ = in.ReadReal32();
      break;
    case 0x04127d0f:
      to.x34_ = in.ReadReal32();
      break;
    case 0x1fa9572b:
      to.x38_ = in.ReadReal32();
      break;
    case 0x4c104d33:
      to.x3c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimationController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5435052a:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x7d832d2b:
      size += SLdrModelLightingData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimationController::DeepCopyTo(const SLdrAnimationController& from, SLdrAnimationController& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrModelLightingData::DeepCopyTo(from.mModelLightingData, to.mModelLightingData);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
}

SLdrAnimationController SLdrAnimationController::MakeCopy(const SLdrAnimationController& from) {
  SLdrAnimationController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimationController);
