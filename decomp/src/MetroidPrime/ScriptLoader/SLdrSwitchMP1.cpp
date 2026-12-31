// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSwitchMP1.hpp"

SLdrSwitchMP1::SLdrSwitchMP1()
: mOpened(false)
, mCloseOnOpened(false) {}

SLdrSwitchMP1::~SLdrSwitchMP1() {}

void SLdrSwitchMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSwitchMP1::Load(SLdrSwitchMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb84cdeee:
      to.mOpened = in.ReadBool();
      break;
    case 0x378a7ddd:
      to.mCloseOnOpened = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSwitchMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSwitchMP1::DeepCopyTo(const SLdrSwitchMP1& from, SLdrSwitchMP1& to) {
  to.mOpened = from.mOpened;
  to.mCloseOnOpened = from.mCloseOnOpened;
}

SLdrSwitchMP1 SLdrSwitchMP1::MakeCopy(const SLdrSwitchMP1& from) {
  SLdrSwitchMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSwitchMP1);
