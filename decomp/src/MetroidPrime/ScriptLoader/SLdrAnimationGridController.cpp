// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimationGridController.hpp"

SLdrAnimationGridController::SLdrAnimationGridController()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l(""))
, x40_(false) {}

SLdrAnimationGridController::~SLdrAnimationGridController() {}

void SLdrAnimationGridController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimationGridController::Load(SLdrAnimationGridController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbea308e:
      to.x8_ = CObjectId(in);
      break;
    case 0x1a600cb0:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x331babb4:
      to.x30_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x1b20ffb6:
      to.x40_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimationGridController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x331babb4:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimationGridController::DeepCopyTo(const SLdrAnimationGridController& from, SLdrAnimationGridController& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.x40_ = from.x40_;
}

SLdrAnimationGridController SLdrAnimationGridController::MakeCopy(const SLdrAnimationGridController& from) {
  SLdrAnimationGridController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimationGridController);
