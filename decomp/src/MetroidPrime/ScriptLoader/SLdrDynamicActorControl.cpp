// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicActorControl.hpp"

SLdrDynamicActorControl::SLdrDynamicActorControl() {}

SLdrDynamicActorControl::~SLdrDynamicActorControl() {}

void SLdrDynamicActorControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDynamicActorControl::Load(SLdrDynamicActorControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf0c6f023:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicActorControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf0c6f023:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicActorControl::DeepCopyTo(const SLdrDynamicActorControl& from, SLdrDynamicActorControl& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrDynamicActorControl SLdrDynamicActorControl::MakeCopy(const SLdrDynamicActorControl& from) {
  SLdrDynamicActorControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDynamicActorControl);
