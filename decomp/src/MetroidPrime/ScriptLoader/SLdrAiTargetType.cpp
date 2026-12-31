// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAiTargetType.hpp"

SLdrAiTargetType::SLdrAiTargetType()
: mTypes() {}

SLdrAiTargetType::~SLdrAiTargetType() {}

void SLdrAiTargetType::Load(SLdrAiTargetType& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xada9ad12:
      to.mTypes.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAiTargetType::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xada9ad12:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAiTargetType::DeepCopyTo(const SLdrAiTargetType& from, SLdrAiTargetType& to) {
  to.mTypes = from.mTypes;
}

SLdrAiTargetType SLdrAiTargetType::MakeCopy(const SLdrAiTargetType& from) {
  SLdrAiTargetType copy;
  DeepCopyTo(from, copy);
  return copy;
}
