// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlMultiply.hpp"

SLdrDynamicControlMultiply::SLdrDynamicControlMultiply() {}

SLdrDynamicControlMultiply::~SLdrDynamicControlMultiply() {}

ETypedefInterfaceType SLdrDynamicControlMultiply::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6b1222cb); }

void SLdrDynamicControlMultiply::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlMultiply::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlMultiply > copy = rstl::make_ncrc_ptr< SLdrDynamicControlMultiply >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlMultiply::Load(SLdrDynamicControlMultiply& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1b206f1d:
      to.mFirst = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xa64ff991:
      to.mSecond = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlMultiply::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1b206f1d:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xa64ff991:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlMultiply::DeepCopyTo(const SLdrDynamicControlMultiply& from, SLdrDynamicControlMultiply& to) {
  NScriptLoader::DeepCopy(from.mFirst, to.mFirst);
  NScriptLoader::DeepCopy(from.mSecond, to.mSecond);
}

SLdrDynamicControlMultiply SLdrDynamicControlMultiply::MakeCopy(const SLdrDynamicControlMultiply& from) {
  SLdrDynamicControlMultiply copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlMultiply);
