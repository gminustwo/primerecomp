// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrElitePirateGrenadeLauncherMP1Runtime.hpp"

SLdrElitePirateGrenadeLauncherMP1Runtime::SLdrElitePirateGrenadeLauncherMP1Runtime() {}

SLdrElitePirateGrenadeLauncherMP1Runtime::~SLdrElitePirateGrenadeLauncherMP1Runtime() {}

void SLdrElitePirateGrenadeLauncherMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrElitePirateGrenadeLauncherMP1Runtime::Load(SLdrElitePirateGrenadeLauncherMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrElitePirateGrenadeLauncherMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrElitePirateGrenadeLauncherMP1Runtime::DeepCopyTo(const SLdrElitePirateGrenadeLauncherMP1Runtime& from, SLdrElitePirateGrenadeLauncherMP1Runtime& to) {
}

SLdrElitePirateGrenadeLauncherMP1Runtime SLdrElitePirateGrenadeLauncherMP1Runtime::MakeCopy(const SLdrElitePirateGrenadeLauncherMP1Runtime& from) {
  SLdrElitePirateGrenadeLauncherMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrElitePirateGrenadeLauncherMP1Runtime);
