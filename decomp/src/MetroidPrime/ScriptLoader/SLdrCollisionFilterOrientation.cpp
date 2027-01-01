// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterOrientation.hpp"

SLdrCollisionFilterOrientation::SLdrCollisionFilterOrientation() {}

SLdrCollisionFilterOrientation::~SLdrCollisionFilterOrientation() {}

ETypedefInterfaceType SLdrCollisionFilterOrientation::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8683448a); }

void SLdrCollisionFilterOrientation::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCollisionFilterOrientation::Clone() const {
  rstl::ncrc_ptr< SLdrCollisionFilterOrientation > copy = rstl::make_ncrc_ptr< SLdrCollisionFilterOrientation >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCollisionFilterOrientation::Load(SLdrCollisionFilterOrientation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb67ad5ae:
      SLdrCollisionOrientations::Load(to.mCollisionOrientations, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionFilterOrientation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb67ad5ae:
      size += SLdrCollisionOrientations::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionFilterOrientation::DeepCopyTo(const SLdrCollisionFilterOrientation& from, SLdrCollisionFilterOrientation& to) {
  SLdrCollisionOrientations::DeepCopyTo(from.mCollisionOrientations, to.mCollisionOrientations);
}

SLdrCollisionFilterOrientation SLdrCollisionFilterOrientation::MakeCopy(const SLdrCollisionFilterOrientation& from) {
  SLdrCollisionFilterOrientation copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCollisionFilterOrientation);
