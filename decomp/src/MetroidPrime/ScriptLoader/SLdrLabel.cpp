// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLabel.hpp"

SLdrLabel::SLdrLabel()
: mLabelPositionId(ELdrLabelPositionId(0)) {}

SLdrLabel::~SLdrLabel() {}

void SLdrLabel::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLabel::Load(SLdrLabel& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x94120df6:
      to.mLabelPositionId = LdrToEnum_LabelPositionId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLabel::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLabel::DeepCopyTo(const SLdrLabel& from, SLdrLabel& to) {
  to.mLabelPositionId = from.mLabelPositionId;
}

SLdrLabel SLdrLabel::MakeCopy(const SLdrLabel& from) {
  SLdrLabel copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLabel);
