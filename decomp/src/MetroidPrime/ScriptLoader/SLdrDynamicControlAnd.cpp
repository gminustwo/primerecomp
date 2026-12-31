// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlAnd.hpp"

SLdrDynamicControlAnd::SLdrDynamicControlAnd() {}

SLdrDynamicControlAnd::~SLdrDynamicControlAnd() {}

ETypedefInterfaceType SLdrDynamicControlAnd::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x26d791dd); }

void SLdrDynamicControlAnd::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlAnd::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlAnd > copy = rstl::make_ncrc_ptr< SLdrDynamicControlAnd >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlAnd::Load(SLdrDynamicControlAnd& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xada70ca9:
      to.mFirst = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x3a3c4d4b:
      to.mSecond = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlAnd::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xada70ca9:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x3a3c4d4b:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlAnd::DeepCopyTo(const SLdrDynamicControlAnd& from, SLdrDynamicControlAnd& to) {
  NScriptLoader::DeepCopy(from.mFirst, to.mFirst);
  NScriptLoader::DeepCopy(from.mSecond, to.mSecond);
}

SLdrDynamicControlAnd SLdrDynamicControlAnd::MakeCopy(const SLdrDynamicControlAnd& from) {
  SLdrDynamicControlAnd copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlAnd);
