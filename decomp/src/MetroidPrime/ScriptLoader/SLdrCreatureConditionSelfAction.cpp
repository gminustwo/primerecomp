// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionSelfAction.hpp"

SLdrCreatureConditionSelfAction::SLdrCreatureConditionSelfAction()
: mActionSequenceAnim(ELdrActionSequenceAnim(4)) {}

SLdrCreatureConditionSelfAction::~SLdrCreatureConditionSelfAction() {}

ETypedefInterfaceType SLdrCreatureConditionSelfAction::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x75f4c370); }

void SLdrCreatureConditionSelfAction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionSelfAction::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionSelfAction > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionSelfAction >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionSelfAction::Load(SLdrCreatureConditionSelfAction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8549c8ae:
      to.mActionSequenceAnim = LdrToEnum_ActionSequenceAnim(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionSelfAction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionSelfAction::DeepCopyTo(const SLdrCreatureConditionSelfAction& from, SLdrCreatureConditionSelfAction& to) {
  to.mActionSequenceAnim = from.mActionSequenceAnim;
}

SLdrCreatureConditionSelfAction SLdrCreatureConditionSelfAction::MakeCopy(const SLdrCreatureConditionSelfAction& from) {
  SLdrCreatureConditionSelfAction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionSelfAction);
