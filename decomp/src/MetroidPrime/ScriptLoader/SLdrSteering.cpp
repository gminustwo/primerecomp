// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSteering.hpp"

SLdrSteering::SLdrSteering()
: x8_(0)
, xc_(true)
, xd_(false)
, xe_(false) {}

SLdrSteering::~SLdrSteering() {}

void SLdrSteering::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSteering::Load(SLdrSteering& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb596284f:
      to.x8_ = in.ReadUint32();
      break;
    case 0x3f9ddb85:
      to.xc_ = in.ReadBool();
      break;
    case 0xa01bffb5:
      to.xd_ = in.ReadBool();
      break;
    case 0x88b7642d:
      to.xe_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSteering::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSteering::DeepCopyTo(const SLdrSteering& from, SLdrSteering& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
  to.xe_ = from.xe_;
}

SLdrSteering SLdrSteering::MakeCopy(const SLdrSteering& from) {
  SLdrSteering copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSteering);
