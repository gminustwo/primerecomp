// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVerticalLeadPositionBehaviorData.hpp"

SLdrVerticalLeadPositionBehaviorData::SLdrVerticalLeadPositionBehaviorData()
: mNeutralPosition(0.5f)
, mNeutralAngle(6e+01f)
, mFollowGround(true)
, mSkipLandingFrame(false)
, mFollowRise(true)
, mReturnToNeutral(false) {}

SLdrVerticalLeadPositionBehaviorData::~SLdrVerticalLeadPositionBehaviorData() {}

ETypedefInterfaceType SLdrVerticalLeadPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x26d83772); }

void SLdrVerticalLeadPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrVerticalLeadPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrVerticalLeadPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrVerticalLeadPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrVerticalLeadPositionBehaviorData::Load(SLdrVerticalLeadPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf63258ed:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x284033e7:
      to.mNeutralPosition = in.ReadReal32();
      break;
    case 0x1ae52c3e:
      to.mNeutralAngle = in.ReadReal32();
      break;
    case 0x3d1ce411:
      to.mFollowGround = in.ReadBool();
      break;
    case 0xf6acb621:
      to.mSkipLandingFrame = in.ReadBool();
      break;
    case 0x3f3a857b:
      to.mFollowRise = in.ReadBool();
      break;
    case 0x9fd2cd1c:
      to.mReturnToNeutral = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVerticalLeadPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf63258ed:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrVerticalLeadPositionBehaviorData::DeepCopyTo(const SLdrVerticalLeadPositionBehaviorData& from, SLdrVerticalLeadPositionBehaviorData& to) {
  to.mSpline = from.mSpline;
  to.mNeutralPosition = from.mNeutralPosition;
  to.mNeutralAngle = from.mNeutralAngle;
  to.mFollowGround = from.mFollowGround;
  to.mSkipLandingFrame = from.mSkipLandingFrame;
  to.mFollowRise = from.mFollowRise;
  to.mReturnToNeutral = from.mReturnToNeutral;
}

SLdrVerticalLeadPositionBehaviorData SLdrVerticalLeadPositionBehaviorData::MakeCopy(const SLdrVerticalLeadPositionBehaviorData& from) {
  SLdrVerticalLeadPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrVerticalLeadPositionBehaviorData);
