// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModelFlags.hpp"

SLdrRenderVertexAnimatedModelFlags::SLdrRenderVertexAnimatedModelFlags()
: x0_(false)
, x1_(true)
, x2_(false) {}

SLdrRenderVertexAnimatedModelFlags::~SLdrRenderVertexAnimatedModelFlags() {}

void SLdrRenderVertexAnimatedModelFlags::Load(SLdrRenderVertexAnimatedModelFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xafdadc12:
      to.x0_ = in.ReadBool();
      break;
    case 0xd77c56f3:
      to.x1_ = in.ReadBool();
      break;
    case 0x84d4e2f4:
      to.x2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderVertexAnimatedModelFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderVertexAnimatedModelFlags::DeepCopyTo(const SLdrRenderVertexAnimatedModelFlags& from, SLdrRenderVertexAnimatedModelFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
}

SLdrRenderVertexAnimatedModelFlags SLdrRenderVertexAnimatedModelFlags::MakeCopy(const SLdrRenderVertexAnimatedModelFlags& from) {
  SLdrRenderVertexAnimatedModelFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
