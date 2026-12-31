// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterAnd.hpp"

SLdrCollisionFilterAnd::SLdrCollisionFilterAnd() {}

SLdrCollisionFilterAnd::~SLdrCollisionFilterAnd() {}

ETypedefInterfaceType SLdrCollisionFilterAnd::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x12a0b563); }

void SLdrCollisionFilterAnd::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCollisionFilterAnd::Clone() const {
  rstl::ncrc_ptr< SLdrCollisionFilterAnd > copy = rstl::make_ncrc_ptr< SLdrCollisionFilterAnd >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCollisionFilterAnd::Load(SLdrCollisionFilterAnd& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcfcdb2c0:
      to.mFirst = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xde69dc34:
      to.mSecond = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionFilterAnd::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcfcdb2c0:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xde69dc34:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionFilterAnd::DeepCopyTo(const SLdrCollisionFilterAnd& from, SLdrCollisionFilterAnd& to) {
  NScriptLoader::DeepCopy(from.mFirst, to.mFirst);
  NScriptLoader::DeepCopy(from.mSecond, to.mSecond);
}

SLdrCollisionFilterAnd SLdrCollisionFilterAnd::MakeCopy(const SLdrCollisionFilterAnd& from) {
  SLdrCollisionFilterAnd copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCollisionFilterAnd);
