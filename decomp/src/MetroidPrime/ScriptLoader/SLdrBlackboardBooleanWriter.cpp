// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBlackboardBooleanWriter.hpp"

SLdrBlackboardBooleanWriter::SLdrBlackboardBooleanWriter()
: x8_(CDataEnumValue::Invalid()) {}

SLdrBlackboardBooleanWriter::~SLdrBlackboardBooleanWriter() {}

void SLdrBlackboardBooleanWriter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBlackboardBooleanWriter::Load(SLdrBlackboardBooleanWriter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeb318423:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBlackboardBooleanWriter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBlackboardBooleanWriter::DeepCopyTo(const SLdrBlackboardBooleanWriter& from, SLdrBlackboardBooleanWriter& to) {
  to.x8_ = from.x8_;
}

SLdrBlackboardBooleanWriter SLdrBlackboardBooleanWriter::MakeCopy(const SLdrBlackboardBooleanWriter& from) {
  SLdrBlackboardBooleanWriter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBlackboardBooleanWriter);
