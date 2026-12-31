// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAngleCompare.hpp"

SLdrAngleCompare::SLdrAngleCompare()
: x20_(0)
, x24_(0.0f)
, x28_(false)
, x29_(true) {}

SLdrAngleCompare::~SLdrAngleCompare() {}

void SLdrAngleCompare::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAngleCompare::Load(SLdrAngleCompare& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79d1d083:
      SLdrAngleCompareVector::Load(to.x8_, in, context);
      break;
    case 0x8390ad46:
      SLdrAngleCompareVector::Load(to.x14_, in, context);
      break;
    case 0xd1429cf4:
      to.x20_ = in.ReadUint32();
      break;
    case 0x55319f97:
      to.x24_ = in.ReadReal32();
      break;
    case 0x638c650b:
      to.x28_ = in.ReadBool();
      break;
    case 0xe442a555:
      to.x29_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAngleCompare::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79d1d083:
      size += SLdrAngleCompareVector::CalculateAllocatedMemorySize(in);
      break;
    case 0x8390ad46:
      size += SLdrAngleCompareVector::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAngleCompare::DeepCopyTo(const SLdrAngleCompare& from, SLdrAngleCompare& to) {
  SLdrAngleCompareVector::DeepCopyTo(from.x8_, to.x8_);
  SLdrAngleCompareVector::DeepCopyTo(from.x14_, to.x14_);
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x29_ = from.x29_;
}

SLdrAngleCompare SLdrAngleCompare::MakeCopy(const SLdrAngleCompare& from) {
  SLdrAngleCompare copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAngleCompare);
