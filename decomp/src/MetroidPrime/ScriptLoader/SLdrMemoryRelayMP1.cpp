// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMemoryRelayMP1.hpp"

SLdrMemoryRelayMP1::SLdrMemoryRelayMP1()
: mDefaultActive(false)
, mSkipSendActive(false)
, xa_(true) {}

SLdrMemoryRelayMP1::~SLdrMemoryRelayMP1() {}

void SLdrMemoryRelayMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMemoryRelayMP1::Load(SLdrMemoryRelayMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1b87b249:
      to.mDefaultActive = in.ReadBool();
      break;
    case 0x03bf493e:
      to.mSkipSendActive = in.ReadBool();
      break;
    case 0x0590502c:
      to.xa_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMemoryRelayMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMemoryRelayMP1::DeepCopyTo(const SLdrMemoryRelayMP1& from, SLdrMemoryRelayMP1& to) {
  to.mDefaultActive = from.mDefaultActive;
  to.mSkipSendActive = from.mSkipSendActive;
  to.xa_ = from.xa_;
}

SLdrMemoryRelayMP1 SLdrMemoryRelayMP1::MakeCopy(const SLdrMemoryRelayMP1& from) {
  SLdrMemoryRelayMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMemoryRelayMP1);
