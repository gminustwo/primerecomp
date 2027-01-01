// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlySelectedAction.hpp"

SLdrCreatureConditionRecentlySelectedAction::SLdrCreatureConditionRecentlySelectedAction()
: mAction(CDataEnumValue::Invalid())
, mMaxActionsAgo(1) {}

SLdrCreatureConditionRecentlySelectedAction::~SLdrCreatureConditionRecentlySelectedAction() {}

ETypedefInterfaceType SLdrCreatureConditionRecentlySelectedAction::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x76756c68); }

void SLdrCreatureConditionRecentlySelectedAction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionRecentlySelectedAction::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionRecentlySelectedAction > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionRecentlySelectedAction >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionRecentlySelectedAction::Load(SLdrCreatureConditionRecentlySelectedAction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa825d482:
      to.mAction = CDataEnumValue(in);
      break;
    case 0x63eb521a:
      to.mMaxActionsAgo = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionRecentlySelectedAction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionRecentlySelectedAction::DeepCopyTo(const SLdrCreatureConditionRecentlySelectedAction& from, SLdrCreatureConditionRecentlySelectedAction& to) {
  to.mAction = from.mAction;
  to.mMaxActionsAgo = from.mMaxActionsAgo;
}

SLdrCreatureConditionRecentlySelectedAction SLdrCreatureConditionRecentlySelectedAction::MakeCopy(const SLdrCreatureConditionRecentlySelectedAction& from) {
  SLdrCreatureConditionRecentlySelectedAction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionRecentlySelectedAction);
