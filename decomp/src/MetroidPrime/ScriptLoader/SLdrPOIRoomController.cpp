// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPOIRoomController.hpp"

SLdrPOIRoomController::SLdrPOIRoomController()
: x18_(1.4e+03f)
, x1c_(1.5e+03f) {}

SLdrPOIRoomController::~SLdrPOIRoomController() {}

void SLdrPOIRoomController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPOIRoomController::Load(SLdrPOIRoomController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b36e931:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x5b1142f2:
      to.x18_ = in.ReadReal32();
      break;
    case 0x145162e8:
      to.x1c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPOIRoomController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b36e931:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPOIRoomController::DeepCopyTo(const SLdrPOIRoomController& from, SLdrPOIRoomController& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrPOIRoomController SLdrPOIRoomController::MakeCopy(const SLdrPOIRoomController& from) {
  SLdrPOIRoomController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPOIRoomController);
