// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRender.hpp"

SLdrRender::SLdrRender()
: mRenderTargetScene(ELdrRenderTargetScene(0))
, x34_(0)
, x38_(true)
, x39_(true) {}

SLdrRender::~SLdrRender() {}

void SLdrRender::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRender::Load(SLdrRender& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x948d7f67:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x2b1317a0:
      SLdrModelLightingData::Load(to.mModelLightingData, in, context);
      break;
    case 0xbfa1049e:
      to.mRenderTargetScene = LdrToEnum_RenderTargetScene(in);
      break;
    case 0x8c7307b4:
      to.x34_ = in.ReadUint32();
      break;
    case 0x80ec379b:
      to.x38_ = in.ReadBool();
      break;
    case 0x9b56a30e:
      to.x39_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRender::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x948d7f67:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x2b1317a0:
      size += SLdrModelLightingData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRender::DeepCopyTo(const SLdrRender& from, SLdrRender& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrModelLightingData::DeepCopyTo(from.mModelLightingData, to.mModelLightingData);
  to.mRenderTargetScene = from.mRenderTargetScene;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x39_ = from.x39_;
}

SLdrRender SLdrRender::MakeCopy(const SLdrRender& from) {
  SLdrRender copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRender);
