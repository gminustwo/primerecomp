// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSaveSlot.hpp"

SLdrSaveSlot::SLdrSaveSlot()
: x8_(CObjectId::Invalid())
, x18_(0) {}

SLdrSaveSlot::~SLdrSaveSlot() {}

void SLdrSaveSlot::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSaveSlot::Load(SLdrSaveSlot& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7c78847f:
      to.x8_ = CObjectId(in);
      break;
    case 0x5676b9af:
      to.x18_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSaveSlot::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSaveSlot::DeepCopyTo(const SLdrSaveSlot& from, SLdrSaveSlot& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
}

SLdrSaveSlot SLdrSaveSlot::MakeCopy(const SLdrSaveSlot& from) {
  SLdrSaveSlot copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSaveSlot);
