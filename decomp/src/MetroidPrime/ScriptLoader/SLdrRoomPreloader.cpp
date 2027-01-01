// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRoomPreloader.hpp"

SLdrRoomPreloader::SLdrRoomPreloader()
: x8_(CObjectId::Invalid())
, x18_(true) {}

SLdrRoomPreloader::~SLdrRoomPreloader() {}

void SLdrRoomPreloader::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRoomPreloader::Load(SLdrRoomPreloader& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7585ecb7:
      to.x8_ = CObjectId(in);
      break;
    case 0xf575a4a6:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRoomPreloader::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRoomPreloader::DeepCopyTo(const SLdrRoomPreloader& from, SLdrRoomPreloader& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
}

SLdrRoomPreloader SLdrRoomPreloader::MakeCopy(const SLdrRoomPreloader& from) {
  SLdrRoomPreloader copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRoomPreloader);
