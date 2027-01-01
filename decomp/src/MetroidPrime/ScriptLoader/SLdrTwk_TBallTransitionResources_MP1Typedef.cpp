// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_TBallTransitionResources_MP1Typedef.hpp"

SLdrTwk_TBallTransitionResources_MP1Typedef::SLdrTwk_TBallTransitionResources_MP1Typedef()
: mBallTransitionsANCS(rstl::string_l("BallTransitionsANCS")) {}

SLdrTwk_TBallTransitionResources_MP1Typedef::~SLdrTwk_TBallTransitionResources_MP1Typedef() {}

void SLdrTwk_TBallTransitionResources_MP1Typedef::Load(SLdrTwk_TBallTransitionResources_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc068266e:
      to.mBallTransitionsANCS = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x73fedd41:
      SLdrTwk_TGunResources_MP1Typedef::Load(to.mTwk_TGunResources, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_TBallTransitionResources_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x73fedd41:
      size += SLdrTwk_TGunResources_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_TBallTransitionResources_MP1Typedef::DeepCopyTo(const SLdrTwk_TBallTransitionResources_MP1Typedef& from, SLdrTwk_TBallTransitionResources_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mBallTransitionsANCS, to.mBallTransitionsANCS);
  SLdrTwk_TGunResources_MP1Typedef::DeepCopyTo(from.mTwk_TGunResources, to.mTwk_TGunResources);
}

SLdrTwk_TBallTransitionResources_MP1Typedef SLdrTwk_TBallTransitionResources_MP1Typedef::MakeCopy(const SLdrTwk_TBallTransitionResources_MP1Typedef& from) {
  SLdrTwk_TBallTransitionResources_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
