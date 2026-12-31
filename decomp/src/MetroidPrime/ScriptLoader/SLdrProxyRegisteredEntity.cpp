// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProxyRegisteredEntity.hpp"

SLdrProxyRegisteredEntity::SLdrProxyRegisteredEntity()
: x8_(CDataEnumValue::Invalid()) {}

SLdrProxyRegisteredEntity::~SLdrProxyRegisteredEntity() {}

void SLdrProxyRegisteredEntity::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrProxyRegisteredEntity::Load(SLdrProxyRegisteredEntity& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x90674581:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProxyRegisteredEntity::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProxyRegisteredEntity::DeepCopyTo(const SLdrProxyRegisteredEntity& from, SLdrProxyRegisteredEntity& to) {
  to.x8_ = from.x8_;
}

SLdrProxyRegisteredEntity SLdrProxyRegisteredEntity::MakeCopy(const SLdrProxyRegisteredEntity& from) {
  SLdrProxyRegisteredEntity copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrProxyRegisteredEntity);
