// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMoveSurfaceToTargetBehaviorData.hpp"

SLdrMoveSurfaceToTargetBehaviorData::SLdrMoveSurfaceToTargetBehaviorData()
: mMove(false)
, mTurn(false) {}

SLdrMoveSurfaceToTargetBehaviorData::~SLdrMoveSurfaceToTargetBehaviorData() {}

ETypedefInterfaceType SLdrMoveSurfaceToTargetBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5791540c); }

void SLdrMoveSurfaceToTargetBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMoveSurfaceToTargetBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrMoveSurfaceToTargetBehaviorData > copy = rstl::make_ncrc_ptr< SLdrMoveSurfaceToTargetBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMoveSurfaceToTargetBehaviorData::Load(SLdrMoveSurfaceToTargetBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1e9460e2:
      SLdrConvergence::Load(to.mMoveConvergence, in, context);
      break;
    case 0x2284569e:
      SLdrConvergence::Load(to.mTurnConvergence, in, context);
      break;
    case 0xcf56d06c:
      to.mMove = in.ReadBool();
      break;
    case 0x144de2f5:
      to.mTurn = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMoveSurfaceToTargetBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1e9460e2:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x2284569e:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMoveSurfaceToTargetBehaviorData::DeepCopyTo(const SLdrMoveSurfaceToTargetBehaviorData& from, SLdrMoveSurfaceToTargetBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mMoveConvergence, to.mMoveConvergence);
  SLdrConvergence::DeepCopyTo(from.mTurnConvergence, to.mTurnConvergence);
  to.mMove = from.mMove;
  to.mTurn = from.mTurn;
}

SLdrMoveSurfaceToTargetBehaviorData SLdrMoveSurfaceToTargetBehaviorData::MakeCopy(const SLdrMoveSurfaceToTargetBehaviorData& from) {
  SLdrMoveSurfaceToTargetBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMoveSurfaceToTargetBehaviorData);
