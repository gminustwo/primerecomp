// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorActionListener.hpp"

SLdrTargetSelectorActionListener::SLdrTargetSelectorActionListener() {}

SLdrTargetSelectorActionListener::~SLdrTargetSelectorActionListener() {}

ETypedefInterfaceType SLdrTargetSelectorActionListener::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe11ea3ca); }

void SLdrTargetSelectorActionListener::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorActionListener::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorActionListener > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorActionListener >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorActionListener::Load(SLdrTargetSelectorActionListener& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7bdeb68a:
      SLdrTargetSelectorActionListenerActionData::Load(to.mTargetSelectorActionListenerActionData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorActionListener::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7bdeb68a:
      size += SLdrTargetSelectorActionListenerActionData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetSelectorActionListener::DeepCopyTo(const SLdrTargetSelectorActionListener& from, SLdrTargetSelectorActionListener& to) {
  SLdrTargetSelectorActionListenerActionData::DeepCopyTo(from.mTargetSelectorActionListenerActionData, to.mTargetSelectorActionListenerActionData);
}

SLdrTargetSelectorActionListener SLdrTargetSelectorActionListener::MakeCopy(const SLdrTargetSelectorActionListener& from) {
  SLdrTargetSelectorActionListener copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorActionListener);
