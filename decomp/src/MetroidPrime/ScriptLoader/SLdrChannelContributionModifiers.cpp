// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChannelContributionModifiers.hpp"

SLdrChannelContributionModifiers::SLdrChannelContributionModifiers()
: x0_(1.0f)
, x4_(1.0f)
, x8_(1.0f)
, xc_(0) {}

SLdrChannelContributionModifiers::~SLdrChannelContributionModifiers() {}

void SLdrChannelContributionModifiers::Load(SLdrChannelContributionModifiers& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6bec431d:
      to.x0_ = in.ReadReal32();
      break;
    case 0xa674c6ef:
      to.x4_ = in.ReadReal32();
      break;
    case 0xe993f798:
      to.x8_ = in.ReadReal32();
      break;
    case 0x181852d0:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChannelContributionModifiers::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrChannelContributionModifiers::DeepCopyTo(const SLdrChannelContributionModifiers& from, SLdrChannelContributionModifiers& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrChannelContributionModifiers SLdrChannelContributionModifiers::MakeCopy(const SLdrChannelContributionModifiers& from) {
  SLdrChannelContributionModifiers copy;
  DeepCopyTo(from, copy);
  return copy;
}
