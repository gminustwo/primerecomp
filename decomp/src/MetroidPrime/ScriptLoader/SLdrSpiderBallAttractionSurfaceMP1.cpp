// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpiderBallAttractionSurfaceMP1.hpp"

SLdrSpiderBallAttractionSurfaceMP1::SLdrSpiderBallAttractionSurfaceMP1()
: x8_(0.8f) {}

SLdrSpiderBallAttractionSurfaceMP1::~SLdrSpiderBallAttractionSurfaceMP1() {}

void SLdrSpiderBallAttractionSurfaceMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSpiderBallAttractionSurfaceMP1::Load(SLdrSpiderBallAttractionSurfaceMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7245413b:
      to.x8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpiderBallAttractionSurfaceMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSpiderBallAttractionSurfaceMP1::DeepCopyTo(const SLdrSpiderBallAttractionSurfaceMP1& from, SLdrSpiderBallAttractionSurfaceMP1& to) {
  to.x8_ = from.x8_;
}

SLdrSpiderBallAttractionSurfaceMP1 SLdrSpiderBallAttractionSurfaceMP1::MakeCopy(const SLdrSpiderBallAttractionSurfaceMP1& from) {
  SLdrSpiderBallAttractionSurfaceMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSpiderBallAttractionSurfaceMP1);
