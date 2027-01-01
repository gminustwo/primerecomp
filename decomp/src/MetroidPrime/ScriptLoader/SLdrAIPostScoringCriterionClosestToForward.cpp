// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionClosestToForward.hpp"

SLdrAIPostScoringCriterionClosestToForward::SLdrAIPostScoringCriterionClosestToForward()
: mScore(1.0f)
, mEnabled(true) {}

SLdrAIPostScoringCriterionClosestToForward::~SLdrAIPostScoringCriterionClosestToForward() {}

ETypedefInterfaceType SLdrAIPostScoringCriterionClosestToForward::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5985296c); }

void SLdrAIPostScoringCriterionClosestToForward::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAIPostScoringCriterionClosestToForward::Clone() const {
  rstl::ncrc_ptr< SLdrAIPostScoringCriterionClosestToForward > copy = rstl::make_ncrc_ptr< SLdrAIPostScoringCriterionClosestToForward >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAIPostScoringCriterionClosestToForward::Load(SLdrAIPostScoringCriterionClosestToForward& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x659124f4:
      to.mScore = in.ReadReal32();
      break;
    case 0x0addb2be:
      to.mEnabled = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAIPostScoringCriterionClosestToForward::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAIPostScoringCriterionClosestToForward::DeepCopyTo(const SLdrAIPostScoringCriterionClosestToForward& from, SLdrAIPostScoringCriterionClosestToForward& to) {
  to.mScore = from.mScore;
  to.mEnabled = from.mEnabled;
}

SLdrAIPostScoringCriterionClosestToForward SLdrAIPostScoringCriterionClosestToForward::MakeCopy(const SLdrAIPostScoringCriterionClosestToForward& from) {
  SLdrAIPostScoringCriterionClosestToForward copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAIPostScoringCriterionClosestToForward);
