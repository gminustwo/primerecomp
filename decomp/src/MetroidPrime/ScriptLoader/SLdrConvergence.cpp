// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"

SLdrConvergence::SLdrConvergence() {}

SLdrConvergence::~SLdrConvergence() {}

void SLdrConvergence::Load(SLdrConvergence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9888f01b:
      to.mData = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xb81e8dac:
      SLdrConvergenceTuner::Load(to.mConvergenceTuner, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrConvergence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9888f01b:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xb81e8dac:
      size += SLdrConvergenceTuner::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrConvergence::DeepCopyTo(const SLdrConvergence& from, SLdrConvergence& to) {
  NScriptLoader::DeepCopy(from.mData, to.mData);
  SLdrConvergenceTuner::DeepCopyTo(from.mConvergenceTuner, to.mConvergenceTuner);
}

SLdrConvergence SLdrConvergence::MakeCopy(const SLdrConvergence& from) {
  SLdrConvergence copy;
  DeepCopyTo(from, copy);
  return copy;
}
