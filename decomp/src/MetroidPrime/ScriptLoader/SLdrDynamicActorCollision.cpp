// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicActorCollision.hpp"

SLdrDynamicActorCollision::SLdrDynamicActorCollision()
: x54_(1e+02f)
, x58_(55.0f)
, x5c_(0)
, x60_(0)
, x64_(true)
, x65_(true)
, x66_(false)
, x67_(false)
, x68_(false)
, x69_(false)
, x6a_(true) {}

SLdrDynamicActorCollision::~SLdrDynamicActorCollision() {}

void SLdrDynamicActorCollision::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDynamicActorCollision::Load(SLdrDynamicActorCollision& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x24365ee9:
      SLdrGroundColliderParameters::Load(to.mGroundColliderParameters, in, context);
      break;
    case 0xd632912b:
      to.x18_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x0a0f8c5f:
      SLdrCollisionMaterial::Load(to.mCollisionMaterial, in, context);
      break;
    case 0xe064f139:
      to.x54_ = in.ReadReal32();
      break;
    case 0x2595c731:
      to.x58_ = in.ReadReal32();
      break;
    case 0x26553fc5:
      to.x5c_ = in.ReadUint32();
      break;
    case 0xece87973:
      to.x60_ = in.ReadUint32();
      break;
    case 0x0b72d536:
      to.x64_ = in.ReadBool();
      break;
    case 0xe373159f:
      to.x65_ = in.ReadBool();
      break;
    case 0xe89e1955:
      to.x66_ = in.ReadBool();
      break;
    case 0x6902db72:
      to.x67_ = in.ReadBool();
      break;
    case 0xbc879bc8:
      to.x68_ = in.ReadBool();
      break;
    case 0xede5ccd2:
      to.x69_ = in.ReadBool();
      break;
    case 0xe2778a39:
      to.x6a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicActorCollision::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x24365ee9:
      size += SLdrGroundColliderParameters::CalculateAllocatedMemorySize(in);
      break;
    case 0xd632912b:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x0a0f8c5f:
      size += SLdrCollisionMaterial::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDynamicActorCollision::DeepCopyTo(const SLdrDynamicActorCollision& from, SLdrDynamicActorCollision& to) {
  SLdrGroundColliderParameters::DeepCopyTo(from.mGroundColliderParameters, to.mGroundColliderParameters);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  SLdrCollisionMaterial::DeepCopyTo(from.mCollisionMaterial, to.mCollisionMaterial);
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x64_ = from.x64_;
  to.x65_ = from.x65_;
  to.x66_ = from.x66_;
  to.x67_ = from.x67_;
  to.x68_ = from.x68_;
  to.x69_ = from.x69_;
  to.x6a_ = from.x6a_;
}

SLdrDynamicActorCollision SLdrDynamicActorCollision::MakeCopy(const SLdrDynamicActorCollision& from) {
  SLdrDynamicActorCollision copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDynamicActorCollision);
