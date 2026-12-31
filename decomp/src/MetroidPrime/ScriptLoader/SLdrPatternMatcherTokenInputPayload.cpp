// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPatternMatcherTokenInputPayload.hpp"

SLdrPatternMatcherTokenInputPayload::SLdrPatternMatcherTokenInputPayload()
: mPatternMatcherTokens(ELdrPatternMatcherTokens(0)) {}

SLdrPatternMatcherTokenInputPayload::~SLdrPatternMatcherTokenInputPayload() {}

ETypedefInterfaceType SLdrPatternMatcherTokenInputPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1185d9bb); }

void SLdrPatternMatcherTokenInputPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPatternMatcherTokenInputPayload::Clone() const {
  rstl::ncrc_ptr< SLdrPatternMatcherTokenInputPayload > copy = rstl::make_ncrc_ptr< SLdrPatternMatcherTokenInputPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPatternMatcherTokenInputPayload::Load(SLdrPatternMatcherTokenInputPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x723f61e5:
      to.mPatternMatcherTokens = LdrToEnum_PatternMatcherTokens(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPatternMatcherTokenInputPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPatternMatcherTokenInputPayload::DeepCopyTo(const SLdrPatternMatcherTokenInputPayload& from, SLdrPatternMatcherTokenInputPayload& to) {
  to.mPatternMatcherTokens = from.mPatternMatcherTokens;
}

SLdrPatternMatcherTokenInputPayload SLdrPatternMatcherTokenInputPayload::MakeCopy(const SLdrPatternMatcherTokenInputPayload& from) {
  SLdrPatternMatcherTokenInputPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPatternMatcherTokenInputPayload);
