// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerKeyframe.hpp"

SLdrPlayerKeyframe::SLdrPlayerKeyframe()
: x200_(true)
, x201_(true)
, x202_(false)
, x203_(false)
, x204_(false) {}

SLdrPlayerKeyframe::~SLdrPlayerKeyframe() {}

void SLdrPlayerKeyframe::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerKeyframe::Load(SLdrPlayerKeyframe& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x521999c3:
      SLdrPlayerKeyframeAnimationInfo::Load(to.x8_, in, context);
      break;
    case 0x03da1ac2:
      SLdrPlayerKeyframeAnimationInfo::Load(to.x40_, in, context);
      break;
    case 0xad78dd76:
      SLdrPlayerKeyframeAnimationInfo::Load(to.x78_, in, context);
      break;
    case 0x8f5f033a:
      SLdrPlayerKeyframeAnimationInfo::Load(to.xb0_, in, context);
      break;
    case 0xe24abd90:
      SLdrPlayerKeyframeAnimationInfo::Load(to.xe8_, in, context);
      break;
    case 0xbe259d7b:
      SLdrPlayerKeyframeAnimationInfo::Load(to.x120_, in, context);
      break;
    case 0xa2924a95:
      SLdrPlayerKeyframeAnimationInfo::Load(to.x158_, in, context);
      break;
    case 0x7cc000a3:
      SLdrPlayerKeyframeAnimationInfo::Load(to.x190_, in, context);
      break;
    case 0x6cec03c2:
      SLdrPlayerKeyframeAnimationInfo::Load(to.x1c8_, in, context);
      break;
    case 0x4f8a0870:
      to.x200_ = in.ReadBool();
      break;
    case 0x73255adf:
      to.x201_ = in.ReadBool();
      break;
    case 0xecc32e91:
      to.x202_ = in.ReadBool();
      break;
    case 0x2a791eb7:
      to.x203_ = in.ReadBool();
      break;
    case 0x2a23a734:
      to.x204_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerKeyframe::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x521999c3:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0x03da1ac2:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0xad78dd76:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0x8f5f033a:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0xe24abd90:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0xbe259d7b:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0xa2924a95:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0x7cc000a3:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0x6cec03c2:
      size += SLdrPlayerKeyframeAnimationInfo::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerKeyframe::DeepCopyTo(const SLdrPlayerKeyframe& from, SLdrPlayerKeyframe& to) {
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.x8_, to.x8_);
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.x40_, to.x40_);
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.x78_, to.x78_);
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.xb0_, to.xb0_);
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.xe8_, to.xe8_);
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.x120_, to.x120_);
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.x158_, to.x158_);
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.x190_, to.x190_);
  SLdrPlayerKeyframeAnimationInfo::DeepCopyTo(from.x1c8_, to.x1c8_);
  to.x200_ = from.x200_;
  to.x201_ = from.x201_;
  to.x202_ = from.x202_;
  to.x203_ = from.x203_;
  to.x204_ = from.x204_;
}

SLdrPlayerKeyframe SLdrPlayerKeyframe::MakeCopy(const SLdrPlayerKeyframe& from) {
  SLdrPlayerKeyframe copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerKeyframe);
