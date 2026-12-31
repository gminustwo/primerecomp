// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteriaElement.hpp"

SLdrMIDINoteEventCriteriaElement::SLdrMIDINoteEventCriteriaElement()
: x0_(0)
, x4_(127)
, x8_(0)
, xc_(127) {}

SLdrMIDINoteEventCriteriaElement::~SLdrMIDINoteEventCriteriaElement() {}

void SLdrMIDINoteEventCriteriaElement::Load(SLdrMIDINoteEventCriteriaElement& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x94589cf9:
      to.x0_ = in.ReadUint32();
      break;
    case 0x541b12de:
      to.x4_ = in.ReadInt32();
      break;
    case 0x01aed24d:
      to.x8_ = in.ReadUint32();
      break;
    case 0x20921753:
      to.xc_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDINoteEventCriteriaElement::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDINoteEventCriteriaElement::DeepCopyTo(const SLdrMIDINoteEventCriteriaElement& from, SLdrMIDINoteEventCriteriaElement& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrMIDINoteEventCriteriaElement SLdrMIDINoteEventCriteriaElement::MakeCopy(const SLdrMIDINoteEventCriteriaElement& from) {
  SLdrMIDINoteEventCriteriaElement copy;
  DeepCopyTo(from, copy);
  return copy;
}
