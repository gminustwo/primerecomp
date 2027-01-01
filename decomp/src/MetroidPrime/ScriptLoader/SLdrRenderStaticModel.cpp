// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModel.hpp"

SLdrRenderStaticModel::SLdrRenderStaticModel()
: x8_(CObjectId::Invalid()) {}

SLdrRenderStaticModel::~SLdrRenderStaticModel() {}

ETypedefInterfaceType SLdrRenderStaticModel::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x13f5701a); }

void SLdrRenderStaticModel::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderStaticModel::Clone() const {
  rstl::ncrc_ptr< SLdrRenderStaticModel > copy = rstl::make_ncrc_ptr< SLdrRenderStaticModel >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderStaticModel::Load(SLdrRenderStaticModel& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe8bdc12b:
      to.x8_ = CObjectId(in);
      break;
    case 0xfe69f600:
      NScriptLoader::LoadStructures(to.x18_, in, context);
      break;
    case 0xba315753:
      SLdrDepthBiasOverride::Load(to.mDepthBiasOverride, in, context);
      break;
    case 0xc88cfe7c:
      SLdrRenderStaticModelFlags::Load(to.mRenderStaticModelFlags, in, context);
      break;
    case 0x7721158b:
      SLdrRenderStaticModelSort::Load(to.mRenderStaticModelSort, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderStaticModel::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfe69f600:
      NScriptLoader::AddListSize< SLdrMaterialDataOverride >(size, in);
      break;
    case 0xba315753:
      size += SLdrDepthBiasOverride::CalculateAllocatedMemorySize(in);
      break;
    case 0xc88cfe7c:
      size += SLdrRenderStaticModelFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x7721158b:
      size += SLdrRenderStaticModelSort::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderStaticModel::DeepCopyTo(const SLdrRenderStaticModel& from, SLdrRenderStaticModel& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  SLdrDepthBiasOverride::DeepCopyTo(from.mDepthBiasOverride, to.mDepthBiasOverride);
  SLdrRenderStaticModelFlags::DeepCopyTo(from.mRenderStaticModelFlags, to.mRenderStaticModelFlags);
  SLdrRenderStaticModelSort::DeepCopyTo(from.mRenderStaticModelSort, to.mRenderStaticModelSort);
}

SLdrRenderStaticModel SLdrRenderStaticModel::MakeCopy(const SLdrRenderStaticModel& from) {
  SLdrRenderStaticModel copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderStaticModel);
