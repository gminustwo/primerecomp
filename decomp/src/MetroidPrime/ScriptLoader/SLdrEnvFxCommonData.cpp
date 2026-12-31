// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvFxCommonData.hpp"

SLdrEnvFxCommonData::SLdrEnvFxCommonData()
: x0_(CObjectId::Invalid()) {}

SLdrEnvFxCommonData::~SLdrEnvFxCommonData() {}

void SLdrEnvFxCommonData::Load(SLdrEnvFxCommonData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd7c3f99a:
      to.x0_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvFxCommonData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnvFxCommonData::DeepCopyTo(const SLdrEnvFxCommonData& from, SLdrEnvFxCommonData& to) {
  to.x0_ = from.x0_;
}

SLdrEnvFxCommonData SLdrEnvFxCommonData::MakeCopy(const SLdrEnvFxCommonData& from) {
  SLdrEnvFxCommonData copy;
  DeepCopyTo(from, copy);
  return copy;
}
