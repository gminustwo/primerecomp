// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMidiMP1.hpp"

SLdrMidiMP1::SLdrMidiMP1()
: mCsng(CObjectId::Invalid())
, mFadeIn(0.0f)
, mFadeOut(0.0f)
, mVolume(127) {}

SLdrMidiMP1::~SLdrMidiMP1() {}

void SLdrMidiMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMidiMP1::Load(SLdrMidiMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7b33383a:
      to.mCsng = CObjectId(in);
      break;
    case 0x216ef6fd:
      to.mFadeIn = in.ReadReal32();
      break;
    case 0x4f3570b3:
      to.mFadeOut = in.ReadReal32();
      break;
    case 0xb862f41f:
      to.mVolume = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMidiMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMidiMP1::DeepCopyTo(const SLdrMidiMP1& from, SLdrMidiMP1& to) {
  to.mCsng = from.mCsng;
  to.mFadeIn = from.mFadeIn;
  to.mFadeOut = from.mFadeOut;
  to.mVolume = from.mVolume;
}

SLdrMidiMP1 SLdrMidiMP1::MakeCopy(const SLdrMidiMP1& from) {
  SLdrMidiMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMidiMP1);
