// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTagConditionHasAll.hpp"

SLdrTagConditionHasAll::SLdrTagConditionHasAll()
: mInvert(false) {}

SLdrTagConditionHasAll::~SLdrTagConditionHasAll() {}

ETypedefInterfaceType SLdrTagConditionHasAll::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf6924a2b); }

void SLdrTagConditionHasAll::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTagConditionHasAll::Clone() const {
  rstl::ncrc_ptr< SLdrTagConditionHasAll > copy = rstl::make_ncrc_ptr< SLdrTagConditionHasAll >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTagConditionHasAll::Load(SLdrTagConditionHasAll& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x283365cc:
      NScriptLoader::LoadValues(to.mTags, in, context);
      break;
    case 0x70ecdcec:
      to.mInvert = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTagConditionHasAll::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x283365cc:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTagConditionHasAll::DeepCopyTo(const SLdrTagConditionHasAll& from, SLdrTagConditionHasAll& to) {
  to.mTags = from.mTags;
  to.mInvert = from.mInvert;
}

SLdrTagConditionHasAll SLdrTagConditionHasAll::MakeCopy(const SLdrTagConditionHasAll& from) {
  SLdrTagConditionHasAll copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTagConditionHasAll);
