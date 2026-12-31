// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraManager.hpp"

SLdrCameraManager::SLdrCameraManager()
: x8_(false) {}

SLdrCameraManager::~SLdrCameraManager() {}

void SLdrCameraManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraManager::Load(SLdrCameraManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x11df9f4b:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraManager::DeepCopyTo(const SLdrCameraManager& from, SLdrCameraManager& to) {
  to.x8_ = from.x8_;
}

SLdrCameraManager SLdrCameraManager::MakeCopy(const SLdrCameraManager& from) {
  SLdrCameraManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraManager);
