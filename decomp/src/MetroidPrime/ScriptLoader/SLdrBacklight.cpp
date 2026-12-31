// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBacklight.hpp"

SLdrBacklight::SLdrBacklight()
: xc_(1.0f)
, x10_(1.0f)
, x14_(1.0f)
, x18_(1.0f)
, x1c_(false) {}

SLdrBacklight::~SLdrBacklight() {}

void SLdrBacklight::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBacklight::Load(SLdrBacklight& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2833c9d2:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0x15245fd2:
      to.xc_ = in.ReadReal32();
      break;
    case 0x4c97e999:
      to.x10_ = in.ReadReal32();
      break;
    case 0x059e985d:
      to.x14_ = in.ReadReal32();
      break;
    case 0xaa1a5fd9:
      to.x18_ = in.ReadReal32();
      break;
    case 0xea3e22c0:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBacklight::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2833c9d2:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBacklight::DeepCopyTo(const SLdrBacklight& from, SLdrBacklight& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrBacklight SLdrBacklight::MakeCopy(const SLdrBacklight& from) {
  SLdrBacklight copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBacklight);
