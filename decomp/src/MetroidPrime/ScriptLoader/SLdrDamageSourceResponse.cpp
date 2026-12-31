// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageSourceResponse.hpp"

SLdrDamageSourceResponse::SLdrDamageSourceResponse()
: mDamageSource(ELdrDamageSource(3))
, mDamageVulnerabilityResponse(ELdrDamageVulnerabilityResponse(1)) {}

SLdrDamageSourceResponse::~SLdrDamageSourceResponse() {}

void SLdrDamageSourceResponse::Load(SLdrDamageSourceResponse& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xad385fb2:
      to.mDamageSource = LdrToEnum_DamageSource(in);
      break;
    case 0x339d73e3:
      to.mDamageVulnerabilityResponse = LdrToEnum_DamageVulnerabilityResponse(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDamageSourceResponse::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDamageSourceResponse::DeepCopyTo(const SLdrDamageSourceResponse& from, SLdrDamageSourceResponse& to) {
  to.mDamageSource = from.mDamageSource;
  to.mDamageVulnerabilityResponse = from.mDamageVulnerabilityResponse;
}

SLdrDamageSourceResponse SLdrDamageSourceResponse::MakeCopy(const SLdrDamageSourceResponse& from) {
  SLdrDamageSourceResponse copy;
  DeepCopyTo(from, copy);
  return copy;
}
