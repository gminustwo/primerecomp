// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionWithWorld.hpp"

SLdrCollisionWithWorld::SLdrCollisionWithWorld()
: x18_(0.5f) {}

SLdrCollisionWithWorld::~SLdrCollisionWithWorld() {}

void SLdrCollisionWithWorld::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCollisionWithWorld::Load(SLdrCollisionWithWorld& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77a4e104:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xe18aeb20:
      to.x18_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionWithWorld::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77a4e104:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionWithWorld::DeepCopyTo(const SLdrCollisionWithWorld& from, SLdrCollisionWithWorld& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
}

SLdrCollisionWithWorld SLdrCollisionWithWorld::MakeCopy(const SLdrCollisionWithWorld& from) {
  SLdrCollisionWithWorld copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCollisionWithWorld);
