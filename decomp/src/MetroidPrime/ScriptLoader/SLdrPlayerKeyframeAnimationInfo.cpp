// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerKeyframeAnimationInfo.hpp"

SLdrPlayerKeyframeAnimationInfo::SLdrPlayerKeyframeAnimationInfo()
: x0_(CObjectId::Invalid())
, x10_(rstl::string_l(""))
, x28_(0)
, x2c_(1.0f)
, x30_(false)
, x31_(false)
, x32_(false) {}

SLdrPlayerKeyframeAnimationInfo::~SLdrPlayerKeyframeAnimationInfo() {}

void SLdrPlayerKeyframeAnimationInfo::Load(SLdrPlayerKeyframeAnimationInfo& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe1a409a9:
      to.x0_ = CObjectId(in);
      break;
    case 0x3ba6420f:
      to.x10_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x42f19a29:
      to.x28_ = in.ReadUint32();
      break;
    case 0xad6ce67f:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x9d2e3236:
      to.x30_ = in.ReadBool();
      break;
    case 0x9c8c32f1:
      to.x31_ = in.ReadBool();
      break;
    case 0xa5d0d2ac:
      to.x32_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(const SLdrPlayerKeyframeAnimationInfo& from, SLdrPlayerKeyframeAnimationInfo& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x31_ = from.x31_;
  to.x32_ = from.x32_;
}

SLdrPlayerKeyframeAnimationInfo SLdrPlayerKeyframeAnimationInfo::MakeCopy(const SLdrPlayerKeyframeAnimationInfo& from) {
  SLdrPlayerKeyframeAnimationInfo copy;
  DeepCopyTo(from, copy);
  return copy;
}
