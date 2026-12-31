// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameSurfacePlane.hpp"

SLdrGameSurfacePlane::SLdrGameSurfacePlane() {}

SLdrGameSurfacePlane::~SLdrGameSurfacePlane() {}

ETypedefInterfaceType SLdrGameSurfacePlane::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x982529a5); }

void SLdrGameSurfacePlane::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameSurfacePlane::Clone() const {
  rstl::ncrc_ptr< SLdrGameSurfacePlane > copy = rstl::make_ncrc_ptr< SLdrGameSurfacePlane >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameSurfacePlane::Load(SLdrGameSurfacePlane& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrGameSurfacePlane::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameSurfacePlane::DeepCopyTo(const SLdrGameSurfacePlane& from, SLdrGameSurfacePlane& to) {
}

SLdrGameSurfacePlane SLdrGameSurfacePlane::MakeCopy(const SLdrGameSurfacePlane& from) {
  SLdrGameSurfacePlane copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameSurfacePlane);
