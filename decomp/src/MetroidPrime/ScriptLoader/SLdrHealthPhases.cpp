// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHealthPhases.hpp"

SLdrHealthPhases::SLdrHealthPhases()
: x30_(true) {}

SLdrHealthPhases::~SLdrHealthPhases() {}

void SLdrHealthPhases::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHealthPhases::Load(SLdrHealthPhases& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcd0572b1:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x05542aa3:
      to.x30_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHealthPhases::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcd0572b1:
      NScriptLoader::AddListSize< SLdrHealthPhase >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrHealthPhases::DeepCopyTo(const SLdrHealthPhases& from, SLdrHealthPhases& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
}

SLdrHealthPhases SLdrHealthPhases::MakeCopy(const SLdrHealthPhases& from) {
  SLdrHealthPhases copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHealthPhases);
