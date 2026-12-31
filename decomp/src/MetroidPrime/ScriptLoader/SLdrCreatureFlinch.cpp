// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureFlinch.hpp"

SLdrCreatureFlinch::SLdrCreatureFlinch()
: x80_(1.0f)
, x84_(0)
, x88_(false)
, x89_(false)
, x8a_(false)
, x8b_(false) {}

SLdrCreatureFlinch::~SLdrCreatureFlinch() {}

void SLdrCreatureFlinch::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureFlinch::Load(SLdrCreatureFlinch& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b26ca67:
      SLdrDamageVulnerability::Load(to.mDamageVulnerability, in, context);
      break;
    case 0xb068b599:
      to.x80_ = in.ReadReal32();
      break;
    case 0xde99fcee:
      to.x84_ = in.ReadUint32();
      break;
    case 0xc62bc7b4:
      to.x88_ = in.ReadBool();
      break;
    case 0x6cf5165a:
      to.x89_ = in.ReadBool();
      break;
    case 0x60cdf6ee:
      to.x8a_ = in.ReadBool();
      break;
    case 0xf1349b9f:
      to.x8b_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureFlinch::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b26ca67:
      size += SLdrDamageVulnerability::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureFlinch::DeepCopyTo(const SLdrCreatureFlinch& from, SLdrCreatureFlinch& to) {
  SLdrDamageVulnerability::DeepCopyTo(from.mDamageVulnerability, to.mDamageVulnerability);
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x89_ = from.x89_;
  to.x8a_ = from.x8a_;
  to.x8b_ = from.x8b_;
}

SLdrCreatureFlinch SLdrCreatureFlinch::MakeCopy(const SLdrCreatureFlinch& from) {
  SLdrCreatureFlinch copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureFlinch);
