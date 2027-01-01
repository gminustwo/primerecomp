// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlAdd.hpp"

SLdrDynamicControlAdd::SLdrDynamicControlAdd() {}

SLdrDynamicControlAdd::~SLdrDynamicControlAdd() {}

ETypedefInterfaceType SLdrDynamicControlAdd::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xef7a42bf); }

void SLdrDynamicControlAdd::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlAdd::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlAdd > copy = rstl::make_ncrc_ptr< SLdrDynamicControlAdd >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlAdd::Load(SLdrDynamicControlAdd& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x857b207a:
      to.mFirst = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x20fb75c7:
      to.mSecond = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlAdd::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x857b207a:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x20fb75c7:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlAdd::DeepCopyTo(const SLdrDynamicControlAdd& from, SLdrDynamicControlAdd& to) {
  NScriptLoader::DeepCopy(from.mFirst, to.mFirst);
  NScriptLoader::DeepCopy(from.mSecond, to.mSecond);
}

SLdrDynamicControlAdd SLdrDynamicControlAdd::MakeCopy(const SLdrDynamicControlAdd& from) {
  SLdrDynamicControlAdd copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlAdd);
