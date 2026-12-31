// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAEnergyBallMP1.hpp"

SLdrAEnergyBallMP1::SLdrAEnergyBallMP1()
: x300_(CObjectId::Invalid())
, x310_(CObjectId::Invalid())
, x320_(CObjectId::Invalid())
, x330_(CObjectId::Invalid())
, x340_(CObjectId::Invalid())
, x350_(CObjectId::Invalid())
, x360_(CObjectId::Invalid())
, x3c0_(0)
, x3c4_(15.0f)
, x3c8_(2.0f)
, x3cc_(0.5f)
, x3d0_(1.5f)
, x3d4_(3.0f) {}

SLdrAEnergyBallMP1::~SLdrAEnergyBallMP1() {}

void SLdrAEnergyBallMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAEnergyBallMP1::Load(SLdrAEnergyBallMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x26304c8f:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xadf0d426:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xe3e4c00a:
      to.x300_ = CObjectId(in);
      break;
    case 0xa7efbd95:
      to.x310_ = CObjectId(in);
      break;
    case 0xa85fa978:
      to.x320_ = CObjectId(in);
      break;
    case 0x06e1b7c8:
      to.x330_ = CObjectId(in);
      break;
    case 0xa83832a4:
      to.x340_ = CObjectId(in);
      break;
    case 0xafc61ba1:
      to.x350_ = CObjectId(in);
      break;
    case 0x62486a96:
      to.x360_ = CObjectId(in);
      break;
    case 0x5b96145d:
      SLdrContactDamage_MP1Typedef::Load(to.x370_, in, context);
      break;
    case 0xf26dc3cf:
      SLdrContactDamage_MP1Typedef::Load(to.x398_, in, context);
      break;
    case 0x9b773a88:
      to.x3c0_ = in.ReadInt32();
      break;
    case 0x3534ccef:
      to.x3c4_ = in.ReadReal32();
      break;
    case 0xe80b821e:
      to.x3c8_ = in.ReadReal32();
      break;
    case 0x43da6979:
      to.x3cc_ = in.ReadReal32();
      break;
    case 0xda44218f:
      to.x3d0_ = in.ReadReal32();
      break;
    case 0x68c664c4:
      to.x3d4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAEnergyBallMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x26304c8f:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xadf0d426:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5b96145d:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf26dc3cf:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAEnergyBallMP1::DeepCopyTo(const SLdrAEnergyBallMP1& from, SLdrAEnergyBallMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.x300_ = from.x300_;
  to.x310_ = from.x310_;
  to.x320_ = from.x320_;
  to.x330_ = from.x330_;
  to.x340_ = from.x340_;
  to.x350_ = from.x350_;
  to.x360_ = from.x360_;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x370_, to.x370_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x398_, to.x398_);
  to.x3c0_ = from.x3c0_;
  to.x3c4_ = from.x3c4_;
  to.x3c8_ = from.x3c8_;
  to.x3cc_ = from.x3cc_;
  to.x3d0_ = from.x3d0_;
  to.x3d4_ = from.x3d4_;
}

SLdrAEnergyBallMP1 SLdrAEnergyBallMP1::MakeCopy(const SLdrAEnergyBallMP1& from) {
  SLdrAEnergyBallMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAEnergyBallMP1);
