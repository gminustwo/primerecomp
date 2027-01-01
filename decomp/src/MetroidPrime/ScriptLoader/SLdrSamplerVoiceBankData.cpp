// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSamplerVoiceBankData.hpp"

SLdrSamplerVoiceBankData::SLdrSamplerVoiceBankData()
: x8_(CObjectId::Invalid())
, x18_(0) {}

SLdrSamplerVoiceBankData::~SLdrSamplerVoiceBankData() {}

void SLdrSamplerVoiceBankData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSamplerVoiceBankData::Load(SLdrSamplerVoiceBankData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x90d0a786:
      to.x8_ = CObjectId(in);
      break;
    case 0x6955af89:
      to.x18_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSamplerVoiceBankData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSamplerVoiceBankData::DeepCopyTo(const SLdrSamplerVoiceBankData& from, SLdrSamplerVoiceBankData& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
}

SLdrSamplerVoiceBankData SLdrSamplerVoiceBankData::MakeCopy(const SLdrSamplerVoiceBankData& from) {
  SLdrSamplerVoiceBankData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSamplerVoiceBankData);
