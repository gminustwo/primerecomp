// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCinematicSkipHandler.hpp"

SLdrCinematicSkipHandler::SLdrCinematicSkipHandler()
: x8_(0)
, xc_(2.0f)
, x10_(true)
, x11_(false) {}

SLdrCinematicSkipHandler::~SLdrCinematicSkipHandler() {}

void SLdrCinematicSkipHandler::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCinematicSkipHandler::Load(SLdrCinematicSkipHandler& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x429c881f:
      to.x8_ = in.ReadUint32();
      break;
    case 0xadd6ff88:
      to.xc_ = in.ReadReal32();
      break;
    case 0x0aa781cc:
      to.x10_ = in.ReadBool();
      break;
    case 0xf88668d1:
      to.x11_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCinematicSkipHandler::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCinematicSkipHandler::DeepCopyTo(const SLdrCinematicSkipHandler& from, SLdrCinematicSkipHandler& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
}

SLdrCinematicSkipHandler SLdrCinematicSkipHandler::MakeCopy(const SLdrCinematicSkipHandler& from) {
  SLdrCinematicSkipHandler copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCinematicSkipHandler);
