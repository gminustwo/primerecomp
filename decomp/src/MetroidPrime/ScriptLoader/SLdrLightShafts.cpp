// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightShafts.hpp"

SLdrLightShafts::SLdrLightShafts()
: x14_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x24_(CObjectId::Invalid())
, x34_(1.0f)
, x38_(4)
, x3c_(0.5f)
, x40_(0.95f) {}

SLdrLightShafts::~SLdrLightShafts() {}

void SLdrLightShafts::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLightShafts::Load(SLdrLightShafts& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1e06ae0e:
      SLdrLightShaftsCameraFollowParams::Load(to.mLightShaftsCameraFollowParams, in, context);
      break;
    case 0x727f471d:
      to.x14_ = CColor4f(in);
      break;
    case 0x5a5c6760:
      to.x24_ = CObjectId(in);
      break;
    case 0x71a54fec:
      to.x34_ = in.ReadReal32();
      break;
    case 0x62c6948a:
      to.x38_ = in.ReadInt32();
      break;
    case 0x9099f5b4:
      to.x3c_ = in.ReadReal32();
      break;
    case 0xbd5caccd:
      to.x40_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightShafts::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1e06ae0e:
      size += SLdrLightShaftsCameraFollowParams::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLightShafts::DeepCopyTo(const SLdrLightShafts& from, SLdrLightShafts& to) {
  SLdrLightShaftsCameraFollowParams::DeepCopyTo(from.mLightShaftsCameraFollowParams, to.mLightShaftsCameraFollowParams);
  to.x14_ = from.x14_;
  to.x24_ = from.x24_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
}

SLdrLightShafts SLdrLightShafts::MakeCopy(const SLdrLightShafts& from) {
  SLdrLightShafts copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLightShafts);
