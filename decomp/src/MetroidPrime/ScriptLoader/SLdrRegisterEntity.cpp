// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRegisterEntity.hpp"

SLdrRegisterEntity::SLdrRegisterEntity()
: x8_(CDataEnumValue::Invalid()) {}

SLdrRegisterEntity::~SLdrRegisterEntity() {}

void SLdrRegisterEntity::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRegisterEntity::Load(SLdrRegisterEntity& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x81d23370:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRegisterEntity::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRegisterEntity::DeepCopyTo(const SLdrRegisterEntity& from, SLdrRegisterEntity& to) {
  to.x8_ = from.x8_;
}

SLdrRegisterEntity SLdrRegisterEntity::MakeCopy(const SLdrRegisterEntity& from) {
  SLdrRegisterEntity copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRegisterEntity);
