// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMotionSplineCollisionGeneration_Rectilinear.hpp"

SLdrMotionSplineCollisionGeneration_Rectilinear::SLdrMotionSplineCollisionGeneration_Rectilinear()
: x34_(0.25f)
, x38_(0.25f)
, x3c_(1.0f) {}

SLdrMotionSplineCollisionGeneration_Rectilinear::~SLdrMotionSplineCollisionGeneration_Rectilinear() {}

ETypedefInterfaceType SLdrMotionSplineCollisionGeneration_Rectilinear::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x86bfc871); }

void SLdrMotionSplineCollisionGeneration_Rectilinear::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMotionSplineCollisionGeneration_Rectilinear::Clone() const {
  rstl::ncrc_ptr< SLdrMotionSplineCollisionGeneration_Rectilinear > copy = rstl::make_ncrc_ptr< SLdrMotionSplineCollisionGeneration_Rectilinear >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMotionSplineCollisionGeneration_Rectilinear::Load(SLdrMotionSplineCollisionGeneration_Rectilinear& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5fc255c3:
      SLdrCollisionMaterial::Load(to.mCollisionMaterial, in, context);
      break;
    case 0x8ba030a1:
      to.x34_ = in.ReadReal32();
      break;
    case 0xc94ce3fa:
      to.x38_ = in.ReadReal32();
      break;
    case 0x665b67b4:
      to.x3c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMotionSplineCollisionGeneration_Rectilinear::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5fc255c3:
      size += SLdrCollisionMaterial::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMotionSplineCollisionGeneration_Rectilinear::DeepCopyTo(const SLdrMotionSplineCollisionGeneration_Rectilinear& from, SLdrMotionSplineCollisionGeneration_Rectilinear& to) {
  SLdrCollisionMaterial::DeepCopyTo(from.mCollisionMaterial, to.mCollisionMaterial);
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
}

SLdrMotionSplineCollisionGeneration_Rectilinear SLdrMotionSplineCollisionGeneration_Rectilinear::MakeCopy(const SLdrMotionSplineCollisionGeneration_Rectilinear& from) {
  SLdrMotionSplineCollisionGeneration_Rectilinear copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMotionSplineCollisionGeneration_Rectilinear);
