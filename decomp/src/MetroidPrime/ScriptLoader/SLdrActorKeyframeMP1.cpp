// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorKeyframeMP1.hpp"

SLdrActorKeyframeMP1::SLdrActorKeyframeMP1()
: mAnimation(rstl::string_l(""))
, mLifetime(0.0f)
, mFadeOut(0)
, mPlaybackRate(1.0f)
, mLooping(false) {}

SLdrActorKeyframeMP1::~SLdrActorKeyframeMP1() {}

void SLdrActorKeyframeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorKeyframeMP1::Load(SLdrActorKeyframeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x589ff022:
      to.mAnimation = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x1804a1e4:
      to.mLifetime = in.ReadReal32();
      break;
    case 0xdf62d6e8:
      to.mFadeOut = in.ReadInt32();
      break;
    case 0x84720786:
      to.mPlaybackRate = in.ReadReal32();
      break;
    case 0x3c3ec403:
      to.mLooping = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorKeyframeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorKeyframeMP1::DeepCopyTo(const SLdrActorKeyframeMP1& from, SLdrActorKeyframeMP1& to) {
  NScriptLoader::DeepCopy(from.mAnimation, to.mAnimation);
  to.mLifetime = from.mLifetime;
  to.mFadeOut = from.mFadeOut;
  to.mPlaybackRate = from.mPlaybackRate;
  to.mLooping = from.mLooping;
}

SLdrActorKeyframeMP1 SLdrActorKeyframeMP1::MakeCopy(const SLdrActorKeyframeMP1& from) {
  SLdrActorKeyframeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorKeyframeMP1);
