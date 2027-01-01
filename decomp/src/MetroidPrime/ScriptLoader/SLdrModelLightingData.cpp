// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"

SLdrModelLightingData::SLdrModelLightingData()
: x0_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x10_(1.0f)
, x14_(false)
, x15_(true)
, x16_(true)
, x17_(false) {}

SLdrModelLightingData::~SLdrModelLightingData() {}

void SLdrModelLightingData::Load(SLdrModelLightingData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1ac9c6f6:
      to.x0_ = CColor4f(in);
      break;
    case 0xb65b2ef5:
      to.x10_ = in.ReadReal32();
      break;
    case 0xb24e2719:
      to.x14_ = in.ReadBool();
      break;
    case 0x9ab5fd2b:
      to.x15_ = in.ReadBool();
      break;
    case 0x0b639a58:
      to.x16_ = in.ReadBool();
      break;
    case 0x2331cbaa:
      to.x17_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrModelLightingData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrModelLightingData::DeepCopyTo(const SLdrModelLightingData& from, SLdrModelLightingData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x15_ = from.x15_;
  to.x16_ = from.x16_;
  to.x17_ = from.x17_;
}

SLdrModelLightingData SLdrModelLightingData::MakeCopy(const SLdrModelLightingData& from) {
  SLdrModelLightingData copy;
  DeepCopyTo(from, copy);
  return copy;
}
