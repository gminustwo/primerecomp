// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionLinkedWanderPoint.hpp"

SLdrAIPostScoringCriterionLinkedWanderPoint::SLdrAIPostScoringCriterionLinkedWanderPoint()
: mScore(1e+01f)
, mEnabled(true) {}

SLdrAIPostScoringCriterionLinkedWanderPoint::~SLdrAIPostScoringCriterionLinkedWanderPoint() {}

ETypedefInterfaceType SLdrAIPostScoringCriterionLinkedWanderPoint::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x112c2a70); }

void SLdrAIPostScoringCriterionLinkedWanderPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAIPostScoringCriterionLinkedWanderPoint::Clone() const {
  rstl::ncrc_ptr< SLdrAIPostScoringCriterionLinkedWanderPoint > copy = rstl::make_ncrc_ptr< SLdrAIPostScoringCriterionLinkedWanderPoint >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAIPostScoringCriterionLinkedWanderPoint::Load(SLdrAIPostScoringCriterionLinkedWanderPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e4f5ad4:
      to.mScore = in.ReadReal32();
      break;
    case 0x98199e49:
      to.mEnabled = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAIPostScoringCriterionLinkedWanderPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAIPostScoringCriterionLinkedWanderPoint::DeepCopyTo(const SLdrAIPostScoringCriterionLinkedWanderPoint& from, SLdrAIPostScoringCriterionLinkedWanderPoint& to) {
  to.mScore = from.mScore;
  to.mEnabled = from.mEnabled;
}

SLdrAIPostScoringCriterionLinkedWanderPoint SLdrAIPostScoringCriterionLinkedWanderPoint::MakeCopy(const SLdrAIPostScoringCriterionLinkedWanderPoint& from) {
  SLdrAIPostScoringCriterionLinkedWanderPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAIPostScoringCriterionLinkedWanderPoint);
