// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptDataRuleConditionPayload.hpp"

SLdrScriptDataRuleConditionPayload::SLdrScriptDataRuleConditionPayload()
: x8_(CStringCRC32(0xffffffff, ""))
, xc_(true) {}

SLdrScriptDataRuleConditionPayload::~SLdrScriptDataRuleConditionPayload() {}

ETypedefInterfaceType SLdrScriptDataRuleConditionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbec867ea); }

void SLdrScriptDataRuleConditionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptDataRuleConditionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrScriptDataRuleConditionPayload > copy = rstl::make_ncrc_ptr< SLdrScriptDataRuleConditionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptDataRuleConditionPayload::Load(SLdrScriptDataRuleConditionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xea2f5f99:
      to.x8_.FromStream(in);
      break;
    case 0x79e68807:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptDataRuleConditionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptDataRuleConditionPayload::DeepCopyTo(const SLdrScriptDataRuleConditionPayload& from, SLdrScriptDataRuleConditionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrScriptDataRuleConditionPayload SLdrScriptDataRuleConditionPayload::MakeCopy(const SLdrScriptDataRuleConditionPayload& from) {
  SLdrScriptDataRuleConditionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptDataRuleConditionPayload);
