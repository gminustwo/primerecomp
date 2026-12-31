// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorOnScreen.hpp"

SLdrTargetSelectorOnScreen::SLdrTargetSelectorOnScreen()
: mCheckVisibility(false)
, mCheckSelf(false) {}

SLdrTargetSelectorOnScreen::~SLdrTargetSelectorOnScreen() {}

ETypedefInterfaceType SLdrTargetSelectorOnScreen::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf492d01b); }

void SLdrTargetSelectorOnScreen::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorOnScreen::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorOnScreen > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorOnScreen >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorOnScreen::Load(SLdrTargetSelectorOnScreen& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79fd276b:
      to.mCheckVisibility = in.ReadBool();
      break;
    case 0x99f66f1b:
      to.mCheckSelf = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorOnScreen::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetSelectorOnScreen::DeepCopyTo(const SLdrTargetSelectorOnScreen& from, SLdrTargetSelectorOnScreen& to) {
  to.mCheckVisibility = from.mCheckVisibility;
  to.mCheckSelf = from.mCheckSelf;
}

SLdrTargetSelectorOnScreen SLdrTargetSelectorOnScreen::MakeCopy(const SLdrTargetSelectorOnScreen& from) {
  SLdrTargetSelectorOnScreen copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorOnScreen);
