// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFreelookBehaviorData.hpp"

SLdrFreelookBehaviorData::SLdrFreelookBehaviorData()
: mDistance(-1.0f)
, mCanDeactivate(false)
, mIgnoreLastLookAt(false) {}

SLdrFreelookBehaviorData::~SLdrFreelookBehaviorData() {}

ETypedefInterfaceType SLdrFreelookBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9ab9ad47); }

void SLdrFreelookBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFreelookBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFreelookBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFreelookBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFreelookBehaviorData::Load(SLdrFreelookBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd79355ff:
      to.mYawSpeedSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xc22a7ad9:
      to.mPitchSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xddc6288c:
      to.mHeightSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x6f2d7df1:
      SLdrFreeLookDeactivateData::Load(to.mFreeLookDeactivateData, in, context);
      break;
    case 0x22c89235:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x685ef9a7:
      to.mDistance = in.ReadReal32();
      break;
    case 0xaa7b3af0:
      to.mCanDeactivate = in.ReadBool();
      break;
    case 0x3ee50ea6:
      to.mIgnoreLastLookAt = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFreelookBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd79355ff:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xc22a7ad9:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xddc6288c:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x6f2d7df1:
      size += SLdrFreeLookDeactivateData::CalculateAllocatedMemorySize(in);
      break;
    case 0x22c89235:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFreelookBehaviorData::DeepCopyTo(const SLdrFreelookBehaviorData& from, SLdrFreelookBehaviorData& to) {
  to.mYawSpeedSpline = from.mYawSpeedSpline;
  to.mPitchSpline = from.mPitchSpline;
  to.mHeightSpline = from.mHeightSpline;
  SLdrFreeLookDeactivateData::DeepCopyTo(from.mFreeLookDeactivateData, to.mFreeLookDeactivateData);
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mDistance = from.mDistance;
  to.mCanDeactivate = from.mCanDeactivate;
  to.mIgnoreLastLookAt = from.mIgnoreLastLookAt;
}

SLdrFreelookBehaviorData SLdrFreelookBehaviorData::MakeCopy(const SLdrFreelookBehaviorData& from) {
  SLdrFreelookBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFreelookBehaviorData);
