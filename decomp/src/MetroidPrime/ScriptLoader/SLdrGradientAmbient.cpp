// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGradientAmbient.hpp"

SLdrGradientAmbient::SLdrGradientAmbient()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x18_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x28_(1.0f)
, mRenderTargetScene(ELdrRenderTargetScene(0)) {}

SLdrGradientAmbient::~SLdrGradientAmbient() {}

void SLdrGradientAmbient::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGradientAmbient::Load(SLdrGradientAmbient& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x052812a6:
      to.x8_ = CColor4f(in);
      break;
    case 0xcd71b9ed:
      to.x18_ = CColor4f(in);
      break;
    case 0x631ef499:
      to.x28_ = in.ReadReal32();
      break;
    case 0x79009ea5:
      to.mRenderTargetScene = LdrToEnum_RenderTargetScene(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGradientAmbient::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGradientAmbient::DeepCopyTo(const SLdrGradientAmbient& from, SLdrGradientAmbient& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  to.mRenderTargetScene = from.mRenderTargetScene;
}

SLdrGradientAmbient SLdrGradientAmbient::MakeCopy(const SLdrGradientAmbient& from) {
  SLdrGradientAmbient copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGradientAmbient);
