// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGrappleInfo_MP1Typedef.hpp"

SLdrGrappleInfo_MP1Typedef::SLdrGrappleInfo_MP1Typedef()
: x0_(1e+01f)
, x4_(1e+01f)
, x8_(1.0f)
, xc_(1.0f)
, x10_(1.0f)
, x14_(1.0f)
, x18_(1.0f)
, x1c_(45.0f)
, x20_(9e+01f)
, x24_(0.0f)
, x28_(0.0f)
, x2c_(true)
, mLockSwingTurn(false) {}

SLdrGrappleInfo_MP1Typedef::~SLdrGrappleInfo_MP1Typedef() {}

void SLdrGrappleInfo_MP1Typedef::Load(SLdrGrappleInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3669b432:
      to.x0_ = in.ReadReal32();
      break;
    case 0x0c2431f5:
      to.x4_ = in.ReadReal32();
      break;
    case 0x92028b32:
      to.x8_ = in.ReadReal32();
      break;
    case 0xf708963d:
      to.xc_ = in.ReadReal32();
      break;
    case 0x0719c983:
      to.x10_ = in.ReadReal32();
      break;
    case 0xe21cf35b:
      to.x14_ = in.ReadReal32();
      break;
    case 0xe5ccd11a:
      to.x18_ = in.ReadReal32();
      break;
    case 0xeff50377:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x725af2f3:
      to.x20_ = in.ReadReal32();
      break;
    case 0x8fb3323b:
      to.x24_ = in.ReadReal32();
      break;
    case 0x065a10f5:
      to.x28_ = in.ReadReal32();
      break;
    case 0x9dea1961:
      to.x2c_ = in.ReadBool();
      break;
    case 0xc1d3e28d:
      to.mLockSwingTurn = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGrappleInfo_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGrappleInfo_MP1Typedef::DeepCopyTo(const SLdrGrappleInfo_MP1Typedef& from, SLdrGrappleInfo_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.mLockSwingTurn = from.mLockSwingTurn;
}

SLdrGrappleInfo_MP1Typedef SLdrGrappleInfo_MP1Typedef::MakeCopy(const SLdrGrappleInfo_MP1Typedef& from) {
  SLdrGrappleInfo_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
