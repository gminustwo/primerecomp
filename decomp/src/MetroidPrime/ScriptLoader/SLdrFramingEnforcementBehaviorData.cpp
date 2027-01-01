// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFramingEnforcementBehaviorData.hpp"

SLdrFramingEnforcementBehaviorData::SLdrFramingEnforcementBehaviorData()
: x8_(2.0f)
, mEnforceSides(true)
, mEnforceHeight(true) {}

SLdrFramingEnforcementBehaviorData::~SLdrFramingEnforcementBehaviorData() {}

ETypedefInterfaceType SLdrFramingEnforcementBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xba667a7d); }

void SLdrFramingEnforcementBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFramingEnforcementBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFramingEnforcementBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFramingEnforcementBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFramingEnforcementBehaviorData::Load(SLdrFramingEnforcementBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8c80b83b:
      to.x8_ = in.ReadReal32();
      break;
    case 0xcd3477e8:
      to.mEnforceSides = in.ReadBool();
      break;
    case 0x83c494ec:
      to.mEnforceHeight = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFramingEnforcementBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFramingEnforcementBehaviorData::DeepCopyTo(const SLdrFramingEnforcementBehaviorData& from, SLdrFramingEnforcementBehaviorData& to) {
  to.x8_ = from.x8_;
  to.mEnforceSides = from.mEnforceSides;
  to.mEnforceHeight = from.mEnforceHeight;
}

SLdrFramingEnforcementBehaviorData SLdrFramingEnforcementBehaviorData::MakeCopy(const SLdrFramingEnforcementBehaviorData& from) {
  SLdrFramingEnforcementBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFramingEnforcementBehaviorData);
