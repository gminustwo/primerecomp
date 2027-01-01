// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIResponderPatternMatcher.hpp"

SLdrMIDIResponderPatternMatcher::SLdrMIDIResponderPatternMatcher() {}

SLdrMIDIResponderPatternMatcher::~SLdrMIDIResponderPatternMatcher() {}

void SLdrMIDIResponderPatternMatcher::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDIResponderPatternMatcher::Load(SLdrMIDIResponderPatternMatcher& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrMIDIResponderPatternMatcher::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDIResponderPatternMatcher::DeepCopyTo(const SLdrMIDIResponderPatternMatcher& from, SLdrMIDIResponderPatternMatcher& to) {
}

SLdrMIDIResponderPatternMatcher SLdrMIDIResponderPatternMatcher::MakeCopy(const SLdrMIDIResponderPatternMatcher& from) {
  SLdrMIDIResponderPatternMatcher copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDIResponderPatternMatcher);
