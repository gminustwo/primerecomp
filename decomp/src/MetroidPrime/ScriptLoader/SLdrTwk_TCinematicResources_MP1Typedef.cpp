// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_TCinematicResources_MP1Typedef.hpp"

SLdrTwk_TCinematicResources_MP1Typedef::SLdrTwk_TCinematicResources_MP1Typedef() {}

SLdrTwk_TCinematicResources_MP1Typedef::~SLdrTwk_TCinematicResources_MP1Typedef() {}

void SLdrTwk_TCinematicResources_MP1Typedef::Load(SLdrTwk_TCinematicResources_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x966e4002:
      SLdrTwk_TGunResources_MP1Typedef::Load(to.mTwk_TGunResources, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_TCinematicResources_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x966e4002:
      size += SLdrTwk_TGunResources_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_TCinematicResources_MP1Typedef::DeepCopyTo(const SLdrTwk_TCinematicResources_MP1Typedef& from, SLdrTwk_TCinematicResources_MP1Typedef& to) {
  SLdrTwk_TGunResources_MP1Typedef::DeepCopyTo(from.mTwk_TGunResources, to.mTwk_TGunResources);
}

SLdrTwk_TCinematicResources_MP1Typedef SLdrTwk_TCinematicResources_MP1Typedef::MakeCopy(const SLdrTwk_TCinematicResources_MP1Typedef& from) {
  SLdrTwk_TCinematicResources_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
