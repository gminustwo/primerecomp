// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFrameGroundPositionBehaviorData.hpp"

SLdrFrameGroundPositionBehaviorData::SLdrFrameGroundPositionBehaviorData()
: mHeightAboveGround(5.0f)
, mDepthBelowGround(1.0f)
, mFrameGroundPathCompareObject(ELdrFrameGroundPathCompareObject(0))
, mIgnorePathLimits(false) {}

SLdrFrameGroundPositionBehaviorData::~SLdrFrameGroundPositionBehaviorData() {}

ETypedefInterfaceType SLdrFrameGroundPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xaf1299bd); }

void SLdrFrameGroundPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFrameGroundPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFrameGroundPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFrameGroundPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFrameGroundPositionBehaviorData::Load(SLdrFrameGroundPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3aa89b5c:
      to.mHeightAboveGround = in.ReadReal32();
      break;
    case 0xe0594533:
      to.mDepthBelowGround = in.ReadReal32();
      break;
    case 0x5c28c384:
      to.mFrameGroundPathCompareObject = LdrToEnum_FrameGroundPathCompareObject(in);
      break;
    case 0x438c3cb2:
      to.mIgnorePathLimits = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFrameGroundPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFrameGroundPositionBehaviorData::DeepCopyTo(const SLdrFrameGroundPositionBehaviorData& from, SLdrFrameGroundPositionBehaviorData& to) {
  to.mHeightAboveGround = from.mHeightAboveGround;
  to.mDepthBelowGround = from.mDepthBelowGround;
  to.mFrameGroundPathCompareObject = from.mFrameGroundPathCompareObject;
  to.mIgnorePathLimits = from.mIgnorePathLimits;
}

SLdrFrameGroundPositionBehaviorData SLdrFrameGroundPositionBehaviorData::MakeCopy(const SLdrFrameGroundPositionBehaviorData& from) {
  SLdrFrameGroundPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFrameGroundPositionBehaviorData);
