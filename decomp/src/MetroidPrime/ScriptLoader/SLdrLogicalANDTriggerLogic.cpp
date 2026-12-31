// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLogicalANDTriggerLogic.hpp"

SLdrLogicalANDTriggerLogic::SLdrLogicalANDTriggerLogic() {}

SLdrLogicalANDTriggerLogic::~SLdrLogicalANDTriggerLogic() {}

ETypedefInterfaceType SLdrLogicalANDTriggerLogic::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xad4a1dea); }

void SLdrLogicalANDTriggerLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLogicalANDTriggerLogic::Clone() const {
  rstl::ncrc_ptr< SLdrLogicalANDTriggerLogic > copy = rstl::make_ncrc_ptr< SLdrLogicalANDTriggerLogic >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLogicalANDTriggerLogic::Load(SLdrLogicalANDTriggerLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x312bac0a:
      NScriptLoader::LoadTypedefs(to.mLogics, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLogicalANDTriggerLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x312bac0a:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIGameTriggerLogic > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLogicalANDTriggerLogic::DeepCopyTo(const SLdrLogicalANDTriggerLogic& from, SLdrLogicalANDTriggerLogic& to) {
  NScriptLoader::DeepCopy(from.mLogics, to.mLogics);
}

SLdrLogicalANDTriggerLogic SLdrLogicalANDTriggerLogic::MakeCopy(const SLdrLogicalANDTriggerLogic& from) {
  SLdrLogicalANDTriggerLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLogicalANDTriggerLogic);
