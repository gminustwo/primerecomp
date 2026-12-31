// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGibManager.hpp"

SLdrGibManager::SLdrGibManager()
: x8_(2)
, xc_(0.1f)
, x10_(2)
, x14_(1)
, x18_(0.1f) {}

SLdrGibManager::~SLdrGibManager() {}

void SLdrGibManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGibManager::Load(SLdrGibManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbca71762:
      to.x8_ = in.ReadInt32();
      break;
    case 0x30577941:
      to.xc_ = in.ReadReal32();
      break;
    case 0xc94fea53:
      to.x10_ = in.ReadInt32();
      break;
    case 0x06546263:
      to.x14_ = in.ReadInt32();
      break;
    case 0x07e920ae:
      to.x18_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGibManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGibManager::DeepCopyTo(const SLdrGibManager& from, SLdrGibManager& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
}

SLdrGibManager SLdrGibManager::MakeCopy(const SLdrGibManager& from) {
  SLdrGibManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGibManager);
