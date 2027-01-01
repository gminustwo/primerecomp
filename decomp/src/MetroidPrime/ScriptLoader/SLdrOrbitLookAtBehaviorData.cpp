// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOrbitLookAtBehaviorData.hpp"

SLdrOrbitLookAtBehaviorData::SLdrOrbitLookAtBehaviorData()
: mSkipCommand(CDataEnumValue::Invalid())
, mDistance(7.0f)
, mHeight(2.0f)
, mTurnTime(6e+01f)
, mReverse(true) {}

SLdrOrbitLookAtBehaviorData::~SLdrOrbitLookAtBehaviorData() {}

ETypedefInterfaceType SLdrOrbitLookAtBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x64f9033f); }

void SLdrOrbitLookAtBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrOrbitLookAtBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrOrbitLookAtBehaviorData > copy = rstl::make_ncrc_ptr< SLdrOrbitLookAtBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrOrbitLookAtBehaviorData::Load(SLdrOrbitLookAtBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc2525656:
      SLdrConvergence::Load(to.mDistanceConvergence, in, context);
      break;
    case 0x102c1b38:
      SLdrConvergence::Load(to.mHeightConvergence, in, context);
      break;
    case 0x51e8e13a:
      to.mSkipCommand = CDataEnumValue(in);
      break;
    case 0xa131006c:
      to.mDistance = in.ReadReal32();
      break;
    case 0x6787fdcc:
      to.mHeight = in.ReadReal32();
      break;
    case 0x0eec1834:
      to.mTurnTime = in.ReadReal32();
      break;
    case 0x150d1c57:
      to.mReverse = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOrbitLookAtBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc2525656:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x102c1b38:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrOrbitLookAtBehaviorData::DeepCopyTo(const SLdrOrbitLookAtBehaviorData& from, SLdrOrbitLookAtBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mDistanceConvergence, to.mDistanceConvergence);
  SLdrConvergence::DeepCopyTo(from.mHeightConvergence, to.mHeightConvergence);
  to.mSkipCommand = from.mSkipCommand;
  to.mDistance = from.mDistance;
  to.mHeight = from.mHeight;
  to.mTurnTime = from.mTurnTime;
  to.mReverse = from.mReverse;
}

SLdrOrbitLookAtBehaviorData SLdrOrbitLookAtBehaviorData::MakeCopy(const SLdrOrbitLookAtBehaviorData& from) {
  SLdrOrbitLookAtBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrOrbitLookAtBehaviorData);
