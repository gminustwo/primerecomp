// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMotionSplineCollisionGeneration_Tubular.hpp"

SLdrMotionSplineCollisionGeneration_Tubular::SLdrMotionSplineCollisionGeneration_Tubular()
: x34_(1.0f)
, x38_(0.5f)
, x3c_(1.0f)
, mGenerateUnderSpline(false) {}

SLdrMotionSplineCollisionGeneration_Tubular::~SLdrMotionSplineCollisionGeneration_Tubular() {}

ETypedefInterfaceType SLdrMotionSplineCollisionGeneration_Tubular::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x88b2375b); }

void SLdrMotionSplineCollisionGeneration_Tubular::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMotionSplineCollisionGeneration_Tubular::Clone() const {
  rstl::ncrc_ptr< SLdrMotionSplineCollisionGeneration_Tubular > copy = rstl::make_ncrc_ptr< SLdrMotionSplineCollisionGeneration_Tubular >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMotionSplineCollisionGeneration_Tubular::Load(SLdrMotionSplineCollisionGeneration_Tubular& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8d98d05a:
      SLdrCollisionMaterial::Load(to.mCollisionMaterial, in, context);
      break;
    case 0xc539b7f5:
      to.x34_ = in.ReadReal32();
      break;
    case 0x873af13d:
      to.x38_ = in.ReadReal32();
      break;
    case 0x8650f81d:
      to.x3c_ = in.ReadReal32();
      break;
    case 0xd4ae6632:
      to.mGenerateUnderSpline = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMotionSplineCollisionGeneration_Tubular::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8d98d05a:
      size += SLdrCollisionMaterial::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMotionSplineCollisionGeneration_Tubular::DeepCopyTo(const SLdrMotionSplineCollisionGeneration_Tubular& from, SLdrMotionSplineCollisionGeneration_Tubular& to) {
  SLdrCollisionMaterial::DeepCopyTo(from.mCollisionMaterial, to.mCollisionMaterial);
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.mGenerateUnderSpline = from.mGenerateUnderSpline;
}

SLdrMotionSplineCollisionGeneration_Tubular SLdrMotionSplineCollisionGeneration_Tubular::MakeCopy(const SLdrMotionSplineCollisionGeneration_Tubular& from) {
  SLdrMotionSplineCollisionGeneration_Tubular copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMotionSplineCollisionGeneration_Tubular);
