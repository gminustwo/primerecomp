// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSurfacePositionBehaviorData.hpp"

SLdrSurfacePositionBehaviorData::SLdrSurfacePositionBehaviorData()
: mLookAtType(ELdrLookAtType(0))
, mUseTargetSpace(false) {}

SLdrSurfacePositionBehaviorData::~SLdrSurfacePositionBehaviorData() {}

ETypedefInterfaceType SLdrSurfacePositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe0368b3f); }

void SLdrSurfacePositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSurfacePositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrSurfacePositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrSurfacePositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSurfacePositionBehaviorData::Load(SLdrSurfacePositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2dd04e2f:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0xf678b67d:
      to.mOffsetX.AssignFromStream(in, context.GetArena());
      break;
    case 0xe3921435:
      to.mOffsetY.AssignFromStream(in, context.GetArena());
      break;
    case 0x9dbb1bc6:
      to.mOffsetZ.AssignFromStream(in, context.GetArena());
      break;
    case 0xe8e84036:
      to.mSurfaceOffsetX.AssignFromStream(in, context.GetArena());
      break;
    case 0x65f7150d:
      to.mSurfaceOffsetY.AssignFromStream(in, context.GetArena());
      break;
    case 0xa939c212:
      to.mLookAtType = LdrToEnum_LookAtType(in);
      break;
    case 0x599e30ca:
      to.mUseTargetSpace = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSurfacePositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2dd04e2f:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0xf678b67d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe3921435:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x9dbb1bc6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe8e84036:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x65f7150d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSurfacePositionBehaviorData::DeepCopyTo(const SLdrSurfacePositionBehaviorData& from, SLdrSurfacePositionBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mOffsetX = from.mOffsetX;
  to.mOffsetY = from.mOffsetY;
  to.mOffsetZ = from.mOffsetZ;
  to.mSurfaceOffsetX = from.mSurfaceOffsetX;
  to.mSurfaceOffsetY = from.mSurfaceOffsetY;
  to.mLookAtType = from.mLookAtType;
  to.mUseTargetSpace = from.mUseTargetSpace;
}

SLdrSurfacePositionBehaviorData SLdrSurfacePositionBehaviorData::MakeCopy(const SLdrSurfacePositionBehaviorData& from) {
  SLdrSurfacePositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSurfacePositionBehaviorData);
