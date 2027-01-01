// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorRaycast.hpp"

SLdrTargetSelectorRaycast::SLdrTargetSelectorRaycast()
: mDirection(CVector3f(0.0f, 0.0f, 1.0f))
, mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mLength(1e+01f)
, x50_(true) {}

SLdrTargetSelectorRaycast::~SLdrTargetSelectorRaycast() {}

ETypedefInterfaceType SLdrTargetSelectorRaycast::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x30c95bcf); }

void SLdrTargetSelectorRaycast::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorRaycast::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorRaycast > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorRaycast >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorRaycast::Load(SLdrTargetSelectorRaycast& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x29b565a4:
      to.mDirection = CVector3f(in);
      break;
    case 0x8833e91e:
      to.mOffset = CVector3f(in);
      break;
    case 0xc8f81452:
      SLdrCollisionFilters::Load(to.mIncludeFilters, in, context);
      break;
    case 0x1b28c161:
      SLdrCollisionFilters::Load(to.mExcludeFilters, in, context);
      break;
    case 0x1f8b7b9a:
      to.mLength = in.ReadReal32();
      break;
    case 0x901aa321:
      to.x50_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorRaycast::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc8f81452:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0x1b28c161:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetSelectorRaycast::DeepCopyTo(const SLdrTargetSelectorRaycast& from, SLdrTargetSelectorRaycast& to) {
  to.mDirection = from.mDirection;
  to.mOffset = from.mOffset;
  SLdrCollisionFilters::DeepCopyTo(from.mIncludeFilters, to.mIncludeFilters);
  SLdrCollisionFilters::DeepCopyTo(from.mExcludeFilters, to.mExcludeFilters);
  to.mLength = from.mLength;
  to.x50_ = from.x50_;
}

SLdrTargetSelectorRaycast SLdrTargetSelectorRaycast::MakeCopy(const SLdrTargetSelectorRaycast& from) {
  SLdrTargetSelectorRaycast copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorRaycast);
