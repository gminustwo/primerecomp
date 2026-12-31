// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorVertexAnimationPlayListEntry.hpp"

SLdrActorVertexAnimationPlayListEntry::SLdrActorVertexAnimationPlayListEntry()
: x0_(rstl::string_l(""))
, mVertexAnimationPlayDirection(ELdrVertexAnimationPlayDirection(0))
, mVertexAnimationPlayWrapMode(ELdrVertexAnimationPlayWrapMode(1))
, x20_(1.0f)
, x24_(0)
, x28_(0)
, x2c_(false)
, x2d_(false) {}

SLdrActorVertexAnimationPlayListEntry::~SLdrActorVertexAnimationPlayListEntry() {}

void SLdrActorVertexAnimationPlayListEntry::Load(SLdrActorVertexAnimationPlayListEntry& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd1e8adba:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x07eb5825:
      to.mVertexAnimationPlayDirection = LdrToEnum_VertexAnimationPlayDirection(in);
      break;
    case 0xb9ee837d:
      to.mVertexAnimationPlayWrapMode = LdrToEnum_VertexAnimationPlayWrapMode(in);
      break;
    case 0xc5c109f6:
      to.x20_ = in.ReadReal32();
      break;
    case 0x99da0c95:
      to.x24_ = in.ReadUint32();
      break;
    case 0x658a105c:
      to.x28_ = in.ReadUint32();
      break;
    case 0xb26361a4:
      to.x2c_ = in.ReadBool();
      break;
    case 0xe0df35b1:
      to.x2d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorVertexAnimationPlayListEntry::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorVertexAnimationPlayListEntry::DeepCopyTo(const SLdrActorVertexAnimationPlayListEntry& from, SLdrActorVertexAnimationPlayListEntry& to) {
  to.x0_ = from.x0_;
  to.mVertexAnimationPlayDirection = from.mVertexAnimationPlayDirection;
  to.mVertexAnimationPlayWrapMode = from.mVertexAnimationPlayWrapMode;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x2d_ = from.x2d_;
}

SLdrActorVertexAnimationPlayListEntry SLdrActorVertexAnimationPlayListEntry::MakeCopy(const SLdrActorVertexAnimationPlayListEntry& from) {
  SLdrActorVertexAnimationPlayListEntry copy;
  DeepCopyTo(from, copy);
  return copy;
}
