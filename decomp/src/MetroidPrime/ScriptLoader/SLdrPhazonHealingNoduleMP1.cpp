// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhazonHealingNoduleMP1.hpp"

SLdrPhazonHealingNoduleMP1::SLdrPhazonHealingNoduleMP1()
: mParticleDescId(CObjectId::Invalid())
, mActorLctr(rstl::string_l(""))
, x328_(true) {}

SLdrPhazonHealingNoduleMP1::~SLdrPhazonHealingNoduleMP1() {}

void SLdrPhazonHealingNoduleMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPhazonHealingNoduleMP1::Load(SLdrPhazonHealingNoduleMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xab5dc600:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xac66bef3:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xabf84987:
      to.mParticleDescId = CObjectId(in);
      break;
    case 0x07745c44:
      to.mActorLctr = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7766a5c6:
      to.x328_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhazonHealingNoduleMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xab5dc600:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xac66bef3:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhazonHealingNoduleMP1::DeepCopyTo(const SLdrPhazonHealingNoduleMP1& from, SLdrPhazonHealingNoduleMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mParticleDescId = from.mParticleDescId;
  NScriptLoader::DeepCopy(from.mActorLctr, to.mActorLctr);
  to.x328_ = from.x328_;
}

SLdrPhazonHealingNoduleMP1 SLdrPhazonHealingNoduleMP1::MakeCopy(const SLdrPhazonHealingNoduleMP1& from) {
  SLdrPhazonHealingNoduleMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPhazonHealingNoduleMP1);
