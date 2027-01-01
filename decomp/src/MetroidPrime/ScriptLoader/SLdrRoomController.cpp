// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRoomController.hpp"

SLdrRoomController::SLdrRoomController()
: x8_(CObjectId::Invalid()) {}

SLdrRoomController::~SLdrRoomController() {}

void SLdrRoomController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRoomController::Load(SLdrRoomController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x30a4d63d:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRoomController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRoomController::DeepCopyTo(const SLdrRoomController& from, SLdrRoomController& to) {
  to.x8_ = from.x8_;
}

SLdrRoomController SLdrRoomController::MakeCopy(const SLdrRoomController& from) {
  SLdrRoomController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRoomController);
