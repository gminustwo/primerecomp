// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorKeyframeAnimationInfo.hpp"

SLdrActorKeyframeAnimationInfo::SLdrActorKeyframeAnimationInfo()
: x0_(rstl::string_l(""))
, x88_(0)
, x8c_(1.0f)
, x90_(0)
, x94_(0)
, x98_(false)
, x99_(false)
, x9a_(false)
, x9b_(false)
, x9c_(false)
, x9d_(false)
, x9e_(false)
, x9f_(false)
, xa0_(false)
, xa1_(false) {}

SLdrActorKeyframeAnimationInfo::~SLdrActorKeyframeAnimationInfo() {}

void SLdrActorKeyframeAnimationInfo::Load(SLdrActorKeyframeAnimationInfo& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf66b7bec:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7a00e029:
      to.x18_.AssignFromStream(in, context.GetArena());
      break;
    case 0xbe6bffbe:
      to.x50_.AssignFromStream(in, context.GetArena());
      break;
    case 0x2d308f36:
      to.x88_ = in.ReadUint32();
      break;
    case 0x3ed58a63:
      to.x8c_ = in.ReadReal32();
      break;
    case 0x421bdfdd:
      to.x90_ = in.ReadUint32();
      break;
    case 0xdc338ba0:
      to.x94_ = in.ReadUint32();
      break;
    case 0x6a372cc2:
      to.x98_ = in.ReadBool();
      break;
    case 0x7bd79555:
      to.x99_ = in.ReadBool();
      break;
    case 0xae588c22:
      to.x9a_ = in.ReadBool();
      break;
    case 0xac2c4d26:
      to.x9b_ = in.ReadBool();
      break;
    case 0xe5d4d058:
      to.x9c_ = in.ReadBool();
      break;
    case 0xb5c91df2:
      to.x9d_ = in.ReadBool();
      break;
    case 0x9ad8fb1e:
      to.x9e_ = in.ReadBool();
      break;
    case 0x69b4a262:
      to.x9f_ = in.ReadBool();
      break;
    case 0xfa678b71:
      to.xa0_ = in.ReadBool();
      break;
    case 0xb90962c1:
      to.xa1_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorKeyframeAnimationInfo::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7a00e029:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xbe6bffbe:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrActorKeyframeAnimationInfo::DeepCopyTo(const SLdrActorKeyframeAnimationInfo& from, SLdrActorKeyframeAnimationInfo& to) {
  to.x0_ = from.x0_;
  to.x18_ = from.x18_;
  to.x50_ = from.x50_;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.x98_ = from.x98_;
  to.x99_ = from.x99_;
  to.x9a_ = from.x9a_;
  to.x9b_ = from.x9b_;
  to.x9c_ = from.x9c_;
  to.x9d_ = from.x9d_;
  to.x9e_ = from.x9e_;
  to.x9f_ = from.x9f_;
  to.xa0_ = from.xa0_;
  to.xa1_ = from.xa1_;
}

SLdrActorKeyframeAnimationInfo SLdrActorKeyframeAnimationInfo::MakeCopy(const SLdrActorKeyframeAnimationInfo& from) {
  SLdrActorKeyframeAnimationInfo copy;
  DeepCopyTo(from, copy);
  return copy;
}
