// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModelFlags.hpp"

SLdrRenderStaticModelFlags::SLdrRenderStaticModelFlags()
: x0_(false)
, x1_(true)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false)
, x7_(false)
, x8_(true)
, x9_(false)
, xa_(false)
, xb_(false)
, xc_(false)
, xd_(false) {}

SLdrRenderStaticModelFlags::~SLdrRenderStaticModelFlags() {}

void SLdrRenderStaticModelFlags::Load(SLdrRenderStaticModelFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x077f0c20:
      to.x0_ = in.ReadBool();
      break;
    case 0x5002b79b:
      to.x1_ = in.ReadBool();
      break;
    case 0x890498cc:
      to.x2_ = in.ReadBool();
      break;
    case 0x8a444676:
      to.x3_ = in.ReadBool();
      break;
    case 0x4b3385b6:
      to.x4_ = in.ReadBool();
      break;
    case 0xdd8fa4f6:
      to.x5_ = in.ReadBool();
      break;
    case 0x4d9c1e45:
      to.x6_ = in.ReadBool();
      break;
    case 0x4fe27473:
      to.x7_ = in.ReadBool();
      break;
    case 0xeec3a00c:
      to.x8_ = in.ReadBool();
      break;
    case 0xc3d3f2ad:
      to.x9_ = in.ReadBool();
      break;
    case 0xc32d9a5e:
      to.xa_ = in.ReadBool();
      break;
    case 0xa8614f3f:
      to.xb_ = in.ReadBool();
      break;
    case 0xe8cd2add:
      to.xc_ = in.ReadBool();
      break;
    case 0xe8917bdf:
      to.xd_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderStaticModelFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderStaticModelFlags::DeepCopyTo(const SLdrRenderStaticModelFlags& from, SLdrRenderStaticModelFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
  to.xb_ = from.xb_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
}

SLdrRenderStaticModelFlags SLdrRenderStaticModelFlags::MakeCopy(const SLdrRenderStaticModelFlags& from) {
  SLdrRenderStaticModelFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
