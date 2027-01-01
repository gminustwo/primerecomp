// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseLooper.hpp"

SLdrPhaseLooper::SLdrPhaseLooper()
: x30_(0)
, x34_(1.0f)
, x38_(1.0f) {}

SLdrPhaseLooper::~SLdrPhaseLooper() {}

void SLdrPhaseLooper::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPhaseLooper::Load(SLdrPhaseLooper& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5bb5cee9:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0x0062ed02:
      to.x30_ = in.ReadUint32();
      break;
    case 0x7f0c7fe6:
      to.x34_ = in.ReadReal32();
      break;
    case 0x8a3a78bb:
      to.x38_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseLooper::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5bb5cee9:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhaseLooper::DeepCopyTo(const SLdrPhaseLooper& from, SLdrPhaseLooper& to) {
  to.x8_ = from.x8_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
}

SLdrPhaseLooper SLdrPhaseLooper::MakeCopy(const SLdrPhaseLooper& from) {
  SLdrPhaseLooper copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPhaseLooper);
