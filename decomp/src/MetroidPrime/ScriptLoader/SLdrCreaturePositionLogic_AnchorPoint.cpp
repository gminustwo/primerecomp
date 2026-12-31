// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_AnchorPoint.hpp"

SLdrCreaturePositionLogic_AnchorPoint::SLdrCreaturePositionLogic_AnchorPoint()
: mLineOfSightOffset(CVector3f(0.0f, 2.0f, 0.0f))
, mMaxTimeWithoutLineOfSight(0.0f)
, mMoveWithAnchor(true) {}

SLdrCreaturePositionLogic_AnchorPoint::~SLdrCreaturePositionLogic_AnchorPoint() {}

ETypedefInterfaceType SLdrCreaturePositionLogic_AnchorPoint::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb9331e95); }

void SLdrCreaturePositionLogic_AnchorPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreaturePositionLogic_AnchorPoint::Clone() const {
  rstl::ncrc_ptr< SLdrCreaturePositionLogic_AnchorPoint > copy = rstl::make_ncrc_ptr< SLdrCreaturePositionLogic_AnchorPoint >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreaturePositionLogic_AnchorPoint::Load(SLdrCreaturePositionLogic_AnchorPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x91567948:
      SLdrCommonPositioningData::Load(to.mCommonPositioningData, in, context);
      break;
    case 0xbbced663:
      to.mLineOfSightOffset = CVector3f(in);
      break;
    case 0x2525283a:
      to.mMaxTimeWithoutLineOfSight = in.ReadReal32();
      break;
    case 0xe68de251:
      to.mMoveWithAnchor = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePositionLogic_AnchorPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x91567948:
      size += SLdrCommonPositioningData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreaturePositionLogic_AnchorPoint::DeepCopyTo(const SLdrCreaturePositionLogic_AnchorPoint& from, SLdrCreaturePositionLogic_AnchorPoint& to) {
  SLdrCommonPositioningData::DeepCopyTo(from.mCommonPositioningData, to.mCommonPositioningData);
  to.mLineOfSightOffset = from.mLineOfSightOffset;
  to.mMaxTimeWithoutLineOfSight = from.mMaxTimeWithoutLineOfSight;
  to.mMoveWithAnchor = from.mMoveWithAnchor;
}

SLdrCreaturePositionLogic_AnchorPoint SLdrCreaturePositionLogic_AnchorPoint::MakeCopy(const SLdrCreaturePositionLogic_AnchorPoint& from) {
  SLdrCreaturePositionLogic_AnchorPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreaturePositionLogic_AnchorPoint);
