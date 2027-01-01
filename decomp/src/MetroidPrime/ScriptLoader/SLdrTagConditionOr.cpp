// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTagConditionOr.hpp"

SLdrTagConditionOr::SLdrTagConditionOr()
: mInvert(false) {}

SLdrTagConditionOr::~SLdrTagConditionOr() {}

ETypedefInterfaceType SLdrTagConditionOr::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5c9ebd48); }

void SLdrTagConditionOr::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTagConditionOr::Clone() const {
  rstl::ncrc_ptr< SLdrTagConditionOr > copy = rstl::make_ncrc_ptr< SLdrTagConditionOr >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTagConditionOr::Load(SLdrTagConditionOr& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3db7bde4:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    case 0xcfade1ca:
      to.mInvert = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTagConditionOr::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3db7bde4:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrITagCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTagConditionOr::DeepCopyTo(const SLdrTagConditionOr& from, SLdrTagConditionOr& to) {
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
  to.mInvert = from.mInvert;
}

SLdrTagConditionOr SLdrTagConditionOr::MakeCopy(const SLdrTagConditionOr& from) {
  SLdrTagConditionOr copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTagConditionOr);
