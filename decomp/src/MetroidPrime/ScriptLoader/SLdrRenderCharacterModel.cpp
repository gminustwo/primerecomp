// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderCharacterModel.hpp"

SLdrRenderCharacterModel::SLdrRenderCharacterModel()
: x8_(CObjectId::Invalid())
, x18_()
, x28_(rstl::string_l(""))
, x80_(true)
, x81_(true) {}

SLdrRenderCharacterModel::~SLdrRenderCharacterModel() {}

ETypedefInterfaceType SLdrRenderCharacterModel::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf8771358); }

void SLdrRenderCharacterModel::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderCharacterModel::Clone() const {
  rstl::ncrc_ptr< SLdrRenderCharacterModel > copy = rstl::make_ncrc_ptr< SLdrRenderCharacterModel >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderCharacterModel::Load(SLdrRenderCharacterModel& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x82960328:
      to.x8_ = CObjectId(in);
      break;
    case 0x8e70c6d9:
      to.x18_ = CGuid(in);
      break;
    case 0x0ed62b08:
      to.x28_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc696bd12:
      SLdrRenderAnimatedModelFlags::Load(to.mRenderAnimatedModelFlags, in, context);
      break;
    case 0x282dadd2:
      SLdrRenderAnimatedModelSort::Load(to.mRenderAnimatedModelSort, in, context);
      break;
    case 0x69d50103:
      NScriptLoader::LoadStructures(to.x58_, in, context);
      break;
    case 0x9a89ab60:
      to.x80_ = in.ReadBool();
      break;
    case 0x286bcf92:
      to.x81_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderCharacterModel::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc696bd12:
      size += SLdrRenderAnimatedModelFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x282dadd2:
      size += SLdrRenderAnimatedModelSort::CalculateAllocatedMemorySize(in);
      break;
    case 0x69d50103:
      NScriptLoader::AddListSize< SLdrRenderAnimatedModelAnimState >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderCharacterModel::DeepCopyTo(const SLdrRenderCharacterModel& from, SLdrRenderCharacterModel& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  SLdrRenderAnimatedModelFlags::DeepCopyTo(from.mRenderAnimatedModelFlags, to.mRenderAnimatedModelFlags);
  SLdrRenderAnimatedModelSort::DeepCopyTo(from.mRenderAnimatedModelSort, to.mRenderAnimatedModelSort);
  NScriptLoader::DeepCopy(from.x58_, to.x58_);
  to.x80_ = from.x80_;
  to.x81_ = from.x81_;
}

SLdrRenderCharacterModel SLdrRenderCharacterModel::MakeCopy(const SLdrRenderCharacterModel& from) {
  SLdrRenderCharacterModel copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderCharacterModel);
