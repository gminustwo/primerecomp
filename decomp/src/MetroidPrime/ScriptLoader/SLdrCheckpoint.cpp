// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCheckpoint.hpp"

SLdrCheckpoint::SLdrCheckpoint()
: x30_(0)
, x34_(3.0f)
, x38_(true)
, x39_(false)
, x3a_(false) {}

SLdrCheckpoint::~SLdrCheckpoint() {}

void SLdrCheckpoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCheckpoint::Load(SLdrCheckpoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd4e336fc:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0xc7c6ec2e:
      to.x30_ = in.ReadUint32();
      break;
    case 0x39df067f:
      to.x34_ = in.ReadReal32();
      break;
    case 0x52c7e134:
      to.x38_ = in.ReadBool();
      break;
    case 0x93180427:
      to.x39_ = in.ReadBool();
      break;
    case 0xc10a7c56:
      to.x3a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCheckpoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd4e336fc:
      NScriptLoader::AddValuesSize< CGuid >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCheckpoint::DeepCopyTo(const SLdrCheckpoint& from, SLdrCheckpoint& to) {
  to.x8_ = from.x8_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x39_ = from.x39_;
  to.x3a_ = from.x3a_;
}

SLdrCheckpoint SLdrCheckpoint::MakeCopy(const SLdrCheckpoint& from) {
  SLdrCheckpoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCheckpoint);
