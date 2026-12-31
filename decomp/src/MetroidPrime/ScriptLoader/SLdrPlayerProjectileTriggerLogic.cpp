// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerProjectileTriggerLogic.hpp"

SLdrPlayerProjectileTriggerLogic::SLdrPlayerProjectileTriggerLogic() {}

SLdrPlayerProjectileTriggerLogic::~SLdrPlayerProjectileTriggerLogic() {}

ETypedefInterfaceType SLdrPlayerProjectileTriggerLogic::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd6cd268f); }

void SLdrPlayerProjectileTriggerLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPlayerProjectileTriggerLogic::Clone() const {
  rstl::ncrc_ptr< SLdrPlayerProjectileTriggerLogic > copy = rstl::make_ncrc_ptr< SLdrPlayerProjectileTriggerLogic >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPlayerProjectileTriggerLogic::Load(SLdrPlayerProjectileTriggerLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPlayerProjectileTriggerLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerProjectileTriggerLogic::DeepCopyTo(const SLdrPlayerProjectileTriggerLogic& from, SLdrPlayerProjectileTriggerLogic& to) {
}

SLdrPlayerProjectileTriggerLogic SLdrPlayerProjectileTriggerLogic::MakeCopy(const SLdrPlayerProjectileTriggerLogic& from) {
  SLdrPlayerProjectileTriggerLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPlayerProjectileTriggerLogic);
