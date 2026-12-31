// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSampleBankData.hpp"

SLdrSampleBankData::SLdrSampleBankData()
: x8_(CObjectId::Invalid())
, x18_(0) {}

SLdrSampleBankData::~SLdrSampleBankData() {}

void SLdrSampleBankData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSampleBankData::Load(SLdrSampleBankData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf56e60a1:
      to.x8_ = CObjectId(in);
      break;
    case 0xa8995b06:
      to.x18_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSampleBankData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSampleBankData::DeepCopyTo(const SLdrSampleBankData& from, SLdrSampleBankData& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
}

SLdrSampleBankData SLdrSampleBankData::MakeCopy(const SLdrSampleBankData& from) {
  SLdrSampleBankData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSampleBankData);
