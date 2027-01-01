// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameSurfaceCylinder.hpp"

SLdrGameSurfaceCylinder::SLdrGameSurfaceCylinder() {}

SLdrGameSurfaceCylinder::~SLdrGameSurfaceCylinder() {}

ETypedefInterfaceType SLdrGameSurfaceCylinder::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xa5b71844); }

void SLdrGameSurfaceCylinder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameSurfaceCylinder::Clone() const {
  rstl::ncrc_ptr< SLdrGameSurfaceCylinder > copy = rstl::make_ncrc_ptr< SLdrGameSurfaceCylinder >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameSurfaceCylinder::Load(SLdrGameSurfaceCylinder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrGameSurfaceCylinder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameSurfaceCylinder::DeepCopyTo(const SLdrGameSurfaceCylinder& from, SLdrGameSurfaceCylinder& to) {
}

SLdrGameSurfaceCylinder SLdrGameSurfaceCylinder::MakeCopy(const SLdrGameSurfaceCylinder& from) {
  SLdrGameSurfaceCylinder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameSurfaceCylinder);
