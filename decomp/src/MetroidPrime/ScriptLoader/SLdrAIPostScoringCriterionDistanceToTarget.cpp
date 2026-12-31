// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionDistanceToTarget.hpp"

SLdrAIPostScoringCriterionDistanceToTarget::SLdrAIPostScoringCriterionDistanceToTarget()
: mRelationalOperator(ELdrRelationalOperator(4))
, mDistance(25.0f)
, mScore(1e+01f)
, mEnabled(true) {}

SLdrAIPostScoringCriterionDistanceToTarget::~SLdrAIPostScoringCriterionDistanceToTarget() {}

ETypedefInterfaceType SLdrAIPostScoringCriterionDistanceToTarget::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5c4acc16); }

void SLdrAIPostScoringCriterionDistanceToTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAIPostScoringCriterionDistanceToTarget::Clone() const {
  rstl::ncrc_ptr< SLdrAIPostScoringCriterionDistanceToTarget > copy = rstl::make_ncrc_ptr< SLdrAIPostScoringCriterionDistanceToTarget >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAIPostScoringCriterionDistanceToTarget::Load(SLdrAIPostScoringCriterionDistanceToTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa6ff7be1:
      to.mRelationalOperator = LdrToEnum_RelationalOperator(in);
      break;
    case 0x7ec356ff:
      to.mDistance = in.ReadReal32();
      break;
    case 0x287695e6:
      to.mScore = in.ReadReal32();
      break;
    case 0xf354b2cc:
      to.mEnabled = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAIPostScoringCriterionDistanceToTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAIPostScoringCriterionDistanceToTarget::DeepCopyTo(const SLdrAIPostScoringCriterionDistanceToTarget& from, SLdrAIPostScoringCriterionDistanceToTarget& to) {
  to.mRelationalOperator = from.mRelationalOperator;
  to.mDistance = from.mDistance;
  to.mScore = from.mScore;
  to.mEnabled = from.mEnabled;
}

SLdrAIPostScoringCriterionDistanceToTarget SLdrAIPostScoringCriterionDistanceToTarget::MakeCopy(const SLdrAIPostScoringCriterionDistanceToTarget& from) {
  SLdrAIPostScoringCriterionDistanceToTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAIPostScoringCriterionDistanceToTarget);
