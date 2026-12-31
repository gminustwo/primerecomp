// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFSMController.hpp"

SLdrFSMController::SLdrFSMController()
: mStateMachine(CObjectId::Invalid()) {}

SLdrFSMController::~SLdrFSMController() {}

void SLdrFSMController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFSMController::Load(SLdrFSMController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf6e7c23b:
      to.mStateMachine = CObjectId(in);
      break;
    case 0x5798f885:
      NScriptLoader::LoadStructures(to.mVariableOverrides, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFSMController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5798f885:
      NScriptLoader::AddListSize< SLdrFSMVariableOverride >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFSMController::DeepCopyTo(const SLdrFSMController& from, SLdrFSMController& to) {
  to.mStateMachine = from.mStateMachine;
  NScriptLoader::DeepCopy(from.mVariableOverrides, to.mVariableOverrides);
}

SLdrFSMController SLdrFSMController::MakeCopy(const SLdrFSMController& from) {
  SLdrFSMController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFSMController);
