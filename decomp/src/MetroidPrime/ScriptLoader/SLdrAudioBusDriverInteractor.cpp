// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriverInteractor.hpp"

SLdrAudioBusDriverInteractor::SLdrAudioBusDriverInteractor()
: x8_(0.1f)
, xc_(true) {}

SLdrAudioBusDriverInteractor::~SLdrAudioBusDriverInteractor() {}

void SLdrAudioBusDriverInteractor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioBusDriverInteractor::Load(SLdrAudioBusDriverInteractor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x42ac61e3:
      to.x8_ = in.ReadReal32();
      break;
    case 0x4befc397:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusDriverInteractor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioBusDriverInteractor::DeepCopyTo(const SLdrAudioBusDriverInteractor& from, SLdrAudioBusDriverInteractor& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrAudioBusDriverInteractor SLdrAudioBusDriverInteractor::MakeCopy(const SLdrAudioBusDriverInteractor& from) {
  SLdrAudioBusDriverInteractor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioBusDriverInteractor);
