// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMusicStateController.hpp"

SLdrMusicStateController::SLdrMusicStateController()
: mMixStateType(ELdrMixStateType(1))
, mMixStateSynchronization(ELdrMixStateSynchronization(0))
, x38_(0) {}

SLdrMusicStateController::~SLdrMusicStateController() {}

void SLdrMusicStateController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMusicStateController::Load(SLdrMusicStateController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x55265c46:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x688afbdb:
      to.mMixStateType = LdrToEnum_MixStateType(in);
      break;
    case 0x078c13d9:
      to.mMixStateSynchronization = LdrToEnum_MixStateSynchronization(in);
      break;
    case 0x6dcacc36:
      to.x38_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMusicStateController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x55265c46:
      NScriptLoader::AddListSize< SLdrMixStateTransitionData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMusicStateController::DeepCopyTo(const SLdrMusicStateController& from, SLdrMusicStateController& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.mMixStateType = from.mMixStateType;
  to.mMixStateSynchronization = from.mMixStateSynchronization;
  to.x38_ = from.x38_;
}

SLdrMusicStateController SLdrMusicStateController::MakeCopy(const SLdrMusicStateController& from) {
  SLdrMusicStateController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMusicStateController);
