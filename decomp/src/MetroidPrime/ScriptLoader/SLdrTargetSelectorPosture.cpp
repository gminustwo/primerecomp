// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorPosture.hpp"

SLdrTargetSelectorPosture::SLdrTargetSelectorPosture()
: mPosture(ELdrPosture(0))
, mCheckSelf(false) {}

SLdrTargetSelectorPosture::~SLdrTargetSelectorPosture() {}

ETypedefInterfaceType SLdrTargetSelectorPosture::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xdb7c5a5e); }

void SLdrTargetSelectorPosture::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorPosture::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorPosture > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorPosture >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorPosture::Load(SLdrTargetSelectorPosture& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdb631cc1:
      to.mPosture = LdrToEnum_Posture(in);
      break;
    case 0x1e085487:
      to.mCheckSelf = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorPosture::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetSelectorPosture::DeepCopyTo(const SLdrTargetSelectorPosture& from, SLdrTargetSelectorPosture& to) {
  to.mPosture = from.mPosture;
  to.mCheckSelf = from.mCheckSelf;
}

SLdrTargetSelectorPosture SLdrTargetSelectorPosture::MakeCopy(const SLdrTargetSelectorPosture& from) {
  SLdrTargetSelectorPosture copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorPosture);
