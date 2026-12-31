// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGenericTriggerLogic.hpp"

SLdrGenericTriggerLogic::SLdrGenericTriggerLogic() {}

SLdrGenericTriggerLogic::~SLdrGenericTriggerLogic() {}

ETypedefInterfaceType SLdrGenericTriggerLogic::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x14d66eed); }

void SLdrGenericTriggerLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGenericTriggerLogic::Clone() const {
  rstl::ncrc_ptr< SLdrGenericTriggerLogic > copy = rstl::make_ncrc_ptr< SLdrGenericTriggerLogic >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGenericTriggerLogic::Load(SLdrGenericTriggerLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3826b691:
      SLdrTriggerDetectionObjectTypes::Load(to.mTriggerDetectionObjectTypes, in, context);
      break;
    case 0xae98c24c:
      SLdrTriggerDetectionStatesGroup::Load(to.mTriggerDetectionStatesGroup, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGenericTriggerLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3826b691:
      size += SLdrTriggerDetectionObjectTypes::CalculateAllocatedMemorySize(in);
      break;
    case 0xae98c24c:
      size += SLdrTriggerDetectionStatesGroup::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGenericTriggerLogic::DeepCopyTo(const SLdrGenericTriggerLogic& from, SLdrGenericTriggerLogic& to) {
  SLdrTriggerDetectionObjectTypes::DeepCopyTo(from.mTriggerDetectionObjectTypes, to.mTriggerDetectionObjectTypes);
  SLdrTriggerDetectionStatesGroup::DeepCopyTo(from.mTriggerDetectionStatesGroup, to.mTriggerDetectionStatesGroup);
}

SLdrGenericTriggerLogic SLdrGenericTriggerLogic::MakeCopy(const SLdrGenericTriggerLogic& from) {
  SLdrGenericTriggerLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGenericTriggerLogic);
