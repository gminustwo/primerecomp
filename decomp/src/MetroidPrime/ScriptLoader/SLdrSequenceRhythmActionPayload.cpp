// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSequenceRhythmActionPayload.hpp"

SLdrSequenceRhythmActionPayload::SLdrSequenceRhythmActionPayload()
: mSequenceRhythm(ELdrSequenceRhythm(4)) {}

SLdrSequenceRhythmActionPayload::~SLdrSequenceRhythmActionPayload() {}

ETypedefInterfaceType SLdrSequenceRhythmActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb32f793e); }

void SLdrSequenceRhythmActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSequenceRhythmActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrSequenceRhythmActionPayload > copy = rstl::make_ncrc_ptr< SLdrSequenceRhythmActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSequenceRhythmActionPayload::Load(SLdrSequenceRhythmActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc48f6c98:
      to.mSequenceRhythm = LdrToEnum_SequenceRhythm(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSequenceRhythmActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSequenceRhythmActionPayload::DeepCopyTo(const SLdrSequenceRhythmActionPayload& from, SLdrSequenceRhythmActionPayload& to) {
  to.mSequenceRhythm = from.mSequenceRhythm;
}

SLdrSequenceRhythmActionPayload SLdrSequenceRhythmActionPayload::MakeCopy(const SLdrSequenceRhythmActionPayload& from) {
  SLdrSequenceRhythmActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSequenceRhythmActionPayload);
