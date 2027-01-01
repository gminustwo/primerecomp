// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInterAuralCrosstalkSettings.hpp"

SLdrInterAuralCrosstalkSettings::SLdrInterAuralCrosstalkSettings()
: x0_(-96.0f)
, x4_(true) {}

SLdrInterAuralCrosstalkSettings::~SLdrInterAuralCrosstalkSettings() {}

void SLdrInterAuralCrosstalkSettings::Load(SLdrInterAuralCrosstalkSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x210c8478:
      to.x0_ = in.ReadReal32();
      break;
    case 0x0009dfcd:
      to.x4_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInterAuralCrosstalkSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInterAuralCrosstalkSettings::DeepCopyTo(const SLdrInterAuralCrosstalkSettings& from, SLdrInterAuralCrosstalkSettings& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrInterAuralCrosstalkSettings SLdrInterAuralCrosstalkSettings::MakeCopy(const SLdrInterAuralCrosstalkSettings& from) {
  SLdrInterAuralCrosstalkSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
