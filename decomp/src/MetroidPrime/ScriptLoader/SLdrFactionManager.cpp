// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFactionManager.hpp"

SLdrFactionManager::SLdrFactionManager()
: x8_(CObjectId::Invalid())
, x18_()
, x80_()
, xe8_() {}

SLdrFactionManager::~SLdrFactionManager() {}

void SLdrFactionManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFactionManager::Load(SLdrFactionManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x99b82123:
      to.x8_ = CObjectId(in);
      break;
    case 0x51f15298:
      to.x18_.AssignFromStream(in, context.GetArena());
      break;
    case 0xfe5a4fa7:
      to.x80_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe1333765:
      to.xe8_.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFactionManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x51f15298:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xfe5a4fa7:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xe1333765:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFactionManager::DeepCopyTo(const SLdrFactionManager& from, SLdrFactionManager& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x80_ = from.x80_;
  to.xe8_ = from.xe8_;
}

SLdrFactionManager SLdrFactionManager::MakeCopy(const SLdrFactionManager& from) {
  SLdrFactionManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFactionManager);
