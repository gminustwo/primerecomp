// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhysicsDriver.hpp"

SLdrPhysicsDriver::SLdrPhysicsDriver() {}

SLdrPhysicsDriver::~SLdrPhysicsDriver() {}

void SLdrPhysicsDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPhysicsDriver::Load(SLdrPhysicsDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x00e6f9e3:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhysicsDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x00e6f9e3:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhysicsDriver::DeepCopyTo(const SLdrPhysicsDriver& from, SLdrPhysicsDriver& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrPhysicsDriver SLdrPhysicsDriver::MakeCopy(const SLdrPhysicsDriver& from) {
  SLdrPhysicsDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPhysicsDriver);
