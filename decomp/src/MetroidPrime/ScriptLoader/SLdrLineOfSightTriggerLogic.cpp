// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLineOfSightTriggerLogic.hpp"

SLdrLineOfSightTriggerLogic::SLdrLineOfSightTriggerLogic() {}

SLdrLineOfSightTriggerLogic::~SLdrLineOfSightTriggerLogic() {}

ETypedefInterfaceType SLdrLineOfSightTriggerLogic::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xa9c784ae); }

void SLdrLineOfSightTriggerLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLineOfSightTriggerLogic::Clone() const {
  rstl::ncrc_ptr< SLdrLineOfSightTriggerLogic > copy = rstl::make_ncrc_ptr< SLdrLineOfSightTriggerLogic >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLineOfSightTriggerLogic::Load(SLdrLineOfSightTriggerLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2869237f:
      to.mCollisionFilter = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLineOfSightTriggerLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2869237f:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLineOfSightTriggerLogic::DeepCopyTo(const SLdrLineOfSightTriggerLogic& from, SLdrLineOfSightTriggerLogic& to) {
  NScriptLoader::DeepCopy(from.mCollisionFilter, to.mCollisionFilter);
}

SLdrLineOfSightTriggerLogic SLdrLineOfSightTriggerLogic::MakeCopy(const SLdrLineOfSightTriggerLogic& from) {
  SLdrLineOfSightTriggerLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLineOfSightTriggerLogic);
