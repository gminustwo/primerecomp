// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorVertexAnimationPlayList.hpp"

SLdrActorVertexAnimationPlayList::SLdrActorVertexAnimationPlayList()
: x8_(CObjectId::Invalid())
, x40_(120)
, x44_(1)
, x48_(false)
, x49_(false)
, x4a_(false)
, x4b_(false) {}

SLdrActorVertexAnimationPlayList::~SLdrActorVertexAnimationPlayList() {}

void SLdrActorVertexAnimationPlayList::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorVertexAnimationPlayList::Load(SLdrActorVertexAnimationPlayList& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x06500a25:
      to.x8_ = CObjectId(in);
      break;
    case 0x77fc0a00:
      NScriptLoader::LoadStructures(to.x18_, in, context);
      break;
    case 0x3a51e43c:
      to.x40_ = in.ReadInt32();
      break;
    case 0x179f5ba5:
      to.x44_ = in.ReadInt32();
      break;
    case 0x1f35f561:
      to.x48_ = in.ReadBool();
      break;
    case 0xb64b54fa:
      to.x49_ = in.ReadBool();
      break;
    case 0x6d4f3061:
      to.x4a_ = in.ReadBool();
      break;
    case 0x2ee28864:
      to.x4b_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorVertexAnimationPlayList::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77fc0a00:
      NScriptLoader::AddListSize< SLdrActorVertexAnimationPlayListEntry >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrActorVertexAnimationPlayList::DeepCopyTo(const SLdrActorVertexAnimationPlayList& from, SLdrActorVertexAnimationPlayList& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x49_ = from.x49_;
  to.x4a_ = from.x4a_;
  to.x4b_ = from.x4b_;
}

SLdrActorVertexAnimationPlayList SLdrActorVertexAnimationPlayList::MakeCopy(const SLdrActorVertexAnimationPlayList& from) {
  SLdrActorVertexAnimationPlayList copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorVertexAnimationPlayList);
