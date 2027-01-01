// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogInterpolation_Time.hpp"

SLdrVolumetricFogInterpolation_Time::SLdrVolumetricFogInterpolation_Time() {}

SLdrVolumetricFogInterpolation_Time::~SLdrVolumetricFogInterpolation_Time() {}

ETypedefInterfaceType SLdrVolumetricFogInterpolation_Time::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xecfbbf1f); }

void SLdrVolumetricFogInterpolation_Time::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrVolumetricFogInterpolation_Time::Clone() const {
  rstl::ncrc_ptr< SLdrVolumetricFogInterpolation_Time > copy = rstl::make_ncrc_ptr< SLdrVolumetricFogInterpolation_Time >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrVolumetricFogInterpolation_Time::Load(SLdrVolumetricFogInterpolation_Time& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf90b2ff0:
      to.mDeltaTimeModifier = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x1eb6e23f:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFogInterpolation_Time::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf90b2ff0:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x1eb6e23f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrVolumetricFogInterpolation_Time::DeepCopyTo(const SLdrVolumetricFogInterpolation_Time& from, SLdrVolumetricFogInterpolation_Time& to) {
  NScriptLoader::DeepCopy(from.mDeltaTimeModifier, to.mDeltaTimeModifier);
  to.mSpline = from.mSpline;
}

SLdrVolumetricFogInterpolation_Time SLdrVolumetricFogInterpolation_Time::MakeCopy(const SLdrVolumetricFogInterpolation_Time& from) {
  SLdrVolumetricFogInterpolation_Time copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrVolumetricFogInterpolation_Time);
