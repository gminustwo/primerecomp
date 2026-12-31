// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHotSwapFSM.hpp"

SLdrHotSwapFSM::SLdrHotSwapFSM()
: mSubFlow(rstl::string_l(""))
, mStateMachine(CObjectId::Invalid()) {}

SLdrHotSwapFSM::~SLdrHotSwapFSM() {}

void SLdrHotSwapFSM::Load(SLdrHotSwapFSM& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x90a59323:
      to.mSubFlow = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xfa27fb85:
      to.mStateMachine = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHotSwapFSM::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHotSwapFSM::DeepCopyTo(const SLdrHotSwapFSM& from, SLdrHotSwapFSM& to) {
  NScriptLoader::DeepCopy(from.mSubFlow, to.mSubFlow);
  to.mStateMachine = from.mStateMachine;
}

SLdrHotSwapFSM SLdrHotSwapFSM::MakeCopy(const SLdrHotSwapFSM& from) {
  SLdrHotSwapFSM copy;
  DeepCopyTo(from, copy);
  return copy;
}
