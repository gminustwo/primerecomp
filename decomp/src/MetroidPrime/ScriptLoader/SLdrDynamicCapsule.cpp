// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicCapsule.hpp"

SLdrDynamicCapsule::SLdrDynamicCapsule()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mHeight(0.0f)
, mRadius(0.0f)
, mRotatesWithObject(false) {}

SLdrDynamicCapsule::~SLdrDynamicCapsule() {}

ETypedefInterfaceType SLdrDynamicCapsule::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x3e5d2d22); }

void SLdrDynamicCapsule::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicCapsule::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicCapsule > copy = rstl::make_ncrc_ptr< SLdrDynamicCapsule >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicCapsule::Load(SLdrDynamicCapsule& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b0bdae3:
      to.mOffset = CVector3f(in);
      break;
    case 0xa028ba88:
      to.mHeight = in.ReadReal32();
      break;
    case 0x9380d2c0:
      to.mRadius = in.ReadReal32();
      break;
    case 0x20358549:
      to.mRotatesWithObject = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicCapsule::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicCapsule::DeepCopyTo(const SLdrDynamicCapsule& from, SLdrDynamicCapsule& to) {
  to.mOffset = from.mOffset;
  to.mHeight = from.mHeight;
  to.mRadius = from.mRadius;
  to.mRotatesWithObject = from.mRotatesWithObject;
}

SLdrDynamicCapsule SLdrDynamicCapsule::MakeCopy(const SLdrDynamicCapsule& from) {
  SLdrDynamicCapsule copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicCapsule);
