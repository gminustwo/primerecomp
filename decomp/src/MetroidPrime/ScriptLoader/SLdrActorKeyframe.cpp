// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorKeyframe.hpp"

SLdrActorKeyframe::SLdrActorKeyframe()
: x8_(CObjectId::Invalid())
, x40_(-1)
, x44_(false)
, x45_(false)
, x46_(false)
, x47_(false) {}

SLdrActorKeyframe::~SLdrActorKeyframe() {}

void SLdrActorKeyframe::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorKeyframe::Load(SLdrActorKeyframe& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x03f651c0:
      to.x8_ = CObjectId(in);
      break;
    case 0x7d5c2739:
      NScriptLoader::LoadStructures(to.x18_, in, context);
      break;
    case 0x3caebc25:
      to.x40_ = in.ReadInt32();
      break;
    case 0x9ec52472:
      to.x44_ = in.ReadBool();
      break;
    case 0x8c00fe45:
      to.x45_ = in.ReadBool();
      break;
    case 0x984e7394:
      to.x46_ = in.ReadBool();
      break;
    case 0x0abfa353:
      to.x47_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorKeyframe::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7d5c2739:
      NScriptLoader::AddListSize< SLdrActorKeyframeAnimationInfo >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrActorKeyframe::DeepCopyTo(const SLdrActorKeyframe& from, SLdrActorKeyframe& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x45_ = from.x45_;
  to.x46_ = from.x46_;
  to.x47_ = from.x47_;
}

SLdrActorKeyframe SLdrActorKeyframe::MakeCopy(const SLdrActorKeyframe& from) {
  SLdrActorKeyframe copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorKeyframe);
