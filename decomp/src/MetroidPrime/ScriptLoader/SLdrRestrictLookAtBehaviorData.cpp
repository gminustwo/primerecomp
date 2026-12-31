// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRestrictLookAtBehaviorData.hpp"

SLdrRestrictLookAtBehaviorData::SLdrRestrictLookAtBehaviorData()
: mRestrictSide(false)
, mRestrictForward(false)
, mRestrictUp(false)
, mUseCameraSpace(true) {}

SLdrRestrictLookAtBehaviorData::~SLdrRestrictLookAtBehaviorData() {}

ETypedefInterfaceType SLdrRestrictLookAtBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcd640e79); }

void SLdrRestrictLookAtBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRestrictLookAtBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrRestrictLookAtBehaviorData > copy = rstl::make_ncrc_ptr< SLdrRestrictLookAtBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRestrictLookAtBehaviorData::Load(SLdrRestrictLookAtBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf3c86ae0:
      to.mBehavior = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x670b7663:
      to.mRestrictSide = in.ReadBool();
      break;
    case 0xddf36945:
      to.mRestrictForward = in.ReadBool();
      break;
    case 0xeb39978d:
      to.mRestrictUp = in.ReadBool();
      break;
    case 0x62ba972f:
      to.mUseCameraSpace = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRestrictLookAtBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf3c86ae0:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRestrictLookAtBehaviorData::DeepCopyTo(const SLdrRestrictLookAtBehaviorData& from, SLdrRestrictLookAtBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mBehavior, to.mBehavior);
  to.mRestrictSide = from.mRestrictSide;
  to.mRestrictForward = from.mRestrictForward;
  to.mRestrictUp = from.mRestrictUp;
  to.mUseCameraSpace = from.mUseCameraSpace;
}

SLdrRestrictLookAtBehaviorData SLdrRestrictLookAtBehaviorData::MakeCopy(const SLdrRestrictLookAtBehaviorData& from) {
  SLdrRestrictLookAtBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRestrictLookAtBehaviorData);
