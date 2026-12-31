// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMotionSplineCollisionGeneration_RectangularPipe.hpp"

SLdrMotionSplineCollisionGeneration_RectangularPipe::SLdrMotionSplineCollisionGeneration_RectangularPipe()
: x34_(1.0f)
, x38_(2.0f)
, x3c_(2.0f)
, x40_(0) {}

SLdrMotionSplineCollisionGeneration_RectangularPipe::~SLdrMotionSplineCollisionGeneration_RectangularPipe() {}

ETypedefInterfaceType SLdrMotionSplineCollisionGeneration_RectangularPipe::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc2e75fbb); }

void SLdrMotionSplineCollisionGeneration_RectangularPipe::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMotionSplineCollisionGeneration_RectangularPipe::Clone() const {
  rstl::ncrc_ptr< SLdrMotionSplineCollisionGeneration_RectangularPipe > copy = rstl::make_ncrc_ptr< SLdrMotionSplineCollisionGeneration_RectangularPipe >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMotionSplineCollisionGeneration_RectangularPipe::Load(SLdrMotionSplineCollisionGeneration_RectangularPipe& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2a606aee:
      SLdrCollisionMaterial::Load(to.mCollisionMaterial, in, context);
      break;
    case 0x6303e4f2:
      to.x34_ = in.ReadReal32();
      break;
    case 0x58994a0e:
      to.x38_ = in.ReadReal32();
      break;
    case 0x69946f5a:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x0adcb7ac:
      to.x40_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMotionSplineCollisionGeneration_RectangularPipe::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2a606aee:
      size += SLdrCollisionMaterial::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMotionSplineCollisionGeneration_RectangularPipe::DeepCopyTo(const SLdrMotionSplineCollisionGeneration_RectangularPipe& from, SLdrMotionSplineCollisionGeneration_RectangularPipe& to) {
  SLdrCollisionMaterial::DeepCopyTo(from.mCollisionMaterial, to.mCollisionMaterial);
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
}

SLdrMotionSplineCollisionGeneration_RectangularPipe SLdrMotionSplineCollisionGeneration_RectangularPipe::MakeCopy(const SLdrMotionSplineCollisionGeneration_RectangularPipe& from) {
  SLdrMotionSplineCollisionGeneration_RectangularPipe copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMotionSplineCollisionGeneration_RectangularPipe);
