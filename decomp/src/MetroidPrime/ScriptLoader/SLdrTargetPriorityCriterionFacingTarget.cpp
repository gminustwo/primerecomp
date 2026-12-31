// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionFacingTarget.hpp"

SLdrTargetPriorityCriterionFacingTarget::SLdrTargetPriorityCriterionFacingTarget()
: mAngle(6e+01f)
, mPlayerFacing(false)
, mNotBehindCurrentTarget(true) {}

SLdrTargetPriorityCriterionFacingTarget::~SLdrTargetPriorityCriterionFacingTarget() {}

ETypedefInterfaceType SLdrTargetPriorityCriterionFacingTarget::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9f5a596f); }

void SLdrTargetPriorityCriterionFacingTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPriorityCriterionFacingTarget::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPriorityCriterionFacingTarget > copy = rstl::make_ncrc_ptr< SLdrTargetPriorityCriterionFacingTarget >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPriorityCriterionFacingTarget::Load(SLdrTargetPriorityCriterionFacingTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe13c7603:
      SLdrTargetPriorityCriterionCommonData::Load(to.mTargetPriorityCriterionCommonData, in, context);
      break;
    case 0x6ae01ea5:
      to.mAngle = in.ReadReal32();
      break;
    case 0xdfc252f1:
      to.mPlayerFacing = in.ReadBool();
      break;
    case 0x0af61e70:
      to.mNotBehindCurrentTarget = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPriorityCriterionFacingTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe13c7603:
      size += SLdrTargetPriorityCriterionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPriorityCriterionFacingTarget::DeepCopyTo(const SLdrTargetPriorityCriterionFacingTarget& from, SLdrTargetPriorityCriterionFacingTarget& to) {
  SLdrTargetPriorityCriterionCommonData::DeepCopyTo(from.mTargetPriorityCriterionCommonData, to.mTargetPriorityCriterionCommonData);
  to.mAngle = from.mAngle;
  to.mPlayerFacing = from.mPlayerFacing;
  to.mNotBehindCurrentTarget = from.mNotBehindCurrentTarget;
}

SLdrTargetPriorityCriterionFacingTarget SLdrTargetPriorityCriterionFacingTarget::MakeCopy(const SLdrTargetPriorityCriterionFacingTarget& from) {
  SLdrTargetPriorityCriterionFacingTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPriorityCriterionFacingTarget);
