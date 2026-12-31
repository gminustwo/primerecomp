// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderTextureFlags.hpp"

SLdrRenderTextureFlags::SLdrRenderTextureFlags()
: x0_(false)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false) {}

SLdrRenderTextureFlags::~SLdrRenderTextureFlags() {}

void SLdrRenderTextureFlags::Load(SLdrRenderTextureFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2c5970fc:
      to.x0_ = in.ReadBool();
      break;
    case 0x9f74aa4c:
      to.x1_ = in.ReadBool();
      break;
    case 0x72eb9747:
      to.x2_ = in.ReadBool();
      break;
    case 0xea1a51ed:
      to.x3_ = in.ReadBool();
      break;
    case 0xcbca8b95:
      to.x4_ = in.ReadBool();
      break;
    case 0x20cabef1:
      to.x5_ = in.ReadBool();
      break;
    case 0x6ae04782:
      to.x6_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderTextureFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderTextureFlags::DeepCopyTo(const SLdrRenderTextureFlags& from, SLdrRenderTextureFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
}

SLdrRenderTextureFlags SLdrRenderTextureFlags::MakeCopy(const SLdrRenderTextureFlags& from) {
  SLdrRenderTextureFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
