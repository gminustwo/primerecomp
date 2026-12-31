// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlatformRiderPhysicsOptions.hpp"

SLdrPlatformRiderPhysicsOptions::SLdrPlatformRiderPhysicsOptions()
: mKeepSidewaysMomentum(false)
, mKeepUpwardMomentum(false)
, mKeepDownwardMomentum(false) {}

SLdrPlatformRiderPhysicsOptions::~SLdrPlatformRiderPhysicsOptions() {}

void SLdrPlatformRiderPhysicsOptions::Load(SLdrPlatformRiderPhysicsOptions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf09c3773:
      to.x0_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x28ef14fd:
      to.mKeepSidewaysMomentum = in.ReadBool();
      break;
    case 0x7f34fdb9:
      to.mKeepUpwardMomentum = in.ReadBool();
      break;
    case 0x8b5008e4:
      to.mKeepDownwardMomentum = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlatformRiderPhysicsOptions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf09c3773:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlatformRiderPhysicsOptions::DeepCopyTo(const SLdrPlatformRiderPhysicsOptions& from, SLdrPlatformRiderPhysicsOptions& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.mKeepSidewaysMomentum = from.mKeepSidewaysMomentum;
  to.mKeepUpwardMomentum = from.mKeepUpwardMomentum;
  to.mKeepDownwardMomentum = from.mKeepDownwardMomentum;
}

SLdrPlatformRiderPhysicsOptions SLdrPlatformRiderPhysicsOptions::MakeCopy(const SLdrPlatformRiderPhysicsOptions& from) {
  SLdrPlatformRiderPhysicsOptions copy;
  DeepCopyTo(from, copy);
  return copy;
}
