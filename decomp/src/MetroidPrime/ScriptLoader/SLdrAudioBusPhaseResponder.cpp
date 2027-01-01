// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusPhaseResponder.hpp"

SLdrAudioBusPhaseResponder::SLdrAudioBusPhaseResponder()
: mAudioPhaseSampleMode(ELdrAudioPhaseSampleMode(0))
, x34_(false) {}

SLdrAudioBusPhaseResponder::~SLdrAudioBusPhaseResponder() {}

void SLdrAudioBusPhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioBusPhaseResponder::Load(SLdrAudioBusPhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xadc8c639:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0xd49923c7:
      to.mAudioPhaseSampleMode = LdrToEnum_AudioPhaseSampleMode(in);
      break;
    case 0xd65b4b45:
      to.x34_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusPhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xadc8c639:
      NScriptLoader::AddListSize< SLdrAudioBusDriverSettings >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioBusPhaseResponder::DeepCopyTo(const SLdrAudioBusPhaseResponder& from, SLdrAudioBusPhaseResponder& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.mAudioPhaseSampleMode = from.mAudioPhaseSampleMode;
  to.x34_ = from.x34_;
}

SLdrAudioBusPhaseResponder SLdrAudioBusPhaseResponder::MakeCopy(const SLdrAudioBusPhaseResponder& from) {
  SLdrAudioBusPhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioBusPhaseResponder);
