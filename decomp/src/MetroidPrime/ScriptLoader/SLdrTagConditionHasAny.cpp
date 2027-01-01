// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTagConditionHasAny.hpp"

SLdrTagConditionHasAny::SLdrTagConditionHasAny()
: mInvert(false) {}

SLdrTagConditionHasAny::~SLdrTagConditionHasAny() {}

ETypedefInterfaceType SLdrTagConditionHasAny::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd7a450aa); }

void SLdrTagConditionHasAny::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTagConditionHasAny::Clone() const {
  rstl::ncrc_ptr< SLdrTagConditionHasAny > copy = rstl::make_ncrc_ptr< SLdrTagConditionHasAny >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTagConditionHasAny::Load(SLdrTagConditionHasAny& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x077f5458:
      NScriptLoader::LoadValues(to.mTags, in, context);
      break;
    case 0x1c3d1d0a:
      to.mInvert = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTagConditionHasAny::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x077f5458:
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

void SLdrTagConditionHasAny::DeepCopyTo(const SLdrTagConditionHasAny& from, SLdrTagConditionHasAny& to) {
  to.mTags = from.mTags;
  to.mInvert = from.mInvert;
}

SLdrTagConditionHasAny SLdrTagConditionHasAny::MakeCopy(const SLdrTagConditionHasAny& from) {
  SLdrTagConditionHasAny copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTagConditionHasAny);
