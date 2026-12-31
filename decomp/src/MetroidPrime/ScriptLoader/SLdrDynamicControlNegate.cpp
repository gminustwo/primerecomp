// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNegate.hpp"

SLdrDynamicControlNegate::SLdrDynamicControlNegate() {}

SLdrDynamicControlNegate::~SLdrDynamicControlNegate() {}

ETypedefInterfaceType SLdrDynamicControlNegate::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb0ccf480); }

void SLdrDynamicControlNegate::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlNegate::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlNegate > copy = rstl::make_ncrc_ptr< SLdrDynamicControlNegate >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlNegate::Load(SLdrDynamicControlNegate& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9b8063dd:
      to.mControl = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlNegate::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9b8063dd:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlNegate::DeepCopyTo(const SLdrDynamicControlNegate& from, SLdrDynamicControlNegate& to) {
  NScriptLoader::DeepCopy(from.mControl, to.mControl);
}

SLdrDynamicControlNegate SLdrDynamicControlNegate::MakeCopy(const SLdrDynamicControlNegate& from) {
  SLdrDynamicControlNegate copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlNegate);
