// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraAdditiveFOV.hpp"

SLdrCameraAdditiveFOV::SLdrCameraAdditiveFOV()
: mAdditiveFOV(0.0f)
, xc_(0.2f)
, x10_(0.2f)
, x14_(-1.0f)
, x18_(false) {}

SLdrCameraAdditiveFOV::~SLdrCameraAdditiveFOV() {}

void SLdrCameraAdditiveFOV::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraAdditiveFOV::Load(SLdrCameraAdditiveFOV& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x767d3fcb:
      to.mAdditiveFOV = in.ReadReal32();
      break;
    case 0xce527d7b:
      to.xc_ = in.ReadReal32();
      break;
    case 0xdbefbaac:
      to.x10_ = in.ReadReal32();
      break;
    case 0x6b7a4c93:
      to.x14_ = in.ReadReal32();
      break;
    case 0x22509b40:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraAdditiveFOV::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraAdditiveFOV::DeepCopyTo(const SLdrCameraAdditiveFOV& from, SLdrCameraAdditiveFOV& to) {
  to.mAdditiveFOV = from.mAdditiveFOV;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
}

SLdrCameraAdditiveFOV SLdrCameraAdditiveFOV::MakeCopy(const SLdrCameraAdditiveFOV& from) {
  SLdrCameraAdditiveFOV copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraAdditiveFOV);
