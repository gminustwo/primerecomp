// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPatternMatcherSequenceElement.hpp"

SLdrPatternMatcherSequenceElement::SLdrPatternMatcherSequenceElement()
: mPatternMatcherTokens(ELdrPatternMatcherTokens(0))
, x4_(0) {}

SLdrPatternMatcherSequenceElement::~SLdrPatternMatcherSequenceElement() {}

void SLdrPatternMatcherSequenceElement::Load(SLdrPatternMatcherSequenceElement& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6fcb57d8:
      to.mPatternMatcherTokens = LdrToEnum_PatternMatcherTokens(in);
      break;
    case 0xee631bea:
      to.x4_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPatternMatcherSequenceElement::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPatternMatcherSequenceElement::DeepCopyTo(const SLdrPatternMatcherSequenceElement& from, SLdrPatternMatcherSequenceElement& to) {
  to.mPatternMatcherTokens = from.mPatternMatcherTokens;
  to.x4_ = from.x4_;
}

SLdrPatternMatcherSequenceElement SLdrPatternMatcherSequenceElement::MakeCopy(const SLdrPatternMatcherSequenceElement& from) {
  SLdrPatternMatcherSequenceElement copy;
  DeepCopyTo(from, copy);
  return copy;
}
