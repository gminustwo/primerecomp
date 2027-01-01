// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameSurfaceTrapezoid.hpp"

SLdrGameSurfaceTrapezoid::SLdrGameSurfaceTrapezoid()
: mTopWidth(1.0f) {}

SLdrGameSurfaceTrapezoid::~SLdrGameSurfaceTrapezoid() {}

ETypedefInterfaceType SLdrGameSurfaceTrapezoid::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x782d4103); }

void SLdrGameSurfaceTrapezoid::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameSurfaceTrapezoid::Clone() const {
  rstl::ncrc_ptr< SLdrGameSurfaceTrapezoid > copy = rstl::make_ncrc_ptr< SLdrGameSurfaceTrapezoid >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameSurfaceTrapezoid::Load(SLdrGameSurfaceTrapezoid& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5268f90a:
      to.mTopWidth = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameSurfaceTrapezoid::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameSurfaceTrapezoid::DeepCopyTo(const SLdrGameSurfaceTrapezoid& from, SLdrGameSurfaceTrapezoid& to) {
  to.mTopWidth = from.mTopWidth;
}

SLdrGameSurfaceTrapezoid SLdrGameSurfaceTrapezoid::MakeCopy(const SLdrGameSurfaceTrapezoid& from) {
  SLdrGameSurfaceTrapezoid copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameSurfaceTrapezoid);
