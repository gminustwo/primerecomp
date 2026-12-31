// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionParameters.hpp"

SLdrPathFindRegionParameters::SLdrPathFindRegionParameters()
: x1c_(5.0f)
, x20_(0.6f)
, x24_(0.8f)
, x28_(2.0f)
, x2c_(2.0f)
, x30_(8.0f)
, x34_(1.0f)
, x38_(3.5f)
, x3c_(-3.5f)
, x40_(5.0f)
, mPathFindBuilderType(ELdrPathFindBuilderType(0))
, x48_(1e+02f)
, x4c_(1e+01f) {}

SLdrPathFindRegionParameters::~SLdrPathFindRegionParameters() {}

void SLdrPathFindRegionParameters::Load(SLdrPathFindRegionParameters& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5c194568:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0x827bc89a:
      SLdrPathFindCreatureFilterFlags::Load(to.mPathFindCreatureFilterFlags, in, context);
      break;
    case 0xa25b2422:
      SLdrPathFindObstructionFlags::Load(to.x11_, in, context);
      break;
    case 0x46072be3:
      SLdrPathFindObstructionFlags::Load(to.x16_, in, context);
      break;
    case 0x404901b7:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xc142c64d:
      to.x20_ = in.ReadReal32();
      break;
    case 0x76ccd006:
      to.x24_ = in.ReadReal32();
      break;
    case 0x76042091:
      to.x28_ = in.ReadReal32();
      break;
    case 0xd592673f:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x51b8e0cf:
      to.x30_ = in.ReadReal32();
      break;
    case 0xea1aa8c4:
      to.x34_ = in.ReadReal32();
      break;
    case 0xbc064bc2:
      to.x38_ = in.ReadReal32();
      break;
    case 0xb4bc62b9:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x4da1da21:
      to.x40_ = in.ReadReal32();
      break;
    case 0xab2de121:
      to.mPathFindBuilderType = LdrToEnum_PathFindBuilderType(in);
      break;
    case 0x016a8706:
      to.x48_ = in.ReadReal32();
      break;
    case 0x4cdc3454:
      to.x4c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathFindRegionParameters::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5c194568:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x827bc89a:
      size += SLdrPathFindCreatureFilterFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0xa25b2422:
      size += SLdrPathFindObstructionFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x46072be3:
      size += SLdrPathFindObstructionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathFindRegionParameters::DeepCopyTo(const SLdrPathFindRegionParameters& from, SLdrPathFindRegionParameters& to) {
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  SLdrPathFindCreatureFilterFlags::DeepCopyTo(from.mPathFindCreatureFilterFlags, to.mPathFindCreatureFilterFlags);
  SLdrPathFindObstructionFlags::DeepCopyTo(from.x11_, to.x11_);
  SLdrPathFindObstructionFlags::DeepCopyTo(from.x16_, to.x16_);
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.mPathFindBuilderType = from.mPathFindBuilderType;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
}

SLdrPathFindRegionParameters SLdrPathFindRegionParameters::MakeCopy(const SLdrPathFindRegionParameters& from) {
  SLdrPathFindRegionParameters copy;
  DeepCopyTo(from, copy);
  return copy;
}
