// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureRuleSetData.hpp"

SLdrCreatureRuleSetData::SLdrCreatureRuleSetData() {}

SLdrCreatureRuleSetData::~SLdrCreatureRuleSetData() {}

ETypedefInterfaceType SLdrCreatureRuleSetData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc1cb7111); }

void SLdrCreatureRuleSetData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureRuleSetData::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureRuleSetData > copy = rstl::make_ncrc_ptr< SLdrCreatureRuleSetData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureRuleSetData::Load(SLdrCreatureRuleSetData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2cc5d0da:
      NScriptLoader::LoadStructures(to.mSelfAttackTypes, in, context);
      break;
    case 0xc387cb92:
      NScriptLoader::LoadStructures(to.mOtherAttackTypes, in, context);
      break;
    case 0xb8048d8c:
      NScriptLoader::LoadStructures(to.mRuleConditions, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureRuleSetData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2cc5d0da:
      NScriptLoader::AddListSize< SLdrAttackTypeTo4CC >(size, in);
      break;
    case 0xc387cb92:
      NScriptLoader::AddListSize< SLdrAttackTypeTo4CC >(size, in);
      break;
    case 0xb8048d8c:
      NScriptLoader::AddListSize< SLdrRuleConditionTo4CC >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureRuleSetData::DeepCopyTo(const SLdrCreatureRuleSetData& from, SLdrCreatureRuleSetData& to) {
  NScriptLoader::DeepCopy(from.mSelfAttackTypes, to.mSelfAttackTypes);
  NScriptLoader::DeepCopy(from.mOtherAttackTypes, to.mOtherAttackTypes);
  NScriptLoader::DeepCopy(from.mRuleConditions, to.mRuleConditions);
}

SLdrCreatureRuleSetData SLdrCreatureRuleSetData::MakeCopy(const SLdrCreatureRuleSetData& from) {
  SLdrCreatureRuleSetData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureRuleSetData);
