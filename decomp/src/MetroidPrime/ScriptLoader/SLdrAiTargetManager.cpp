// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAiTargetManager.hpp"

SLdrAiTargetManager::SLdrAiTargetManager()
: mPlayerType(CDataEnumValue::Invalid())
, mAiTypes()
, mProjectileTypes() {}

SLdrAiTargetManager::~SLdrAiTargetManager() {}

void SLdrAiTargetManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAiTargetManager::Load(SLdrAiTargetManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfc0db77f:
      to.mPlayerType = CDataEnumValue(in);
      break;
    case 0xf3d26375:
      to.mAiTypes.AssignFromStream(in, context.GetArena());
      break;
    case 0x8732e4f4:
      to.mProjectileTypes.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAiTargetManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf3d26375:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0x8732e4f4:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAiTargetManager::DeepCopyTo(const SLdrAiTargetManager& from, SLdrAiTargetManager& to) {
  to.mPlayerType = from.mPlayerType;
  to.mAiTypes = from.mAiTypes;
  to.mProjectileTypes = from.mProjectileTypes;
}

SLdrAiTargetManager SLdrAiTargetManager::MakeCopy(const SLdrAiTargetManager& from) {
  SLdrAiTargetManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAiTargetManager);
