// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCinematicCameraShot.hpp"

SLdrCinematicCameraShot::SLdrCinematicCameraShot()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid())
, x10_(false)
, x11_(false)
, x12_(true)
, x13_(false)
, x14_(false) {}

SLdrCinematicCameraShot::~SLdrCinematicCameraShot() {}

void SLdrCinematicCameraShot::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCinematicCameraShot::Load(SLdrCinematicCameraShot& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1003e895:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x325388fc:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0x2e79e0e2:
      to.x10_ = in.ReadBool();
      break;
    case 0x429a44a1:
      to.x11_ = in.ReadBool();
      break;
    case 0xe9cc23fa:
      to.x12_ = in.ReadBool();
      break;
    case 0x1e737f6e:
      to.x13_ = in.ReadBool();
      break;
    case 0x05cca60b:
      to.x14_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCinematicCameraShot::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCinematicCameraShot::DeepCopyTo(const SLdrCinematicCameraShot& from, SLdrCinematicCameraShot& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
  to.x12_ = from.x12_;
  to.x13_ = from.x13_;
  to.x14_ = from.x14_;
}

SLdrCinematicCameraShot SLdrCinematicCameraShot::MakeCopy(const SLdrCinematicCameraShot& from) {
  SLdrCinematicCameraShot copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCinematicCameraShot);
