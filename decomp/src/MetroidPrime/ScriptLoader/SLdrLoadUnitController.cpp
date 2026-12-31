// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLoadUnitController.hpp"

SLdrLoadUnitController::SLdrLoadUnitController()
: x30_(rstl::string_l("")) {}

SLdrLoadUnitController::~SLdrLoadUnitController() {}

void SLdrLoadUnitController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLoadUnitController::Load(SLdrLoadUnitController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x090907a2:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0x5344b780:
      to.x30_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLoadUnitController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x090907a2:
      NScriptLoader::AddValuesSize< CGuid >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLoadUnitController::DeepCopyTo(const SLdrLoadUnitController& from, SLdrLoadUnitController& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
}

SLdrLoadUnitController SLdrLoadUnitController::MakeCopy(const SLdrLoadUnitController& from) {
  SLdrLoadUnitController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLoadUnitController);
