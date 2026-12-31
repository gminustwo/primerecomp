// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTouchTagsTriggerLogic.hpp"

SLdrTouchTagsTriggerLogic::SLdrTouchTagsTriggerLogic()
: mTags()
, mExcludedTags() {}

SLdrTouchTagsTriggerLogic::~SLdrTouchTagsTriggerLogic() {}

ETypedefInterfaceType SLdrTouchTagsTriggerLogic::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x41a28134); }

void SLdrTouchTagsTriggerLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTouchTagsTriggerLogic::Clone() const {
  rstl::ncrc_ptr< SLdrTouchTagsTriggerLogic > copy = rstl::make_ncrc_ptr< SLdrTouchTagsTriggerLogic >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTouchTagsTriggerLogic::Load(SLdrTouchTagsTriggerLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc9ec75b7:
      to.mTags.AssignFromStream(in, context.GetArena());
      break;
    case 0xe0af0ceb:
      to.mExcludedTags.AssignFromStream(in, context.GetArena());
      break;
    case 0x97055afe:
      SLdrTriggerDetectionStatesGroup::Load(to.mTriggerDetectionStatesGroup, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTouchTagsTriggerLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc9ec75b7:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xe0af0ceb:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0x97055afe:
      size += SLdrTriggerDetectionStatesGroup::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTouchTagsTriggerLogic::DeepCopyTo(const SLdrTouchTagsTriggerLogic& from, SLdrTouchTagsTriggerLogic& to) {
  to.mTags = from.mTags;
  to.mExcludedTags = from.mExcludedTags;
  SLdrTriggerDetectionStatesGroup::DeepCopyTo(from.mTriggerDetectionStatesGroup, to.mTriggerDetectionStatesGroup);
}

SLdrTouchTagsTriggerLogic SLdrTouchTagsTriggerLogic::MakeCopy(const SLdrTouchTagsTriggerLogic& from) {
  SLdrTouchTagsTriggerLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTouchTagsTriggerLogic);
