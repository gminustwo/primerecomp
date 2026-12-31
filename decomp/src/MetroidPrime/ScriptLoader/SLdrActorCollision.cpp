// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorCollision.hpp"

SLdrActorCollision::SLdrActorCollision()
: x60_(false)
, x61_(false)
, x62_(false)
, x63_(true) {}

SLdrActorCollision::~SLdrActorCollision() {}

void SLdrActorCollision::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorCollision::Load(SLdrActorCollision& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x09bd2715:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xdd038684:
      SLdrCollisionMaterial::Load(to.mCollisionMaterial, in, context);
      break;
    case 0xefc31f5b:
      SLdrPlatformRiderPhysicsOptions::Load(to.mPlatformRiderPhysicsOptions, in, context);
      break;
    case 0xcd4203be:
      to.x60_ = in.ReadBool();
      break;
    case 0x688cee18:
      to.x61_ = in.ReadBool();
      break;
    case 0x88aef121:
      to.x62_ = in.ReadBool();
      break;
    case 0xef21a029:
      to.x63_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorCollision::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x09bd2715:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xdd038684:
      size += SLdrCollisionMaterial::CalculateAllocatedMemorySize(in);
      break;
    case 0xefc31f5b:
      size += SLdrPlatformRiderPhysicsOptions::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrActorCollision::DeepCopyTo(const SLdrActorCollision& from, SLdrActorCollision& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrCollisionMaterial::DeepCopyTo(from.mCollisionMaterial, to.mCollisionMaterial);
  SLdrPlatformRiderPhysicsOptions::DeepCopyTo(from.mPlatformRiderPhysicsOptions, to.mPlatformRiderPhysicsOptions);
  to.x60_ = from.x60_;
  to.x61_ = from.x61_;
  to.x62_ = from.x62_;
  to.x63_ = from.x63_;
}

SLdrActorCollision SLdrActorCollision::MakeCopy(const SLdrActorCollision& from) {
  SLdrActorCollision copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorCollision);
