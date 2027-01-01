// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionAvoidanceManager.hpp"

SLdrCollisionAvoidanceManager::SLdrCollisionAvoidanceManager()
: x8_(5.0f)
, xc_(3e+01f)
, x10_(1.0f)
, x14_(15.0f)
, x18_(0.25f)
, mOptimizationVelocityType(ELdrOptimizationVelocityType(2)) {}

SLdrCollisionAvoidanceManager::~SLdrCollisionAvoidanceManager() {}

void SLdrCollisionAvoidanceManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCollisionAvoidanceManager::Load(SLdrCollisionAvoidanceManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6c802547:
      to.x8_ = in.ReadReal32();
      break;
    case 0x83e82dcb:
      to.xc_ = in.ReadReal32();
      break;
    case 0x08878b79:
      to.x10_ = in.ReadReal32();
      break;
    case 0x539eea02:
      to.x14_ = in.ReadReal32();
      break;
    case 0x36ad358e:
      to.x18_ = in.ReadReal32();
      break;
    case 0xf79f3979:
      to.mOptimizationVelocityType = LdrToEnum_OptimizationVelocityType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionAvoidanceManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCollisionAvoidanceManager::DeepCopyTo(const SLdrCollisionAvoidanceManager& from, SLdrCollisionAvoidanceManager& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.mOptimizationVelocityType = from.mOptimizationVelocityType;
}

SLdrCollisionAvoidanceManager SLdrCollisionAvoidanceManager::MakeCopy(const SLdrCollisionAvoidanceManager& from) {
  SLdrCollisionAvoidanceManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCollisionAvoidanceManager);
