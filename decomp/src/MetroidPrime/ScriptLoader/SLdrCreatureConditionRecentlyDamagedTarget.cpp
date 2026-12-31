// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlyDamagedTarget.hpp"

SLdrCreatureConditionRecentlyDamagedTarget::SLdrCreatureConditionRecentlyDamagedTarget()
: mMaxTime(1.0f)
, mCurrentTargetOnly(true) {}

SLdrCreatureConditionRecentlyDamagedTarget::~SLdrCreatureConditionRecentlyDamagedTarget() {}

ETypedefInterfaceType SLdrCreatureConditionRecentlyDamagedTarget::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9fc1f1b0); }

void SLdrCreatureConditionRecentlyDamagedTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionRecentlyDamagedTarget::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionRecentlyDamagedTarget > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionRecentlyDamagedTarget >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionRecentlyDamagedTarget::Load(SLdrCreatureConditionRecentlyDamagedTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2a12f615:
      to.mMaxTime = in.ReadReal32();
      break;
    case 0xba542caa:
      to.mCurrentTargetOnly = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionRecentlyDamagedTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionRecentlyDamagedTarget::DeepCopyTo(const SLdrCreatureConditionRecentlyDamagedTarget& from, SLdrCreatureConditionRecentlyDamagedTarget& to) {
  to.mMaxTime = from.mMaxTime;
  to.mCurrentTargetOnly = from.mCurrentTargetOnly;
}

SLdrCreatureConditionRecentlyDamagedTarget SLdrCreatureConditionRecentlyDamagedTarget::MakeCopy(const SLdrCreatureConditionRecentlyDamagedTarget& from) {
  SLdrCreatureConditionRecentlyDamagedTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionRecentlyDamagedTarget);
