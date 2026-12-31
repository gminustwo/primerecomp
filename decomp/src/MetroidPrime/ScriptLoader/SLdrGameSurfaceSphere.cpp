// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameSurfaceSphere.hpp"

SLdrGameSurfaceSphere::SLdrGameSurfaceSphere() {}

SLdrGameSurfaceSphere::~SLdrGameSurfaceSphere() {}

ETypedefInterfaceType SLdrGameSurfaceSphere::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb9a3ae53); }

void SLdrGameSurfaceSphere::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameSurfaceSphere::Clone() const {
  rstl::ncrc_ptr< SLdrGameSurfaceSphere > copy = rstl::make_ncrc_ptr< SLdrGameSurfaceSphere >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameSurfaceSphere::Load(SLdrGameSurfaceSphere& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrGameSurfaceSphere::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameSurfaceSphere::DeepCopyTo(const SLdrGameSurfaceSphere& from, SLdrGameSurfaceSphere& to) {
}

SLdrGameSurfaceSphere SLdrGameSurfaceSphere::MakeCopy(const SLdrGameSurfaceSphere& from) {
  SLdrGameSurfaceSphere copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameSurfaceSphere);
