// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionRelativeToOther.hpp"

SLdrScriptConditionRelativeToOther::SLdrScriptConditionRelativeToOther() {}

SLdrScriptConditionRelativeToOther::~SLdrScriptConditionRelativeToOther() {}

ETypedefInterfaceType SLdrScriptConditionRelativeToOther::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x920222e7); }

void SLdrScriptConditionRelativeToOther::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptConditionRelativeToOther::Clone() const {
  rstl::ncrc_ptr< SLdrScriptConditionRelativeToOther > copy = rstl::make_ncrc_ptr< SLdrScriptConditionRelativeToOther >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptConditionRelativeToOther::Load(SLdrScriptConditionRelativeToOther& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb9a78048:
      to.mCondition = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptConditionRelativeToOther::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb9a78048:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptConditionRelativeToOther::DeepCopyTo(const SLdrScriptConditionRelativeToOther& from, SLdrScriptConditionRelativeToOther& to) {
  NScriptLoader::DeepCopy(from.mCondition, to.mCondition);
}

SLdrScriptConditionRelativeToOther SLdrScriptConditionRelativeToOther::MakeCopy(const SLdrScriptConditionRelativeToOther& from) {
  SLdrScriptConditionRelativeToOther copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptConditionRelativeToOther);
