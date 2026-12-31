// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrReactivator.hpp"

SLdrReactivator::SLdrReactivator()
: x8_(40)
, xc_(false)
, xd_(false)
, xe_(false) {}

SLdrReactivator::~SLdrReactivator() {}

void SLdrReactivator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrReactivator::Load(SLdrReactivator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b5fe1ce:
      to.x8_ = in.ReadInt32();
      break;
    case 0x954f3b7b:
      to.xc_ = in.ReadBool();
      break;
    case 0xa3287ab5:
      to.xd_ = in.ReadBool();
      break;
    case 0xf5978d05:
      to.xe_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrReactivator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrReactivator::DeepCopyTo(const SLdrReactivator& from, SLdrReactivator& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
  to.xe_ = from.xe_;
}

SLdrReactivator SLdrReactivator::MakeCopy(const SLdrReactivator& from) {
  SLdrReactivator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrReactivator);
