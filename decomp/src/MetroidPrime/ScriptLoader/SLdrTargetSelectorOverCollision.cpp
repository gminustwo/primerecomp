// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorOverCollision.hpp"

SLdrTargetSelectorOverCollision::SLdrTargetSelectorOverCollision()
: mDepth(8.0f) {}

SLdrTargetSelectorOverCollision::~SLdrTargetSelectorOverCollision() {}

ETypedefInterfaceType SLdrTargetSelectorOverCollision::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x31da90fd); }

void SLdrTargetSelectorOverCollision::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorOverCollision::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorOverCollision > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorOverCollision >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorOverCollision::Load(SLdrTargetSelectorOverCollision& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa6cc0a05:
      to.mCollisionFilter = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xa38794e3:
      to.mDepth = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorOverCollision::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa6cc0a05:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetSelectorOverCollision::DeepCopyTo(const SLdrTargetSelectorOverCollision& from, SLdrTargetSelectorOverCollision& to) {
  NScriptLoader::DeepCopy(from.mCollisionFilter, to.mCollisionFilter);
  to.mDepth = from.mDepth;
}

SLdrTargetSelectorOverCollision SLdrTargetSelectorOverCollision::MakeCopy(const SLdrTargetSelectorOverCollision& from) {
  SLdrTargetSelectorOverCollision copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorOverCollision);
