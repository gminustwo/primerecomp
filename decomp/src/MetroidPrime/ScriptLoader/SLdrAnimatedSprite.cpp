// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimatedSprite.hpp"

SLdrAnimatedSprite::SLdrAnimatedSprite()
: x30_(0)
, x34_(1.0f)
, mAnimatedSpriteSourceType(ELdrAnimatedSpriteSourceType(0))
, x3c_(false)
, x3d_(false)
, x3e_(true) {}

SLdrAnimatedSprite::~SLdrAnimatedSprite() {}

void SLdrAnimatedSprite::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimatedSprite::Load(SLdrAnimatedSprite& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcc12a600:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0x8b42eaed:
      to.x30_ = in.ReadInt32();
      break;
    case 0xb746d033:
      to.x34_ = in.ReadReal32();
      break;
    case 0xbd5f2a8e:
      to.mAnimatedSpriteSourceType = LdrToEnum_AnimatedSpriteSourceType(in);
      break;
    case 0xf8a07df6:
      to.x3c_ = in.ReadBool();
      break;
    case 0x85c9d035:
      to.x3d_ = in.ReadBool();
      break;
    case 0xe5c36c66:
      to.x3e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimatedSprite::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcc12a600:
      NScriptLoader::AddValuesSize< CObjectId >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimatedSprite::DeepCopyTo(const SLdrAnimatedSprite& from, SLdrAnimatedSprite& to) {
  to.x8_ = from.x8_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.mAnimatedSpriteSourceType = from.mAnimatedSpriteSourceType;
  to.x3c_ = from.x3c_;
  to.x3d_ = from.x3d_;
  to.x3e_ = from.x3e_;
}

SLdrAnimatedSprite SLdrAnimatedSprite::MakeCopy(const SLdrAnimatedSprite& from) {
  SLdrAnimatedSprite copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimatedSprite);
