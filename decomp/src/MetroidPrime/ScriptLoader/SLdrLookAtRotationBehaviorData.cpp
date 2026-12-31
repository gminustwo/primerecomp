// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLookAtRotationBehaviorData.hpp"

SLdrLookAtRotationBehaviorData::SLdrLookAtRotationBehaviorData() {}

SLdrLookAtRotationBehaviorData::~SLdrLookAtRotationBehaviorData() {}

ETypedefInterfaceType SLdrLookAtRotationBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe3fe85ea); }

void SLdrLookAtRotationBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLookAtRotationBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrLookAtRotationBehaviorData > copy = rstl::make_ncrc_ptr< SLdrLookAtRotationBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLookAtRotationBehaviorData::Load(SLdrLookAtRotationBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb91fbd0a:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLookAtRotationBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb91fbd0a:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLookAtRotationBehaviorData::DeepCopyTo(const SLdrLookAtRotationBehaviorData& from, SLdrLookAtRotationBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
}

SLdrLookAtRotationBehaviorData SLdrLookAtRotationBehaviorData::MakeCopy(const SLdrLookAtRotationBehaviorData& from) {
  SLdrLookAtRotationBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLookAtRotationBehaviorData);
