// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelFlags.hpp"

SLdrRenderAnimatedModelFlags::SLdrRenderAnimatedModelFlags()
: x0_(false)
, x1_(true)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false) {}

SLdrRenderAnimatedModelFlags::~SLdrRenderAnimatedModelFlags() {}

void SLdrRenderAnimatedModelFlags::Load(SLdrRenderAnimatedModelFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb8587959:
      to.x0_ = in.ReadBool();
      break;
    case 0x8257a917:
      to.x1_ = in.ReadBool();
      break;
    case 0xd5493b3b:
      to.x2_ = in.ReadBool();
      break;
    case 0xd8c5255b:
      to.x3_ = in.ReadBool();
      break;
    case 0xe33d9d6b:
      to.x4_ = in.ReadBool();
      break;
    case 0x40fd8b4c:
      to.x5_ = in.ReadBool();
      break;
    case 0x02ccc142:
      to.x6_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderAnimatedModelFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderAnimatedModelFlags::DeepCopyTo(const SLdrRenderAnimatedModelFlags& from, SLdrRenderAnimatedModelFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
}

SLdrRenderAnimatedModelFlags SLdrRenderAnimatedModelFlags::MakeCopy(const SLdrRenderAnimatedModelFlags& from) {
  SLdrRenderAnimatedModelFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
