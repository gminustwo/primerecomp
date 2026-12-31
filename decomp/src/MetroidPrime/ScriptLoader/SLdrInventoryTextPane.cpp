// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInventoryTextPane.hpp"

SLdrInventoryTextPane::SLdrInventoryTextPane()
: x8_(CDataEnumValue::Invalid()) {}

SLdrInventoryTextPane::~SLdrInventoryTextPane() {}

void SLdrInventoryTextPane::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrInventoryTextPane::Load(SLdrInventoryTextPane& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x587b171b:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInventoryTextPane::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInventoryTextPane::DeepCopyTo(const SLdrInventoryTextPane& from, SLdrInventoryTextPane& to) {
  to.x8_ = from.x8_;
}

SLdrInventoryTextPane SLdrInventoryTextPane::MakeCopy(const SLdrInventoryTextPane& from) {
  SLdrInventoryTextPane copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrInventoryTextPane);
