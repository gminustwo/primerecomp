// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterExclude.hpp"

SLdrCollisionFilterExclude::SLdrCollisionFilterExclude() {}

SLdrCollisionFilterExclude::~SLdrCollisionFilterExclude() {}

ETypedefInterfaceType SLdrCollisionFilterExclude::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe54547f0); }

void SLdrCollisionFilterExclude::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCollisionFilterExclude::Clone() const {
  rstl::ncrc_ptr< SLdrCollisionFilterExclude > copy = rstl::make_ncrc_ptr< SLdrCollisionFilterExclude >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCollisionFilterExclude::Load(SLdrCollisionFilterExclude& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x70a66c80:
      SLdrCollisionFilterMaterials::Load(to.mCollisionFilterMaterials, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionFilterExclude::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x70a66c80:
      size += SLdrCollisionFilterMaterials::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionFilterExclude::DeepCopyTo(const SLdrCollisionFilterExclude& from, SLdrCollisionFilterExclude& to) {
  SLdrCollisionFilterMaterials::DeepCopyTo(from.mCollisionFilterMaterials, to.mCollisionFilterMaterials);
}

SLdrCollisionFilterExclude SLdrCollisionFilterExclude::MakeCopy(const SLdrCollisionFilterExclude& from) {
  SLdrCollisionFilterExclude copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCollisionFilterExclude);
