// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetWhiskersBehaviorData.hpp"

SLdrTargetWhiskersBehaviorData::SLdrTargetWhiskersBehaviorData()
: mMinLength(2e+01f)
, mFramesPerTurn(4.0f)
, mAngleBetweenWhiskers(1e+01f)
, mRadius(0.25f)
, mMaxLengthChange(0.5f) {}

SLdrTargetWhiskersBehaviorData::~SLdrTargetWhiskersBehaviorData() {}

ETypedefInterfaceType SLdrTargetWhiskersBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5ff8a028); }

void SLdrTargetWhiskersBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetWhiskersBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrTargetWhiskersBehaviorData > copy = rstl::make_ncrc_ptr< SLdrTargetWhiskersBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetWhiskersBehaviorData::Load(SLdrTargetWhiskersBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb9f87365:
      to.mMinLength = in.ReadReal32();
      break;
    case 0x6710e295:
      to.mFramesPerTurn = in.ReadReal32();
      break;
    case 0xc78e0ae8:
      to.mAngleBetweenWhiskers = in.ReadReal32();
      break;
    case 0xc0ebe27e:
      to.mRadius = in.ReadReal32();
      break;
    case 0x330a1271:
      to.mMaxLengthChange = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetWhiskersBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetWhiskersBehaviorData::DeepCopyTo(const SLdrTargetWhiskersBehaviorData& from, SLdrTargetWhiskersBehaviorData& to) {
  to.mMinLength = from.mMinLength;
  to.mFramesPerTurn = from.mFramesPerTurn;
  to.mAngleBetweenWhiskers = from.mAngleBetweenWhiskers;
  to.mRadius = from.mRadius;
  to.mMaxLengthChange = from.mMaxLengthChange;
}

SLdrTargetWhiskersBehaviorData SLdrTargetWhiskersBehaviorData::MakeCopy(const SLdrTargetWhiskersBehaviorData& from) {
  SLdrTargetWhiskersBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetWhiskersBehaviorData);
