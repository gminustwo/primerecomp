// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBlackboardRealNumberWriter.hpp"

SLdrBlackboardRealNumberWriter::SLdrBlackboardRealNumberWriter()
: x8_(CDataEnumValue::Invalid()) {}

SLdrBlackboardRealNumberWriter::~SLdrBlackboardRealNumberWriter() {}

void SLdrBlackboardRealNumberWriter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBlackboardRealNumberWriter::Load(SLdrBlackboardRealNumberWriter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfd1d93b4:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBlackboardRealNumberWriter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBlackboardRealNumberWriter::DeepCopyTo(const SLdrBlackboardRealNumberWriter& from, SLdrBlackboardRealNumberWriter& to) {
  to.x8_ = from.x8_;
}

SLdrBlackboardRealNumberWriter SLdrBlackboardRealNumberWriter::MakeCopy(const SLdrBlackboardRealNumberWriter& from) {
  SLdrBlackboardRealNumberWriter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBlackboardRealNumberWriter);
