// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNot.hpp"

SLdrDynamicControlNot::SLdrDynamicControlNot() {}

SLdrDynamicControlNot::~SLdrDynamicControlNot() {}

ETypedefInterfaceType SLdrDynamicControlNot::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb1d4f567); }

void SLdrDynamicControlNot::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlNot::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlNot > copy = rstl::make_ncrc_ptr< SLdrDynamicControlNot >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlNot::Load(SLdrDynamicControlNot& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd95d564e:
      to.mControl = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlNot::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd95d564e:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicControlNot::DeepCopyTo(const SLdrDynamicControlNot& from, SLdrDynamicControlNot& to) {
  NScriptLoader::DeepCopy(from.mControl, to.mControl);
}

SLdrDynamicControlNot SLdrDynamicControlNot::MakeCopy(const SLdrDynamicControlNot& from) {
  SLdrDynamicControlNot copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlNot);
