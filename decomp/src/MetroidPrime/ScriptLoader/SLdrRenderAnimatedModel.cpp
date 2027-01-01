// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModel.hpp"

SLdrRenderAnimatedModel::SLdrRenderAnimatedModel()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l(""))
, xc0_(0)
, xc4_(1.0f)
, xc8_(0)
, xcc_(true)
, xcd_(true)
, xce_(true)
, xcf_(true)
, xd0_(false)
, xd1_(false)
, xd2_(true)
, xd3_(true)
, xd4_(false) {}

SLdrRenderAnimatedModel::~SLdrRenderAnimatedModel() {}

ETypedefInterfaceType SLdrRenderAnimatedModel::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xada6b7db); }

void SLdrRenderAnimatedModel::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderAnimatedModel::Clone() const {
  rstl::ncrc_ptr< SLdrRenderAnimatedModel > copy = rstl::make_ncrc_ptr< SLdrRenderAnimatedModel >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderAnimatedModel::Load(SLdrRenderAnimatedModel& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6cd6726a:
      to.x8_ = CObjectId(in);
      break;
    case 0x362ca84b:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xdaf36550:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    case 0xd291c1dd:
      SLdrDepthBiasOverride::Load(to.mDepthBiasOverride, in, context);
      break;
    case 0xaa18b454:
      SLdrRenderAnimatedModelFlags::Load(to.mRenderAnimatedModelFlags, in, context);
      break;
    case 0xde27dfa4:
      SLdrRenderAnimatedModelSort::Load(to.mRenderAnimatedModelSort, in, context);
      break;
    case 0xcc4461fa:
      NScriptLoader::LoadStructures(to.x70_, in, context);
      break;
    case 0x3e23a9ad:
      NScriptLoader::LoadTexts(to.x98_, in, context);
      break;
    case 0x4c296d10:
      to.xc0_ = in.ReadUint32();
      break;
    case 0x1b0b9230:
      to.xc4_ = in.ReadReal32();
      break;
    case 0xb5bfcde3:
      to.xc8_ = in.ReadUint32();
      break;
    case 0xa7b66d7a:
      to.xcc_ = in.ReadBool();
      break;
    case 0xc60d7bb7:
      to.xcd_ = in.ReadBool();
      break;
    case 0x18b6ebf7:
      to.xce_ = in.ReadBool();
      break;
    case 0x68fd5e15:
      to.xcf_ = in.ReadBool();
      break;
    case 0x0ea96e02:
      to.xd0_ = in.ReadBool();
      break;
    case 0x1b69d5ed:
      to.xd1_ = in.ReadBool();
      break;
    case 0x981bf67c:
      to.xd2_ = in.ReadBool();
      break;
    case 0x1f258504:
      to.xd3_ = in.ReadBool();
      break;
    case 0x61d31da5:
      to.xd4_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderAnimatedModel::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdaf36550:
      NScriptLoader::AddListSize< SLdrMaterialDataOverride >(size, in);
      break;
    case 0xd291c1dd:
      size += SLdrDepthBiasOverride::CalculateAllocatedMemorySize(in);
      break;
    case 0xaa18b454:
      size += SLdrRenderAnimatedModelFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0xde27dfa4:
      size += SLdrRenderAnimatedModelSort::CalculateAllocatedMemorySize(in);
      break;
    case 0xcc4461fa:
      NScriptLoader::AddListSize< SLdrRenderAnimatedModelAnimState >(size, in);
      break;
    case 0x3e23a9ad:
      NScriptLoader::AddListSize< rstl::string >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderAnimatedModel::DeepCopyTo(const SLdrRenderAnimatedModel& from, SLdrRenderAnimatedModel& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  SLdrDepthBiasOverride::DeepCopyTo(from.mDepthBiasOverride, to.mDepthBiasOverride);
  SLdrRenderAnimatedModelFlags::DeepCopyTo(from.mRenderAnimatedModelFlags, to.mRenderAnimatedModelFlags);
  SLdrRenderAnimatedModelSort::DeepCopyTo(from.mRenderAnimatedModelSort, to.mRenderAnimatedModelSort);
  NScriptLoader::DeepCopy(from.x70_, to.x70_);
  NScriptLoader::DeepCopy(from.x98_, to.x98_);
  to.xc0_ = from.xc0_;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
  to.xcc_ = from.xcc_;
  to.xcd_ = from.xcd_;
  to.xce_ = from.xce_;
  to.xcf_ = from.xcf_;
  to.xd0_ = from.xd0_;
  to.xd1_ = from.xd1_;
  to.xd2_ = from.xd2_;
  to.xd3_ = from.xd3_;
  to.xd4_ = from.xd4_;
}

SLdrRenderAnimatedModel SLdrRenderAnimatedModel::MakeCopy(const SLdrRenderAnimatedModel& from) {
  SLdrRenderAnimatedModel copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderAnimatedModel);
