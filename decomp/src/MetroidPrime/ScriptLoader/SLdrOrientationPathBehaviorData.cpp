// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOrientationPathBehaviorData.hpp"

SLdrOrientationPathBehaviorData::SLdrOrientationPathBehaviorData()
: mPathPositionMethod(ELdrPathPositionMethod(0))
, mUseSplineTime(true)
, mCutWhenFinished(false)
, mUseWaypointTransforms(false) {}

SLdrOrientationPathBehaviorData::~SLdrOrientationPathBehaviorData() {}

ETypedefInterfaceType SLdrOrientationPathBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x44a7d1aa); }

void SLdrOrientationPathBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrOrientationPathBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrOrientationPathBehaviorData > copy = rstl::make_ncrc_ptr< SLdrOrientationPathBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrOrientationPathBehaviorData::Load(SLdrOrientationPathBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3ba44e4e:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x8c8e4834:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x20ed0e24:
      SLdrPathOffset::Load(to.mPathOffset, in, context);
      break;
    case 0x0153ae16:
      to.mPathPositionMethod = LdrToEnum_PathPositionMethod(in);
      break;
    case 0xb4923f89:
      to.mUseSplineTime = in.ReadBool();
      break;
    case 0xfe005282:
      to.mCutWhenFinished = in.ReadBool();
      break;
    case 0x20f65bcc:
      to.mUseWaypointTransforms = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOrientationPathBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3ba44e4e:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x8c8e4834:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x20ed0e24:
      size += SLdrPathOffset::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrOrientationPathBehaviorData::DeepCopyTo(const SLdrOrientationPathBehaviorData& from, SLdrOrientationPathBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mSpline = from.mSpline;
  SLdrPathOffset::DeepCopyTo(from.mPathOffset, to.mPathOffset);
  to.mPathPositionMethod = from.mPathPositionMethod;
  to.mUseSplineTime = from.mUseSplineTime;
  to.mCutWhenFinished = from.mCutWhenFinished;
  to.mUseWaypointTransforms = from.mUseWaypointTransforms;
}

SLdrOrientationPathBehaviorData SLdrOrientationPathBehaviorData::MakeCopy(const SLdrOrientationPathBehaviorData& from) {
  SLdrOrientationPathBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrOrientationPathBehaviorData);
