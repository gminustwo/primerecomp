// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageTypeVulnerabilities.hpp"

SLdrDamageTypeVulnerabilities::SLdrDamageTypeVulnerabilities()
: x0_(1.0f)
, x4_(1.0f)
, x8_(1.0f)
, xc_(1.0f)
, x10_(1.0f)
, x14_(false)
, x15_(false)
, x16_(false)
, x17_(false)
, x18_(false) {}

SLdrDamageTypeVulnerabilities::~SLdrDamageTypeVulnerabilities() {}

void SLdrDamageTypeVulnerabilities::Load(SLdrDamageTypeVulnerabilities& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcd031b04:
      to.x0_ = in.ReadReal32();
      break;
    case 0xa5cdc05c:
      to.x4_ = in.ReadReal32();
      break;
    case 0xfc59a10a:
      to.x8_ = in.ReadReal32();
      break;
    case 0x45862a81:
      to.xc_ = in.ReadReal32();
      break;
    case 0x55ecdfc9:
      to.x10_ = in.ReadReal32();
      break;
    case 0x83c47be8:
      to.x14_ = in.ReadBool();
      break;
    case 0x1a7bf013:
      to.x15_ = in.ReadBool();
      break;
    case 0x0a0b755f:
      to.x16_ = in.ReadBool();
      break;
    case 0x764a7ed8:
      to.x17_ = in.ReadBool();
      break;
    case 0x2221b8b4:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDamageTypeVulnerabilities::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDamageTypeVulnerabilities::DeepCopyTo(const SLdrDamageTypeVulnerabilities& from, SLdrDamageTypeVulnerabilities& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x15_ = from.x15_;
  to.x16_ = from.x16_;
  to.x17_ = from.x17_;
  to.x18_ = from.x18_;
}

SLdrDamageTypeVulnerabilities SLdrDamageTypeVulnerabilities::MakeCopy(const SLdrDamageTypeVulnerabilities& from) {
  SLdrDamageTypeVulnerabilities copy;
  DeepCopyTo(from, copy);
  return copy;
}
