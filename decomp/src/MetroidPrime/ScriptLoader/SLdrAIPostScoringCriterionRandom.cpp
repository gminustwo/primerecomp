// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionRandom.hpp"

SLdrAIPostScoringCriterionRandom::SLdrAIPostScoringCriterionRandom()
: mMaxScore(32.0f)
, mEnabled(true) {}

SLdrAIPostScoringCriterionRandom::~SLdrAIPostScoringCriterionRandom() {}

ETypedefInterfaceType SLdrAIPostScoringCriterionRandom::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9380ed3b); }

void SLdrAIPostScoringCriterionRandom::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAIPostScoringCriterionRandom::Clone() const {
  rstl::ncrc_ptr< SLdrAIPostScoringCriterionRandom > copy = rstl::make_ncrc_ptr< SLdrAIPostScoringCriterionRandom >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAIPostScoringCriterionRandom::Load(SLdrAIPostScoringCriterionRandom& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7dc4f676:
      to.mMaxScore = in.ReadReal32();
      break;
    case 0x322dab55:
      to.mEnabled = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAIPostScoringCriterionRandom::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAIPostScoringCriterionRandom::DeepCopyTo(const SLdrAIPostScoringCriterionRandom& from, SLdrAIPostScoringCriterionRandom& to) {
  to.mMaxScore = from.mMaxScore;
  to.mEnabled = from.mEnabled;
}

SLdrAIPostScoringCriterionRandom SLdrAIPostScoringCriterionRandom::MakeCopy(const SLdrAIPostScoringCriterionRandom& from) {
  SLdrAIPostScoringCriterionRandom copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAIPostScoringCriterionRandom);
