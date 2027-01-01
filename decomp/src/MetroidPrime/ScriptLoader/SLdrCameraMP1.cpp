// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraMP1.hpp"

SLdrCameraMP1::SLdrCameraMP1()
: mShotDuration(1e+01f)
, mFov(6e+01f)
, mNearPlane(0.25f)
, mFarPlane(1.0f)
, x18_(false)
, x19_(false)
, x1a_(false)
, x1b_(false)
, x1c_(true)
, x1d_(false)
, x1e_(false)
, x1f_(true)
, x20_(false)
, x21_(false)
, x22_(false) {}

SLdrCameraMP1::~SLdrCameraMP1() {}

void SLdrCameraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraMP1::Load(SLdrCameraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9816156d:
      to.mShotDuration = in.ReadReal32();
      break;
    case 0x04f59b43:
      to.mFov = in.ReadReal32();
      break;
    case 0xf1ba26f3:
      to.mNearPlane = in.ReadReal32();
      break;
    case 0x99c50586:
      to.mFarPlane = in.ReadReal32();
      break;
    case 0xbcfffcf4:
      to.x18_ = in.ReadBool();
      break;
    case 0x3b1c9b51:
      to.x19_ = in.ReadBool();
      break;
    case 0xb4c86de2:
      to.x1a_ = in.ReadBool();
      break;
    case 0xbbce77d4:
      to.x1b_ = in.ReadBool();
      break;
    case 0x508c9ccb:
      to.x1c_ = in.ReadBool();
      break;
    case 0x12b8a086:
      to.x1d_ = in.ReadBool();
      break;
    case 0xdb0cb03e:
      to.x1e_ = in.ReadBool();
      break;
    case 0x0d3b7917:
      to.x1f_ = in.ReadBool();
      break;
    case 0x7aa7073d:
      to.x20_ = in.ReadBool();
      break;
    case 0x93c65427:
      to.x21_ = in.ReadBool();
      break;
    case 0xc703216a:
      to.x22_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraMP1::DeepCopyTo(const SLdrCameraMP1& from, SLdrCameraMP1& to) {
  to.mShotDuration = from.mShotDuration;
  to.mFov = from.mFov;
  to.mNearPlane = from.mNearPlane;
  to.mFarPlane = from.mFarPlane;
  to.x18_ = from.x18_;
  to.x19_ = from.x19_;
  to.x1a_ = from.x1a_;
  to.x1b_ = from.x1b_;
  to.x1c_ = from.x1c_;
  to.x1d_ = from.x1d_;
  to.x1e_ = from.x1e_;
  to.x1f_ = from.x1f_;
  to.x20_ = from.x20_;
  to.x21_ = from.x21_;
  to.x22_ = from.x22_;
}

SLdrCameraMP1 SLdrCameraMP1::MakeCopy(const SLdrCameraMP1& from) {
  SLdrCameraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraMP1);
