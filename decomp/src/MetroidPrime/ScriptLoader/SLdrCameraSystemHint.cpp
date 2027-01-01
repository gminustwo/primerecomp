// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraSystemHint.hpp"

SLdrCameraSystemHint::SLdrCameraSystemHint()
: xc_(CObjectId::Invalid())
, x1c_(false) {}

SLdrCameraSystemHint::~SLdrCameraSystemHint() {}

void SLdrCameraSystemHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraSystemHint::Load(SLdrCameraSystemHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0c6ce958:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0x28f22dbd:
      to.xc_ = CObjectId(in);
      break;
    case 0xd0e3e9ce:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraSystemHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0c6ce958:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraSystemHint::DeepCopyTo(const SLdrCameraSystemHint& from, SLdrCameraSystemHint& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  to.xc_ = from.xc_;
  to.x1c_ = from.x1c_;
}

SLdrCameraSystemHint SLdrCameraSystemHint::MakeCopy(const SLdrCameraSystemHint& from) {
  SLdrCameraSystemHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraSystemHint);
