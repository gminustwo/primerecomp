// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionOnScreen.hpp"

SLdrCreatureConditionOnScreen::SLdrCreatureConditionOnScreen()
: mCreatureCondition_Participant(ELdrCreatureCondition_Participant(0))
, mMustBeVisible(true) {}

SLdrCreatureConditionOnScreen::~SLdrCreatureConditionOnScreen() {}

ETypedefInterfaceType SLdrCreatureConditionOnScreen::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc9bdf35c); }

void SLdrCreatureConditionOnScreen::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionOnScreen::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionOnScreen > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionOnScreen >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionOnScreen::Load(SLdrCreatureConditionOnScreen& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1f8dfc29:
      to.mCreatureCondition_Participant = LdrToEnum_CreatureCondition_Participant(in);
      break;
    case 0x32b87275:
      to.mMustBeVisible = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionOnScreen::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionOnScreen::DeepCopyTo(const SLdrCreatureConditionOnScreen& from, SLdrCreatureConditionOnScreen& to) {
  to.mCreatureCondition_Participant = from.mCreatureCondition_Participant;
  to.mMustBeVisible = from.mMustBeVisible;
}

SLdrCreatureConditionOnScreen SLdrCreatureConditionOnScreen::MakeCopy(const SLdrCreatureConditionOnScreen& from) {
  SLdrCreatureConditionOnScreen copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionOnScreen);
