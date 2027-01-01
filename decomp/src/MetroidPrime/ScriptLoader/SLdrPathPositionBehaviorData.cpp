// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathPositionBehaviorData.hpp"

SLdrPathPositionBehaviorData::SLdrPathPositionBehaviorData()
: mPathPositionMethod(ELdrPathPositionMethod(0))
, mUseSplineTime(true)
, mCutWhenFinished(false)
, mScaleOffsetByDistance(false) {}

SLdrPathPositionBehaviorData::~SLdrPathPositionBehaviorData() {}

ETypedefInterfaceType SLdrPathPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd9286fe9); }

void SLdrPathPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPathPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrPathPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrPathPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPathPositionBehaviorData::Load(SLdrPathPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x955695c9:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x29d290fe:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xdf66d88c:
      SLdrPathOffset::Load(to.mPathOffset, in, context);
      break;
    case 0x1ee34d65:
      to.mDistanceSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x08307a51:
      to.mPathPositionMethod = LdrToEnum_PathPositionMethod(in);
      break;
    case 0xf312e993:
      to.mUseSplineTime = in.ReadBool();
      break;
    case 0xd7c37ea8:
      to.mCutWhenFinished = in.ReadBool();
      break;
    case 0xfb532eab:
      to.mScaleOffsetByDistance = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x955695c9:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x29d290fe:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xdf66d88c:
      size += SLdrPathOffset::CalculateAllocatedMemorySize(in);
      break;
    case 0x1ee34d65:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathPositionBehaviorData::DeepCopyTo(const SLdrPathPositionBehaviorData& from, SLdrPathPositionBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mSpline = from.mSpline;
  SLdrPathOffset::DeepCopyTo(from.mPathOffset, to.mPathOffset);
  to.mDistanceSpline = from.mDistanceSpline;
  to.mPathPositionMethod = from.mPathPositionMethod;
  to.mUseSplineTime = from.mUseSplineTime;
  to.mCutWhenFinished = from.mCutWhenFinished;
  to.mScaleOffsetByDistance = from.mScaleOffsetByDistance;
}

SLdrPathPositionBehaviorData SLdrPathPositionBehaviorData::MakeCopy(const SLdrPathPositionBehaviorData& from) {
  SLdrPathPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPathPositionBehaviorData);
