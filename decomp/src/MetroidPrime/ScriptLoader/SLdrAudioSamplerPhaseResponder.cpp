// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioSamplerPhaseResponder.hpp"

SLdrAudioSamplerPhaseResponder::SLdrAudioSamplerPhaseResponder()
: x78_(1.0f) {}

SLdrAudioSamplerPhaseResponder::~SLdrAudioSamplerPhaseResponder() {}

void SLdrAudioSamplerPhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioSamplerPhaseResponder::Load(SLdrAudioSamplerPhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x913bbc98:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x29597fc2:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0x7e945839:
      to.x78_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioSamplerPhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x913bbc98:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x29597fc2:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioSamplerPhaseResponder::DeepCopyTo(const SLdrAudioSamplerPhaseResponder& from, SLdrAudioSamplerPhaseResponder& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
}

SLdrAudioSamplerPhaseResponder SLdrAudioSamplerPhaseResponder::MakeCopy(const SLdrAudioSamplerPhaseResponder& from) {
  SLdrAudioSamplerPhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioSamplerPhaseResponder);
