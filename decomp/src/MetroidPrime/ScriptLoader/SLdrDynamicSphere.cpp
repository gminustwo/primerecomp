// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicSphere.hpp"

SLdrDynamicSphere::SLdrDynamicSphere()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mRadius(0.0f) {}

SLdrDynamicSphere::~SLdrDynamicSphere() {}

ETypedefInterfaceType SLdrDynamicSphere::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x29be1666); }

void SLdrDynamicSphere::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicSphere::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicSphere > copy = rstl::make_ncrc_ptr< SLdrDynamicSphere >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicSphere::Load(SLdrDynamicSphere& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3a2863a3:
      to.mOffset = CVector3f(in);
      break;
    case 0x983f44a0:
      to.mRadius = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicSphere::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicSphere::DeepCopyTo(const SLdrDynamicSphere& from, SLdrDynamicSphere& to) {
  to.mOffset = from.mOffset;
  to.mRadius = from.mRadius;
}

SLdrDynamicSphere SLdrDynamicSphere::MakeCopy(const SLdrDynamicSphere& from) {
  SLdrDynamicSphere copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicSphere);
