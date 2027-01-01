// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOcclusion.hpp"

SLdrOcclusion::SLdrOcclusion()
: x8_(0)
, xc_(0)
, x10_(0) {}

SLdrOcclusion::~SLdrOcclusion() {}

void SLdrOcclusion::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrOcclusion::Load(SLdrOcclusion& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbfe61760:
      to.x8_ = in.ReadUint32();
      break;
    case 0x3f886892:
      to.xc_ = in.ReadUint32();
      break;
    case 0xc6482b96:
      to.x10_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOcclusion::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrOcclusion::DeepCopyTo(const SLdrOcclusion& from, SLdrOcclusion& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrOcclusion SLdrOcclusion::MakeCopy(const SLdrOcclusion& from) {
  SLdrOcclusion copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrOcclusion);
