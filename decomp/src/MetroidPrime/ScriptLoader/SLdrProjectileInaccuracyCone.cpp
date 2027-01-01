// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileInaccuracyCone.hpp"

SLdrProjectileInaccuracyCone::SLdrProjectileInaccuracyCone()
: mMaxError(2.0f) {}

SLdrProjectileInaccuracyCone::~SLdrProjectileInaccuracyCone() {}

ETypedefInterfaceType SLdrProjectileInaccuracyCone::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x63250de0); }

void SLdrProjectileInaccuracyCone::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileInaccuracyCone::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileInaccuracyCone > copy = rstl::make_ncrc_ptr< SLdrProjectileInaccuracyCone >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileInaccuracyCone::Load(SLdrProjectileInaccuracyCone& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0a72cb5f:
      to.mMaxError = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileInaccuracyCone::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectileInaccuracyCone::DeepCopyTo(const SLdrProjectileInaccuracyCone& from, SLdrProjectileInaccuracyCone& to) {
  to.mMaxError = from.mMaxError;
}

SLdrProjectileInaccuracyCone SLdrProjectileInaccuracyCone::MakeCopy(const SLdrProjectileInaccuracyCone& from) {
  SLdrProjectileInaccuracyCone copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileInaccuracyCone);
