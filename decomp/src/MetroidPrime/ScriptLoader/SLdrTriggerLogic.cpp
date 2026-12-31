// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerLogic.hpp"

SLdrTriggerLogic::SLdrTriggerLogic()
: x1b_(false)
, x1c_(false) {}

SLdrTriggerLogic::~SLdrTriggerLogic() {}

void SLdrTriggerLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTriggerLogic::Load(SLdrTriggerLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9c59e837:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x06a6023b:
      SLdrTriggerMiscOptions::Load(to.mTriggerMiscOptions, in, context);
      break;
    case 0x297a2f6a:
      to.x1b_ = in.ReadBool();
      break;
    case 0x4175c672:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9c59e837:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x06a6023b:
      size += SLdrTriggerMiscOptions::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTriggerLogic::DeepCopyTo(const SLdrTriggerLogic& from, SLdrTriggerLogic& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrTriggerMiscOptions::DeepCopyTo(from.mTriggerMiscOptions, to.mTriggerMiscOptions);
  to.x1b_ = from.x1b_;
  to.x1c_ = from.x1c_;
}

SLdrTriggerLogic SLdrTriggerLogic::MakeCopy(const SLdrTriggerLogic& from) {
  SLdrTriggerLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTriggerLogic);
