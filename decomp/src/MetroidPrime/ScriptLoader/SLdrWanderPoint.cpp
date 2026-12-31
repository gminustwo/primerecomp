// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWanderPoint.hpp"

SLdrWanderPoint::SLdrWanderPoint()
: x98_(5.0f)
, x9c_(2.0f) {}

SLdrWanderPoint::~SLdrWanderPoint() {}

void SLdrWanderPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWanderPoint::Load(SLdrWanderPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x627f2bbf:
      SLdrAIPostCommonData::Load(to.mAIPostCommonData, in, context);
      break;
    case 0xff66f9ea:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    case 0xf08ea57c:
      to.x98_ = in.ReadReal32();
      break;
    case 0x9caaa92d:
      to.x9c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWanderPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x627f2bbf:
      size += SLdrAIPostCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0xff66f9ea:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWanderPoint::DeepCopyTo(const SLdrWanderPoint& from, SLdrWanderPoint& to) {
  SLdrAIPostCommonData::DeepCopyTo(from.mAIPostCommonData, to.mAIPostCommonData);
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
}

SLdrWanderPoint SLdrWanderPoint::MakeCopy(const SLdrWanderPoint& from) {
  SLdrWanderPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWanderPoint);
