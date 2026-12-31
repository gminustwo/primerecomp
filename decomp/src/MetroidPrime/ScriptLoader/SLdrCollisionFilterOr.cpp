// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterOr.hpp"

SLdrCollisionFilterOr::SLdrCollisionFilterOr() {}

SLdrCollisionFilterOr::~SLdrCollisionFilterOr() {}

ETypedefInterfaceType SLdrCollisionFilterOr::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xccedcef1); }

void SLdrCollisionFilterOr::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCollisionFilterOr::Clone() const {
  rstl::ncrc_ptr< SLdrCollisionFilterOr > copy = rstl::make_ncrc_ptr< SLdrCollisionFilterOr >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCollisionFilterOr::Load(SLdrCollisionFilterOr& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5d992bfc:
      to.mFirst = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xe22de772:
      to.mSecond = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionFilterOr::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5d992bfc:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xe22de772:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionFilterOr::DeepCopyTo(const SLdrCollisionFilterOr& from, SLdrCollisionFilterOr& to) {
  NScriptLoader::DeepCopy(from.mFirst, to.mFirst);
  NScriptLoader::DeepCopy(from.mSecond, to.mSecond);
}

SLdrCollisionFilterOr SLdrCollisionFilterOr::MakeCopy(const SLdrCollisionFilterOr& from) {
  SLdrCollisionFilterOr copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCollisionFilterOr);
