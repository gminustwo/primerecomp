// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionDistance.hpp"

SLdrTargetPriorityCriterionDistance::SLdrTargetPriorityCriterionDistance()
: mMaxDistance(7e+01f)
, mFromPlayer(false)
, mPreferFar(false) {}

SLdrTargetPriorityCriterionDistance::~SLdrTargetPriorityCriterionDistance() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionDistance::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2fb4702c); }

void SLdrTargetPriorityCriterionDistance::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionDistance::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionDistance > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionDistance >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionDistance::Load(SLdrTargetPriorityCriterionDistance& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd32641d6:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    case 0xc573ae9e:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0x7c7a1c18:
      to.mFromPlayer = in.ReadBool();
      break;
    case 0xffb85c6b:
      to.mPreferFar = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionDistance::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd32641d6:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionDistance::DeepCopyTo(const SLdrTargetPriorityCriterionDistance& from, SLdrTargetPriorityCriterionDistance& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
  to.mMaxDistance = from.mMaxDistance;
  to.mFromPlayer = from.mFromPlayer;
  to.mPreferFar = from.mPreferFar;
}

SLdrTargetPriorityCriterionDistance SLdrTargetPriorityCriterionDistance::MakeCopy(const SLdrTargetPriorityCriterionDistance& from) {
  SLdrTargetPriorityCriterionDistance copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionDistance);
