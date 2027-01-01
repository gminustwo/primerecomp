// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderTexture.hpp"

SLdrRenderTexture::SLdrRenderTexture()
: x8_(CObjectId::Invalid())
, x4c_(0)
, x50_(0)
, x54_(false)
, x55_(false) {}

SLdrRenderTexture::~SLdrRenderTexture() {}

ETypedefInterfaceType SLdrRenderTexture::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6fc13b67); }

void SLdrRenderTexture::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderTexture::Clone() const {
  rstl::ncrc_ptr< SLdrRenderTexture > copy = rstl::make_ncrc_ptr< SLdrRenderTexture >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderTexture::Load(SLdrRenderTexture& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf32f06a2:
      to.x8_ = CObjectId(in);
      break;
    case 0x38b5ed9f:
      NScriptLoader::LoadStructures(to.x18_, in, context);
      break;
    case 0xc855b207:
      SLdrDepthBiasOverride::Load(to.mDepthBiasOverride, in, context);
      break;
    case 0x9cccb031:
      SLdrRenderTextureFlags::Load(to.mRenderTextureFlags, in, context);
      break;
    case 0x09f51c63:
      to.x4c_ = in.ReadUint32();
      break;
    case 0xab34d992:
      to.x50_ = in.ReadUint32();
      break;
    case 0xc2d110ab:
      to.x54_ = in.ReadBool();
      break;
    case 0xb498904f:
      to.x55_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderTexture::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x38b5ed9f:
      NScriptLoader::AddListSize< SLdrMaterialDataOverride >(size, in);
      break;
    case 0xc855b207:
      size += SLdrDepthBiasOverride::CalculateAllocatedMemorySize(in);
      break;
    case 0x9cccb031:
      size += SLdrRenderTextureFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderTexture::DeepCopyTo(const SLdrRenderTexture& from, SLdrRenderTexture& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  SLdrDepthBiasOverride::DeepCopyTo(from.mDepthBiasOverride, to.mDepthBiasOverride);
  SLdrRenderTextureFlags::DeepCopyTo(from.mRenderTextureFlags, to.mRenderTextureFlags);
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x55_ = from.x55_;
}

SLdrRenderTexture SLdrRenderTexture::MakeCopy(const SLdrRenderTexture& from) {
  SLdrRenderTexture copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderTexture);
