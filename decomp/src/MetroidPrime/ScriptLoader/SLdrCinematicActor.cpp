// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCinematicActor.hpp"

SLdrCinematicActor::SLdrCinematicActor()
: x18_(true)
, x19_(true)
, x1a_(false) {}

SLdrCinematicActor::~SLdrCinematicActor() {}

void SLdrCinematicActor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCinematicActor::Load(SLdrCinematicActor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9e4b1c05:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x8a016024:
      to.x18_ = in.ReadBool();
      break;
    case 0x6f111324:
      to.x19_ = in.ReadBool();
      break;
    case 0x214161a3:
      to.x1a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCinematicActor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9e4b1c05:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCinematicActor::DeepCopyTo(const SLdrCinematicActor& from, SLdrCinematicActor& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x19_ = from.x19_;
  to.x1a_ = from.x1a_;
}

SLdrCinematicActor SLdrCinematicActor::MakeCopy(const SLdrCinematicActor& from) {
  SLdrCinematicActor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCinematicActor);
