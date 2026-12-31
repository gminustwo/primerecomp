// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInputMacroRecorder.hpp"

SLdrInputMacroRecorder::SLdrInputMacroRecorder()
: x8_(CObjectId::Invalid()) {}

SLdrInputMacroRecorder::~SLdrInputMacroRecorder() {}

void SLdrInputMacroRecorder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrInputMacroRecorder::Load(SLdrInputMacroRecorder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xec7f9880:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInputMacroRecorder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInputMacroRecorder::DeepCopyTo(const SLdrInputMacroRecorder& from, SLdrInputMacroRecorder& to) {
  to.x8_ = from.x8_;
}

SLdrInputMacroRecorder SLdrInputMacroRecorder::MakeCopy(const SLdrInputMacroRecorder& from) {
  SLdrInputMacroRecorder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrInputMacroRecorder);
