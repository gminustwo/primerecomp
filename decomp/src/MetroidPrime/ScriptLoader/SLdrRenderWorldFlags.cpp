// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderWorldFlags.hpp"

SLdrRenderWorldFlags::SLdrRenderWorldFlags()
: x0_(false)
, x1_(true)
, x2_(true)
, x3_(false) {}

SLdrRenderWorldFlags::~SLdrRenderWorldFlags() {}

void SLdrRenderWorldFlags::Load(SLdrRenderWorldFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xedb6d296:
      to.x0_ = in.ReadBool();
      break;
    case 0x7602a14a:
      to.x1_ = in.ReadBool();
      break;
    case 0xd8295b8b:
      to.x2_ = in.ReadBool();
      break;
    case 0x2c7c2119:
      to.x3_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderWorldFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderWorldFlags::DeepCopyTo(const SLdrRenderWorldFlags& from, SLdrRenderWorldFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
}

SLdrRenderWorldFlags SLdrRenderWorldFlags::MakeCopy(const SLdrRenderWorldFlags& from) {
  SLdrRenderWorldFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
