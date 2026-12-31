// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraShakerData.hpp"

SLdrCameraShakerData::SLdrCameraShakerData()
: x178_(CObjectId::Invalid())
, x188_(5.0f)
, x18c_(1.0f)
, x190_(0) {}

SLdrCameraShakerData::~SLdrCameraShakerData() {}

void SLdrCameraShakerData::Load(SLdrCameraShakerData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb0509263:
      SLdrCameraShakerFlags::Load(to.mCameraShakerFlags, in, context);
      break;
    case 0xa5cc074f:
      SLdrCameraShakerEnvelope::Load(to.x10_, in, context);
      break;
    case 0xbed681b0:
      SLdrCameraShakerEnvelope::Load(to.x88_, in, context);
      break;
    case 0xd00004ed:
      SLdrCameraShakerEnvelope::Load(to.x100_, in, context);
      break;
    case 0xaf806c3a:
      to.x178_ = CObjectId(in);
      break;
    case 0x550fef0e:
      to.x188_ = in.ReadReal32();
      break;
    case 0x2c48deba:
      to.x18c_ = in.ReadReal32();
      break;
    case 0x1bac2dcb:
      to.x190_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraShakerData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb0509263:
      size += SLdrCameraShakerFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0xa5cc074f:
      size += SLdrCameraShakerEnvelope::CalculateAllocatedMemorySize(in);
      break;
    case 0xbed681b0:
      size += SLdrCameraShakerEnvelope::CalculateAllocatedMemorySize(in);
      break;
    case 0xd00004ed:
      size += SLdrCameraShakerEnvelope::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraShakerData::DeepCopyTo(const SLdrCameraShakerData& from, SLdrCameraShakerData& to) {
  SLdrCameraShakerFlags::DeepCopyTo(from.mCameraShakerFlags, to.mCameraShakerFlags);
  SLdrCameraShakerEnvelope::DeepCopyTo(from.x10_, to.x10_);
  SLdrCameraShakerEnvelope::DeepCopyTo(from.x88_, to.x88_);
  SLdrCameraShakerEnvelope::DeepCopyTo(from.x100_, to.x100_);
  to.x178_ = from.x178_;
  to.x188_ = from.x188_;
  to.x18c_ = from.x18c_;
  to.x190_ = from.x190_;
}

SLdrCameraShakerData SLdrCameraShakerData::MakeCopy(const SLdrCameraShakerData& from) {
  SLdrCameraShakerData copy;
  DeepCopyTo(from, copy);
  return copy;
}
