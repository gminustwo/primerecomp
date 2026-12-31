// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSampleBankHint.hpp"

SLdrSampleBankHint::SLdrSampleBankHint()
: mBank(CObjectId::Invalid())
, mChannel(0) {}

SLdrSampleBankHint::~SLdrSampleBankHint() {}

void SLdrSampleBankHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSampleBankHint::Load(SLdrSampleBankHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8345e5a6:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0x3949d67e:
      to.mBank = CObjectId(in);
      break;
    case 0xab4b9279:
      to.mChannel = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSampleBankHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8345e5a6:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSampleBankHint::DeepCopyTo(const SLdrSampleBankHint& from, SLdrSampleBankHint& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  to.mBank = from.mBank;
  to.mChannel = from.mChannel;
}

SLdrSampleBankHint SLdrSampleBankHint::MakeCopy(const SLdrSampleBankHint& from) {
  SLdrSampleBankHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSampleBankHint);
