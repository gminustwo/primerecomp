// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAttackTypeResponse.hpp"

SLdrAttackTypeResponse::SLdrAttackTypeResponse()
: x0_(CDataEnumValue::Invalid())
, mDamageVulnerabilityResponse(ELdrDamageVulnerabilityResponse(0)) {}

SLdrAttackTypeResponse::~SLdrAttackTypeResponse() {}

void SLdrAttackTypeResponse::Load(SLdrAttackTypeResponse& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc090cb65:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xc4e07792:
      to.mDamageVulnerabilityResponse = LdrToEnum_DamageVulnerabilityResponse(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAttackTypeResponse::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAttackTypeResponse::DeepCopyTo(const SLdrAttackTypeResponse& from, SLdrAttackTypeResponse& to) {
  to.x0_ = from.x0_;
  to.mDamageVulnerabilityResponse = from.mDamageVulnerabilityResponse;
}

SLdrAttackTypeResponse SLdrAttackTypeResponse::MakeCopy(const SLdrAttackTypeResponse& from) {
  SLdrAttackTypeResponse copy;
  DeepCopyTo(from, copy);
  return copy;
}
