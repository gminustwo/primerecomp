// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLogicalORTriggerLogic.hpp"

SLdrLogicalORTriggerLogic::SLdrLogicalORTriggerLogic() {}

SLdrLogicalORTriggerLogic::~SLdrLogicalORTriggerLogic() {}

ETypedefInterfaceType SLdrLogicalORTriggerLogic::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbe2be2f1); }

void SLdrLogicalORTriggerLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLogicalORTriggerLogic::Clone() const {
  rstl::ncrc_ptr< SLdrLogicalORTriggerLogic > copy = rstl::make_ncrc_ptr< SLdrLogicalORTriggerLogic >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLogicalORTriggerLogic::Load(SLdrLogicalORTriggerLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x962b0027:
      NScriptLoader::LoadTypedefs(to.mLogics, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLogicalORTriggerLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x962b0027:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIGameTriggerLogic > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLogicalORTriggerLogic::DeepCopyTo(const SLdrLogicalORTriggerLogic& from, SLdrLogicalORTriggerLogic& to) {
  NScriptLoader::DeepCopy(from.mLogics, to.mLogics);
}

SLdrLogicalORTriggerLogic SLdrLogicalORTriggerLogic::MakeCopy(const SLdrLogicalORTriggerLogic& from) {
  SLdrLogicalORTriggerLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLogicalORTriggerLogic);
