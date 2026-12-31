// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGeneratedCameraTarget.hpp"

SLdrGeneratedCameraTarget::SLdrGeneratedCameraTarget() {}

SLdrGeneratedCameraTarget::~SLdrGeneratedCameraTarget() {}

void SLdrGeneratedCameraTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGeneratedCameraTarget::Load(SLdrGeneratedCameraTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrGeneratedCameraTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGeneratedCameraTarget::DeepCopyTo(const SLdrGeneratedCameraTarget& from, SLdrGeneratedCameraTarget& to) {
}

SLdrGeneratedCameraTarget SLdrGeneratedCameraTarget::MakeCopy(const SLdrGeneratedCameraTarget& from) {
  SLdrGeneratedCameraTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}
