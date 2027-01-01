// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWorldType.hpp"

SLdrWorldType::SLdrWorldType()
: mWorldTypeEnum(ELdrWorldTypeEnum(0)) {}

SLdrWorldType::~SLdrWorldType() {}

void SLdrWorldType::Load(SLdrWorldType& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x72be7f31:
      to.mWorldTypeEnum = LdrToEnum_WorldTypeEnum(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWorldType::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWorldType::DeepCopyTo(const SLdrWorldType& from, SLdrWorldType& to) {
  to.mWorldTypeEnum = from.mWorldTypeEnum;
}

SLdrWorldType SLdrWorldType::MakeCopy(const SLdrWorldType& from) {
  SLdrWorldType copy;
  DeepCopyTo(from, copy);
  return copy;
}
