// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModelArray.hpp"

SLdrRenderStaticModelArray::SLdrRenderStaticModelArray()
: x6c_(0) {}

SLdrRenderStaticModelArray::~SLdrRenderStaticModelArray() {}

ETypedefInterfaceType SLdrRenderStaticModelArray::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x26be03fa); }

void SLdrRenderStaticModelArray::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderStaticModelArray::Clone() const {
  rstl::ncrc_ptr< SLdrRenderStaticModelArray > copy = rstl::make_ncrc_ptr< SLdrRenderStaticModelArray >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderStaticModelArray::Load(SLdrRenderStaticModelArray& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe2517798:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0xb885cf8c:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    case 0x233abdfb:
      SLdrDepthBiasOverride::Load(to.mDepthBiasOverride, in, context);
      break;
    case 0xc0f38059:
      SLdrRenderStaticModelFlags::Load(to.mRenderStaticModelFlags, in, context);
      break;
    case 0x07a6f289:
      to.x6c_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderStaticModelArray::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe2517798:
      NScriptLoader::AddValuesSize< CObjectId >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0xb885cf8c:
      NScriptLoader::AddListSize< SLdrMaterialDataOverride >(size, in);
      break;
    case 0x233abdfb:
      size += SLdrDepthBiasOverride::CalculateAllocatedMemorySize(in);
      break;
    case 0xc0f38059:
      size += SLdrRenderStaticModelFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderStaticModelArray::DeepCopyTo(const SLdrRenderStaticModelArray& from, SLdrRenderStaticModelArray& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  SLdrDepthBiasOverride::DeepCopyTo(from.mDepthBiasOverride, to.mDepthBiasOverride);
  SLdrRenderStaticModelFlags::DeepCopyTo(from.mRenderStaticModelFlags, to.mRenderStaticModelFlags);
  to.x6c_ = from.x6c_;
}

SLdrRenderStaticModelArray SLdrRenderStaticModelArray::MakeCopy(const SLdrRenderStaticModelArray& from) {
  SLdrRenderStaticModelArray copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderStaticModelArray);
