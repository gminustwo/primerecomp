// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContextInteraction.hpp"

SLdrContextInteraction::SLdrContextInteraction()
: x8_(rstl::string_l(""))
, xf8_(CObjectId::Invalid())
, x108_(CObjectId::Invalid())
, x118_(0)
, x11c_(5.0f)
, x120_(0)
, x124_(1.8e+02f)
, x128_(false)
, x129_(false)
, x12a_(false)
, x12b_(false)
, x12c_(false)
, x12d_(false) {}

SLdrContextInteraction::~SLdrContextInteraction() {}

void SLdrContextInteraction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrContextInteraction::Load(SLdrContextInteraction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdfe18900:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x34346ab9:
      SLdrContextInteractionAnimationData::Load(to.mContextInteractionAnimationData, in, context);
      break;
    case 0xb42a7a6c:
      to.xf8_ = CObjectId(in);
      break;
    case 0xc6ec6c49:
      to.x108_ = CObjectId(in);
      break;
    case 0xdd27db06:
      to.x118_ = in.ReadUint32();
      break;
    case 0xdb3b7cfe:
      to.x11c_ = in.ReadReal32();
      break;
    case 0x6dffe10e:
      to.x120_ = in.ReadUint32();
      break;
    case 0x7e7ccf19:
      to.x124_ = in.ReadReal32();
      break;
    case 0x63d62c9d:
      to.x128_ = in.ReadBool();
      break;
    case 0xece342c5:
      to.x129_ = in.ReadBool();
      break;
    case 0x72a7152c:
      to.x12a_ = in.ReadBool();
      break;
    case 0xb32881f4:
      to.x12b_ = in.ReadBool();
      break;
    case 0x6ff27df3:
      to.x12c_ = in.ReadBool();
      break;
    case 0xec53defa:
      to.x12d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContextInteraction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x34346ab9:
      size += SLdrContextInteractionAnimationData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrContextInteraction::DeepCopyTo(const SLdrContextInteraction& from, SLdrContextInteraction& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrContextInteractionAnimationData::DeepCopyTo(from.mContextInteractionAnimationData, to.mContextInteractionAnimationData);
  to.xf8_ = from.xf8_;
  to.x108_ = from.x108_;
  to.x118_ = from.x118_;
  to.x11c_ = from.x11c_;
  to.x120_ = from.x120_;
  to.x124_ = from.x124_;
  to.x128_ = from.x128_;
  to.x129_ = from.x129_;
  to.x12a_ = from.x12a_;
  to.x12b_ = from.x12b_;
  to.x12c_ = from.x12c_;
  to.x12d_ = from.x12d_;
}

SLdrContextInteraction SLdrContextInteraction::MakeCopy(const SLdrContextInteraction& from) {
  SLdrContextInteraction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrContextInteraction);
