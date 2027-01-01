// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFSMManager.hpp"

SLdrFSMManager::SLdrFSMManager()
: x8_(CObjectId::Invalid())
, x40_(false)
, x41_(false) {}

SLdrFSMManager::~SLdrFSMManager() {}

void SLdrFSMManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFSMManager::Load(SLdrFSMManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x787f3276:
      to.x8_ = CObjectId(in);
      break;
    case 0x303116af:
      NScriptLoader::LoadStructures(to.x18_, in, context);
      break;
    case 0xd56d9cf3:
      to.x40_ = in.ReadBool();
      break;
    case 0x8d29c38b:
      to.x41_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFSMManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x303116af:
      NScriptLoader::AddListSize< SLdrFSMVariableOverride >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFSMManager::DeepCopyTo(const SLdrFSMManager& from, SLdrFSMManager& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
}

SLdrFSMManager SLdrFSMManager::MakeCopy(const SLdrFSMManager& from) {
  SLdrFSMManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFSMManager);
