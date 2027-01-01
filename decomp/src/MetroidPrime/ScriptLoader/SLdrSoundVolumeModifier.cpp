// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSoundVolumeModifier.hpp"

SLdrSoundVolumeModifier::SLdrSoundVolumeModifier()
: x40_(false)
, x41_(false) {}

SLdrSoundVolumeModifier::~SLdrSoundVolumeModifier() {}

void SLdrSoundVolumeModifier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSoundVolumeModifier::Load(SLdrSoundVolumeModifier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa858e791:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x0538d7e2:
      to.x40_ = in.ReadBool();
      break;
    case 0x3776d1d7:
      to.x41_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSoundVolumeModifier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa858e791:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSoundVolumeModifier::DeepCopyTo(const SLdrSoundVolumeModifier& from, SLdrSoundVolumeModifier& to) {
  to.mSpline = from.mSpline;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
}

SLdrSoundVolumeModifier SLdrSoundVolumeModifier::MakeCopy(const SLdrSoundVolumeModifier& from) {
  SLdrSoundVolumeModifier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSoundVolumeModifier);
