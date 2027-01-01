// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModel.hpp"

SLdrRenderVertexAnimatedModel::SLdrRenderVertexAnimatedModel()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l(""))
, mVertexAnimationPlayDirection(ELdrVertexAnimationPlayDirection(0))
, mVertexAnimationPlayWrapMode(ELdrVertexAnimationPlayWrapMode(1))
, x74_(1.0f)
, x78_(0)
, x7c_(false) {}

SLdrRenderVertexAnimatedModel::~SLdrRenderVertexAnimatedModel() {}

ETypedefInterfaceType SLdrRenderVertexAnimatedModel::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb93bfeb8); }

void SLdrRenderVertexAnimatedModel::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderVertexAnimatedModel::Clone() const {
  rstl::ncrc_ptr< SLdrRenderVertexAnimatedModel > copy = rstl::make_ncrc_ptr< SLdrRenderVertexAnimatedModel >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderVertexAnimatedModel::Load(SLdrRenderVertexAnimatedModel& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb6aaf8d4:
      to.x8_ = CObjectId(in);
      break;
    case 0xb1208585:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xff4aded6:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    case 0x9b23fe06:
      SLdrDepthBiasOverride::Load(to.mDepthBiasOverride, in, context);
      break;
    case 0xd4aeae9e:
      SLdrRenderVertexAnimatedModelFlags::Load(to.mRenderVertexAnimatedModelFlags, in, context);
      break;
    case 0xd45901ed:
      SLdrRenderVertexAnimatedModelSort::Load(to.mRenderVertexAnimatedModelSort, in, context);
      break;
    case 0x510eb1c9:
      to.mVertexAnimationPlayDirection = LdrToEnum_VertexAnimationPlayDirection(in);
      break;
    case 0x8ac73100:
      to.mVertexAnimationPlayWrapMode = LdrToEnum_VertexAnimationPlayWrapMode(in);
      break;
    case 0xc57f43a4:
      to.x74_ = in.ReadReal32();
      break;
    case 0xd63474c1:
      to.x78_ = in.ReadUint32();
      break;
    case 0xd093a267:
      to.x7c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderVertexAnimatedModel::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xff4aded6:
      NScriptLoader::AddListSize< SLdrMaterialDataOverride >(size, in);
      break;
    case 0x9b23fe06:
      size += SLdrDepthBiasOverride::CalculateAllocatedMemorySize(in);
      break;
    case 0xd4aeae9e:
      size += SLdrRenderVertexAnimatedModelFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0xd45901ed:
      size += SLdrRenderVertexAnimatedModelSort::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderVertexAnimatedModel::DeepCopyTo(const SLdrRenderVertexAnimatedModel& from, SLdrRenderVertexAnimatedModel& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  SLdrDepthBiasOverride::DeepCopyTo(from.mDepthBiasOverride, to.mDepthBiasOverride);
  SLdrRenderVertexAnimatedModelFlags::DeepCopyTo(from.mRenderVertexAnimatedModelFlags, to.mRenderVertexAnimatedModelFlags);
  SLdrRenderVertexAnimatedModelSort::DeepCopyTo(from.mRenderVertexAnimatedModelSort, to.mRenderVertexAnimatedModelSort);
  to.mVertexAnimationPlayDirection = from.mVertexAnimationPlayDirection;
  to.mVertexAnimationPlayWrapMode = from.mVertexAnimationPlayWrapMode;
  to.x74_ = from.x74_;
  to.x78_ = from.x78_;
  to.x7c_ = from.x7c_;
}

SLdrRenderVertexAnimatedModel SLdrRenderVertexAnimatedModel::MakeCopy(const SLdrRenderVertexAnimatedModel& from) {
  SLdrRenderVertexAnimatedModel copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderVertexAnimatedModel);
