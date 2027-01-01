// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMotionSplineCollisionGeneration_Pipe.hpp"

SLdrMotionSplineCollisionGeneration_Pipe::SLdrMotionSplineCollisionGeneration_Pipe()
: x34_(1.0f)
, x38_(0.5f)
, x3c_(1.0f)
, x40_(0)
, mStartAngle(0.0f)
, mEndAngle(3.6e+02f) {}

SLdrMotionSplineCollisionGeneration_Pipe::~SLdrMotionSplineCollisionGeneration_Pipe() {}

ETypedefInterfaceType SLdrMotionSplineCollisionGeneration_Pipe::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x93a6f298); }

void SLdrMotionSplineCollisionGeneration_Pipe::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMotionSplineCollisionGeneration_Pipe::Clone() const {
  rstl::ncrc_ptr< SLdrMotionSplineCollisionGeneration_Pipe > copy = rstl::make_ncrc_ptr< SLdrMotionSplineCollisionGeneration_Pipe >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMotionSplineCollisionGeneration_Pipe::Load(SLdrMotionSplineCollisionGeneration_Pipe& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x87116355:
      SLdrCollisionMaterial::Load(to.mCollisionMaterial, in, context);
      break;
    case 0xe1ba24be:
      to.x34_ = in.ReadReal32();
      break;
    case 0x8d566773:
      to.x38_ = in.ReadReal32();
      break;
    case 0x27d2c15b:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x20f72899:
      to.x40_ = in.ReadUint32();
      break;
    case 0xe319a3bc:
      to.mStartAngle = in.ReadReal32();
      break;
    case 0x8e4fc97d:
      to.mEndAngle = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMotionSplineCollisionGeneration_Pipe::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x87116355:
      size += SLdrCollisionMaterial::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMotionSplineCollisionGeneration_Pipe::DeepCopyTo(const SLdrMotionSplineCollisionGeneration_Pipe& from, SLdrMotionSplineCollisionGeneration_Pipe& to) {
  SLdrCollisionMaterial::DeepCopyTo(from.mCollisionMaterial, to.mCollisionMaterial);
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.mStartAngle = from.mStartAngle;
  to.mEndAngle = from.mEndAngle;
}

SLdrMotionSplineCollisionGeneration_Pipe SLdrMotionSplineCollisionGeneration_Pipe::MakeCopy(const SLdrMotionSplineCollisionGeneration_Pipe& from) {
  SLdrMotionSplineCollisionGeneration_Pipe copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMotionSplineCollisionGeneration_Pipe);
