// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterPreset.hpp"

SLdrCollisionFilterPreset::SLdrCollisionFilterPreset()
: mPresetCollisionFilter(ELdrPresetCollisionFilter(0)) {}

SLdrCollisionFilterPreset::~SLdrCollisionFilterPreset() {}

ETypedefInterfaceType SLdrCollisionFilterPreset::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x4fa1b01d); }

void SLdrCollisionFilterPreset::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCollisionFilterPreset::Clone() const {
  rstl::ncrc_ptr< SLdrCollisionFilterPreset > copy = rstl::make_ncrc_ptr< SLdrCollisionFilterPreset >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCollisionFilterPreset::Load(SLdrCollisionFilterPreset& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa79c4bc3:
      to.mPresetCollisionFilter = LdrToEnum_PresetCollisionFilter(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionFilterPreset::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCollisionFilterPreset::DeepCopyTo(const SLdrCollisionFilterPreset& from, SLdrCollisionFilterPreset& to) {
  to.mPresetCollisionFilter = from.mPresetCollisionFilter;
}

SLdrCollisionFilterPreset SLdrCollisionFilterPreset::MakeCopy(const SLdrCollisionFilterPreset& from) {
  SLdrCollisionFilterPreset copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCollisionFilterPreset);
