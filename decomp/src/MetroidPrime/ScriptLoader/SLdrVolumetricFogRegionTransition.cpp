// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogRegionTransition.hpp"

SLdrVolumetricFogRegionTransition::SLdrVolumetricFogRegionTransition()
: x48_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x58_(2.5e+02f)
, x5c_(0.01f)
, x60_(1.0f)
, x64_(0.0f) {}

SLdrVolumetricFogRegionTransition::~SLdrVolumetricFogRegionTransition() {}

void SLdrVolumetricFogRegionTransition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrVolumetricFogRegionTransition::Load(SLdrVolumetricFogRegionTransition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfb469204:
      SLdrVolumetricFogRegionTransitionOptions::Load(to.mVolumetricFogRegionTransitionOptions, in, context);
      break;
    case 0xea16bcb9:
      SLdrVolumetricFogRegionTransitionSelections::Load(to.mVolumetricFogRegionTransitionSelections, in, context);
      break;
    case 0x342d67cf:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x1cb90daf:
      to.x48_ = CColor4f(in);
      break;
    case 0x553bab47:
      to.x58_ = in.ReadReal32();
      break;
    case 0xcc1dc65a:
      to.x5c_ = in.ReadReal32();
      break;
    case 0xce534ba6:
      to.x60_ = in.ReadReal32();
      break;
    case 0x08e48e96:
      to.x64_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFogRegionTransition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfb469204:
      size += SLdrVolumetricFogRegionTransitionOptions::CalculateAllocatedMemorySize(in);
      break;
    case 0xea16bcb9:
      size += SLdrVolumetricFogRegionTransitionSelections::CalculateAllocatedMemorySize(in);
      break;
    case 0x342d67cf:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrVolumetricFogRegionTransition::DeepCopyTo(const SLdrVolumetricFogRegionTransition& from, SLdrVolumetricFogRegionTransition& to) {
  SLdrVolumetricFogRegionTransitionOptions::DeepCopyTo(from.mVolumetricFogRegionTransitionOptions, to.mVolumetricFogRegionTransitionOptions);
  SLdrVolumetricFogRegionTransitionSelections::DeepCopyTo(from.mVolumetricFogRegionTransitionSelections, to.mVolumetricFogRegionTransitionSelections);
  to.mSpline = from.mSpline;
  to.x48_ = from.x48_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x64_ = from.x64_;
}

SLdrVolumetricFogRegionTransition SLdrVolumetricFogRegionTransition::MakeCopy(const SLdrVolumetricFogRegionTransition& from) {
  SLdrVolumetricFogRegionTransition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrVolumetricFogRegionTransition);
