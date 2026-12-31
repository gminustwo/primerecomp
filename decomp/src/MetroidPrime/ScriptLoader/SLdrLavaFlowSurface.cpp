// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLavaFlowSurface.hpp"

SLdrLavaFlowSurface::SLdrLavaFlowSurface()
: x8_(CObjectId::Invalid())
, x18_(CObjectId::Invalid())
, x28_(CObjectId::Invalid())
, x38_(CObjectId::Invalid())
, xb8_(CObjectId::Invalid())
, xc8_(1.0f)
, xcc_(1.0f)
, xd0_(1.0f)
, xd4_(0.25f)
, xd8_(1.0f)
, xdc_(0.7f) {}

SLdrLavaFlowSurface::~SLdrLavaFlowSurface() {}

void SLdrLavaFlowSurface::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLavaFlowSurface::Load(SLdrLavaFlowSurface& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbaf9b179:
      to.x8_ = CObjectId(in);
      break;
    case 0x828db308:
      to.x18_ = CObjectId(in);
      break;
    case 0x64f0afd6:
      to.x28_ = CObjectId(in);
      break;
    case 0xa22833fe:
      to.x38_ = CObjectId(in);
      break;
    case 0x89468fda:
      to.x48_.AssignFromStream(in, context.GetArena());
      break;
    case 0xcc12b0e3:
      to.x80_.AssignFromStream(in, context.GetArena());
      break;
    case 0xa265c2e7:
      to.xb8_ = CObjectId(in);
      break;
    case 0x26871e18:
      to.xc8_ = in.ReadReal32();
      break;
    case 0xb4fc4dfd:
      to.xcc_ = in.ReadReal32();
      break;
    case 0x3d3a913b:
      to.xd0_ = in.ReadReal32();
      break;
    case 0x65475d61:
      to.xd4_ = in.ReadReal32();
      break;
    case 0x3bb2ecb6:
      to.xd8_ = in.ReadReal32();
      break;
    case 0x0f55ea38:
      to.xdc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLavaFlowSurface::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x89468fda:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xcc12b0e3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLavaFlowSurface::DeepCopyTo(const SLdrLavaFlowSurface& from, SLdrLavaFlowSurface& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  to.x38_ = from.x38_;
  to.x48_ = from.x48_;
  to.x80_ = from.x80_;
  to.xb8_ = from.xb8_;
  to.xc8_ = from.xc8_;
  to.xcc_ = from.xcc_;
  to.xd0_ = from.xd0_;
  to.xd4_ = from.xd4_;
  to.xd8_ = from.xd8_;
  to.xdc_ = from.xdc_;
}

SLdrLavaFlowSurface SLdrLavaFlowSurface::MakeCopy(const SLdrLavaFlowSurface& from) {
  SLdrLavaFlowSurface copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLavaFlowSurface);
