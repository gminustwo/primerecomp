// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraControlReference.hpp"

SLdrCameraControlReference::SLdrCameraControlReference()
: x0_(0.0f)
, x4_(false)
, x5_(false) {}

SLdrCameraControlReference::~SLdrCameraControlReference() {}

void SLdrCameraControlReference::Load(SLdrCameraControlReference& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8efd95fb:
      to.x0_ = in.ReadReal32();
      break;
    case 0xf6ee4303:
      to.x4_ = in.ReadBool();
      break;
    case 0x89fbccb3:
      to.x5_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraControlReference::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraControlReference::DeepCopyTo(const SLdrCameraControlReference& from, SLdrCameraControlReference& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
}

SLdrCameraControlReference SLdrCameraControlReference::MakeCopy(const SLdrCameraControlReference& from) {
  SLdrCameraControlReference copy;
  DeepCopyTo(from, copy);
  return copy;
}
