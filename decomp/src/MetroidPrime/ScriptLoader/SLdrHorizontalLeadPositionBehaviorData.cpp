// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHorizontalLeadPositionBehaviorData.hpp"

SLdrHorizontalLeadPositionBehaviorData::SLdrHorizontalLeadPositionBehaviorData()
: mNeutralPosition(0.5f)
, mNeutralAngle(6e+01f)
, mReturnToNeutral(false)
, mReturnOnlyOnGround(true) {}

SLdrHorizontalLeadPositionBehaviorData::~SLdrHorizontalLeadPositionBehaviorData() {}

ETypedefInterfaceType SLdrHorizontalLeadPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x52245677); }

void SLdrHorizontalLeadPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrHorizontalLeadPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrHorizontalLeadPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrHorizontalLeadPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrHorizontalLeadPositionBehaviorData::Load(SLdrHorizontalLeadPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x23b7cbe5:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xc990754b:
      to.mNeutralPosition = in.ReadReal32();
      break;
    case 0x7d59db41:
      to.mNeutralAngle = in.ReadReal32();
      break;
    case 0x7070c435:
      to.mReturnToNeutral = in.ReadBool();
      break;
    case 0x2683b8cf:
      to.mReturnOnlyOnGround = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHorizontalLeadPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x23b7cbe5:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrHorizontalLeadPositionBehaviorData::DeepCopyTo(const SLdrHorizontalLeadPositionBehaviorData& from, SLdrHorizontalLeadPositionBehaviorData& to) {
  to.mSpline = from.mSpline;
  to.mNeutralPosition = from.mNeutralPosition;
  to.mNeutralAngle = from.mNeutralAngle;
  to.mReturnToNeutral = from.mReturnToNeutral;
  to.mReturnOnlyOnGround = from.mReturnOnlyOnGround;
}

SLdrHorizontalLeadPositionBehaviorData SLdrHorizontalLeadPositionBehaviorData::MakeCopy(const SLdrHorizontalLeadPositionBehaviorData& from) {
  SLdrHorizontalLeadPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrHorizontalLeadPositionBehaviorData);
