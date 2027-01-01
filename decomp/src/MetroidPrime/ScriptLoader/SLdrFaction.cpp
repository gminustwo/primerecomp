// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFaction.hpp"

SLdrFaction::SLdrFaction()
: x8_() {}

SLdrFaction::~SLdrFaction() {}

void SLdrFaction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFaction::Load(SLdrFaction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01b8be80:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe3570d14:
      NScriptLoader::LoadStructures(to.x70_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFaction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01b8be80:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xe3570d14:
      NScriptLoader::AddListSize< SLdrFactionResponse >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFaction::DeepCopyTo(const SLdrFaction& from, SLdrFaction& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x70_, to.x70_);
}

SLdrFaction SLdrFaction::MakeCopy(const SLdrFaction& from) {
  SLdrFaction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFaction);
