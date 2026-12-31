// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUVTransform.hpp"

SLdrUVTransform::SLdrUVTransform()
: x40_(0)
, x44_(0)
, x48_(false)
, x49_(false)
, x4a_(false) {}

SLdrUVTransform::~SLdrUVTransform() {}

void SLdrUVTransform::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrUVTransform::Load(SLdrUVTransform& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf2cf9ed7:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x711403ca:
      to.x40_ = in.ReadUint32();
      break;
    case 0x0e255e71:
      to.x44_ = in.ReadUint32();
      break;
    case 0xc809c7e7:
      to.x48_ = in.ReadBool();
      break;
    case 0xe5f35534:
      to.x49_ = in.ReadBool();
      break;
    case 0x1824cc0d:
      to.x4a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUVTransform::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf2cf9ed7:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrUVTransform::DeepCopyTo(const SLdrUVTransform& from, SLdrUVTransform& to) {
  to.mSpline = from.mSpline;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x49_ = from.x49_;
  to.x4a_ = from.x4a_;
}

SLdrUVTransform SLdrUVTransform::MakeCopy(const SLdrUVTransform& from) {
  SLdrUVTransform copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrUVTransform);
