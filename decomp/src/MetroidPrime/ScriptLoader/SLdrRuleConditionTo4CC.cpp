// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRuleConditionTo4CC.hpp"

SLdrRuleConditionTo4CC::SLdrRuleConditionTo4CC()
: mName(rstl::string_l("?"))
, mSelf4CC(rstl::string_l("????"))
, mOther4CC(rstl::string_l("????")) {}

SLdrRuleConditionTo4CC::~SLdrRuleConditionTo4CC() {}

void SLdrRuleConditionTo4CC::Load(SLdrRuleConditionTo4CC& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc9a28dca:
      to.mName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x034cf774:
      to.mSelf4CC = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xed37aea4:
      to.mOther4CC = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRuleConditionTo4CC::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRuleConditionTo4CC::DeepCopyTo(const SLdrRuleConditionTo4CC& from, SLdrRuleConditionTo4CC& to) {
  NScriptLoader::DeepCopy(from.mName, to.mName);
  NScriptLoader::DeepCopy(from.mSelf4CC, to.mSelf4CC);
  NScriptLoader::DeepCopy(from.mOther4CC, to.mOther4CC);
}

SLdrRuleConditionTo4CC SLdrRuleConditionTo4CC::MakeCopy(const SLdrRuleConditionTo4CC& from) {
  SLdrRuleConditionTo4CC copy;
  DeepCopyTo(from, copy);
  return copy;
}
