// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioOcclusionVolume.hpp"

SLdrAudioOcclusionVolume::SLdrAudioOcclusionVolume()
: x40_(0.0f)
, x44_(false) {}

SLdrAudioOcclusionVolume::~SLdrAudioOcclusionVolume() {}

void SLdrAudioOcclusionVolume::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioOcclusionVolume::Load(SLdrAudioOcclusionVolume& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xded556f0:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xb260b13d:
      to.x40_ = in.ReadReal32();
      break;
    case 0x1b7c76e9:
      to.x44_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioOcclusionVolume::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xded556f0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioOcclusionVolume::DeepCopyTo(const SLdrAudioOcclusionVolume& from, SLdrAudioOcclusionVolume& to) {
  to.mSpline = from.mSpline;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
}

SLdrAudioOcclusionVolume SLdrAudioOcclusionVolume::MakeCopy(const SLdrAudioOcclusionVolume& from) {
  SLdrAudioOcclusionVolume copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioOcclusionVolume);
