// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterInclude.hpp"

SLdrCollisionFilterInclude::SLdrCollisionFilterInclude() {}

SLdrCollisionFilterInclude::~SLdrCollisionFilterInclude() {}

ETypedefInterfaceType SLdrCollisionFilterInclude::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2d0a9dd3); }

void SLdrCollisionFilterInclude::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCollisionFilterInclude::Clone() const {
  rstl::ncrc_ptr< SLdrCollisionFilterInclude > copy = rstl::make_ncrc_ptr< SLdrCollisionFilterInclude >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCollisionFilterInclude::Load(SLdrCollisionFilterInclude& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x30014d95:
      SLdrCollisionFilterMaterials::Load(to.mCollisionFilterMaterials, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionFilterInclude::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x30014d95:
      size += SLdrCollisionFilterMaterials::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionFilterInclude::DeepCopyTo(const SLdrCollisionFilterInclude& from, SLdrCollisionFilterInclude& to) {
  SLdrCollisionFilterMaterials::DeepCopyTo(from.mCollisionFilterMaterials, to.mCollisionFilterMaterials);
}

SLdrCollisionFilterInclude SLdrCollisionFilterInclude::MakeCopy(const SLdrCollisionFilterInclude& from) {
  SLdrCollisionFilterInclude copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCollisionFilterInclude);
