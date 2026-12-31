// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionDistanceToPoint.hpp"

SLdrAIPostScoringCriterionDistanceToPoint::SLdrAIPostScoringCriterionDistanceToPoint()
: mMaxScore(1e+01f)
, mMaxDistance(1e+02f) {}

SLdrAIPostScoringCriterionDistanceToPoint::~SLdrAIPostScoringCriterionDistanceToPoint() {}

ETypedefInterfaceType SLdrAIPostScoringCriterionDistanceToPoint::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8397dc23); }

void SLdrAIPostScoringCriterionDistanceToPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAIPostScoringCriterionDistanceToPoint::Clone() const {
  rstl::ncrc_ptr< SLdrAIPostScoringCriterionDistanceToPoint > copy = rstl::make_ncrc_ptr< SLdrAIPostScoringCriterionDistanceToPoint >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAIPostScoringCriterionDistanceToPoint::Load(SLdrAIPostScoringCriterionDistanceToPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x89ffb577:
      to.mMaxScore = in.ReadReal32();
      break;
    case 0x87b775d2:
      to.mMaxDistance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAIPostScoringCriterionDistanceToPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAIPostScoringCriterionDistanceToPoint::DeepCopyTo(const SLdrAIPostScoringCriterionDistanceToPoint& from, SLdrAIPostScoringCriterionDistanceToPoint& to) {
  to.mMaxScore = from.mMaxScore;
  to.mMaxDistance = from.mMaxDistance;
}

SLdrAIPostScoringCriterionDistanceToPoint SLdrAIPostScoringCriterionDistanceToPoint::MakeCopy(const SLdrAIPostScoringCriterionDistanceToPoint& from) {
  SLdrAIPostScoringCriterionDistanceToPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAIPostScoringCriterionDistanceToPoint);
