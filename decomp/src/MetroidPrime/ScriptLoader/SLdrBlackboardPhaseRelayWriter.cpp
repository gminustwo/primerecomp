// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBlackboardPhaseRelayWriter.hpp"

SLdrBlackboardPhaseRelayWriter::SLdrBlackboardPhaseRelayWriter()
: x8_(CDataEnumValue::Invalid()) {}

SLdrBlackboardPhaseRelayWriter::~SLdrBlackboardPhaseRelayWriter() {}

void SLdrBlackboardPhaseRelayWriter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBlackboardPhaseRelayWriter::Load(SLdrBlackboardPhaseRelayWriter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa7be4f6a:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBlackboardPhaseRelayWriter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBlackboardPhaseRelayWriter::DeepCopyTo(const SLdrBlackboardPhaseRelayWriter& from, SLdrBlackboardPhaseRelayWriter& to) {
  to.x8_ = from.x8_;
}

SLdrBlackboardPhaseRelayWriter SLdrBlackboardPhaseRelayWriter::MakeCopy(const SLdrBlackboardPhaseRelayWriter& from) {
  SLdrBlackboardPhaseRelayWriter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBlackboardPhaseRelayWriter);
