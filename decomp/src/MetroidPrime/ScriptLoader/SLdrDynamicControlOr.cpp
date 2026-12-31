// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlOr.hpp"

SLdrDynamicControlOr::SLdrDynamicControlOr() {}

SLdrDynamicControlOr::~SLdrDynamicControlOr() {}

ETypedefInterfaceType SLdrDynamicControlOr::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x14b1379f); }

void SLdrDynamicControlOr::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlOr::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlOr > copy = rstl::make_ncrc_ptr< SLdrDynamicControlOr >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlOr::Load(SLdrDynamicControlOr& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3be6410:
      to.mFirst = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xc1f5469a:
      to.mSecond = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlOr::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3be6410:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xc1f5469a:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlOr::DeepCopyTo(const SLdrDynamicControlOr& from, SLdrDynamicControlOr& to) {
  NScriptLoader::DeepCopy(from.mFirst, to.mFirst);
  NScriptLoader::DeepCopy(from.mSecond, to.mSecond);
}

SLdrDynamicControlOr SLdrDynamicControlOr::MakeCopy(const SLdrDynamicControlOr& from) {
  SLdrDynamicControlOr copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlOr);
