// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScreenShot.hpp"

SLdrScreenShot::SLdrScreenShot()
: mScreenShotType(ELdrScreenShotType(0))
, xc_(16)
, x10_(9) {}

SLdrScreenShot::~SLdrScreenShot() {}

void SLdrScreenShot::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScreenShot::Load(SLdrScreenShot& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd0354689:
      to.mScreenShotType = LdrToEnum_ScreenShotType(in);
      break;
    case 0x1fcf265a:
      to.xc_ = in.ReadInt32();
      break;
    case 0x0eaf841e:
      to.x10_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScreenShot::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScreenShot::DeepCopyTo(const SLdrScreenShot& from, SLdrScreenShot& to) {
  to.mScreenShotType = from.mScreenShotType;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrScreenShot SLdrScreenShot::MakeCopy(const SLdrScreenShot& from) {
  SLdrScreenShot copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScreenShot);
