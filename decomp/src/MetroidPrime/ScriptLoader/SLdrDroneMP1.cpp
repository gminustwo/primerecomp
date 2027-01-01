// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDroneMP1.hpp"

SLdrDroneMP1::SLdrDroneMP1()
: x8_(CObjectId::Invalid())
, x18_(CObjectId::Invalid())
, x28_(CObjectId::Invalid())
, x38_(CObjectId::Invalid())
, x48_(CObjectId::Invalid())
, x58_(CObjectId::Invalid())
, x48c_(CObjectId::Invalid())
, x49c_(CObjectId::Invalid())
, x4ac_(CObjectId::Invalid())
, x4bc_(CObjectId::Invalid())
, x4cc_(CObjectId::Invalid())
, x4dc_(0)
, x4e0_(3.6e+02f)
, x4e4_(0)
, x4e8_(0.0f)
, x4ec_(7.0f)
, x4f0_(0.0f)
, x4f4_(1.0f)
, x4f8_(0.1f)
, x4fc_(5.0f)
, x500_(0.2f)
, x504_(2e+01f)
, x508_(5.0f)
, x50c_(1e+01f)
, x510_(5.0f)
, x514_(4.0f)
, x518_(8.0f)
, x51c_(3.0f)
, x520_(9.0f)
, x524_(15.0f)
, x528_(3e+01f)
, x52c_(6e+01f)
, x530_(0.1f)
, x534_(3.0f)
, x538_(3.0f)
, x53c_(2.2f)
, x540_(3e+01f)
, x544_(false) {}

SLdrDroneMP1::~SLdrDroneMP1() {}

void SLdrDroneMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDroneMP1::Load(SLdrDroneMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd6a76aad:
      to.x8_ = CObjectId(in);
      break;
    case 0x067eb238:
      to.x18_ = CObjectId(in);
      break;
    case 0x39c822f8:
      to.x28_ = CObjectId(in);
      break;
    case 0x3fc2d153:
      to.x38_ = CObjectId(in);
      break;
    case 0x99471d5b:
      to.x48_ = CObjectId(in);
      break;
    case 0x494fe1fd:
      to.x58_ = CObjectId(in);
      break;
    case 0xd245bc1d:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xee196e6c:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xae74e7a8:
      SLdrContactDamage_MP1Typedef::Load(to.x360_, in, context);
      break;
    case 0xff355a71:
      SLdrContactDamage_MP1Typedef::Load(to.x388_, in, context);
      break;
    case 0x5a1c2a11:
      SLdrFlare1_MP1Typedef::Load(to.x3b0_, in, context);
      break;
    case 0x9e56d1ab:
      SLdrFlare1_MP1Typedef::Load(to.x3dc_, in, context);
      break;
    case 0xe7a3a8e5:
      SLdrFlare1_MP1Typedef::Load(to.x408_, in, context);
      break;
    case 0xb5fbb732:
      SLdrFlare1_MP1Typedef::Load(to.x434_, in, context);
      break;
    case 0x8efc9aa0:
      SLdrFlare1_MP1Typedef::Load(to.x460_, in, context);
      break;
    case 0x8e9779e1:
      to.x48c_ = CObjectId(in);
      break;
    case 0x1b3bf0c6:
      to.x49c_ = CObjectId(in);
      break;
    case 0xa0ff01ad:
      to.x4ac_ = CObjectId(in);
      break;
    case 0xa8e22f20:
      to.x4bc_ = CObjectId(in);
      break;
    case 0xb5d8af64:
      to.x4cc_ = CObjectId(in);
      break;
    case 0x7b9bb919:
      to.x4dc_ = in.ReadInt32();
      break;
    case 0x14824266:
      to.x4e0_ = in.ReadReal32();
      break;
    case 0x9aac2699:
      to.x4e4_ = in.ReadUint32();
      break;
    case 0xadc6d4af:
      to.x4e8_ = in.ReadReal32();
      break;
    case 0x222014c5:
      to.x4ec_ = in.ReadReal32();
      break;
    case 0x3f9e1fab:
      to.x4f0_ = in.ReadReal32();
      break;
    case 0xeb3331d4:
      to.x4f4_ = in.ReadReal32();
      break;
    case 0x98372453:
      to.x4f8_ = in.ReadReal32();
      break;
    case 0xa5c0830a:
      to.x4fc_ = in.ReadReal32();
      break;
    case 0xcac884e7:
      to.x500_ = in.ReadReal32();
      break;
    case 0x8e4c56c7:
      to.x504_ = in.ReadReal32();
      break;
    case 0x9eeb9569:
      to.x508_ = in.ReadReal32();
      break;
    case 0x1d9c673f:
      to.x50c_ = in.ReadReal32();
      break;
    case 0x6a2eb9bf:
      to.x510_ = in.ReadReal32();
      break;
    case 0x176b180c:
      to.x514_ = in.ReadReal32();
      break;
    case 0x50fe29a1:
      to.x518_ = in.ReadReal32();
      break;
    case 0x601552b9:
      to.x51c_ = in.ReadReal32();
      break;
    case 0x6439fcdf:
      to.x520_ = in.ReadReal32();
      break;
    case 0xb75435c2:
      to.x524_ = in.ReadReal32();
      break;
    case 0x659f0b7a:
      to.x528_ = in.ReadReal32();
      break;
    case 0x1ff4f28e:
      to.x52c_ = in.ReadReal32();
      break;
    case 0x40dbc2c2:
      to.x530_ = in.ReadReal32();
      break;
    case 0x77e43901:
      to.x534_ = in.ReadReal32();
      break;
    case 0x4cc3fcc0:
      to.x538_ = in.ReadReal32();
      break;
    case 0xfb5b808f:
      to.x53c_ = in.ReadReal32();
      break;
    case 0x038dc160:
      to.x540_ = in.ReadReal32();
      break;
    case 0xfbe6cd51:
      to.x544_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDroneMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd245bc1d:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xee196e6c:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xae74e7a8:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xff355a71:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5a1c2a11:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9e56d1ab:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe7a3a8e5:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb5fbb732:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8efc9aa0:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDroneMP1::DeepCopyTo(const SLdrDroneMP1& from, SLdrDroneMP1& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  to.x38_ = from.x38_;
  to.x48_ = from.x48_;
  to.x58_ = from.x58_;
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x360_, to.x360_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x388_, to.x388_);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.x3b0_, to.x3b0_);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.x3dc_, to.x3dc_);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.x408_, to.x408_);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.x434_, to.x434_);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.x460_, to.x460_);
  to.x48c_ = from.x48c_;
  to.x49c_ = from.x49c_;
  to.x4ac_ = from.x4ac_;
  to.x4bc_ = from.x4bc_;
  to.x4cc_ = from.x4cc_;
  to.x4dc_ = from.x4dc_;
  to.x4e0_ = from.x4e0_;
  to.x4e4_ = from.x4e4_;
  to.x4e8_ = from.x4e8_;
  to.x4ec_ = from.x4ec_;
  to.x4f0_ = from.x4f0_;
  to.x4f4_ = from.x4f4_;
  to.x4f8_ = from.x4f8_;
  to.x4fc_ = from.x4fc_;
  to.x500_ = from.x500_;
  to.x504_ = from.x504_;
  to.x508_ = from.x508_;
  to.x50c_ = from.x50c_;
  to.x510_ = from.x510_;
  to.x514_ = from.x514_;
  to.x518_ = from.x518_;
  to.x51c_ = from.x51c_;
  to.x520_ = from.x520_;
  to.x524_ = from.x524_;
  to.x528_ = from.x528_;
  to.x52c_ = from.x52c_;
  to.x530_ = from.x530_;
  to.x534_ = from.x534_;
  to.x538_ = from.x538_;
  to.x53c_ = from.x53c_;
  to.x540_ = from.x540_;
  to.x544_ = from.x544_;
}

SLdrDroneMP1 SLdrDroneMP1::MakeCopy(const SLdrDroneMP1& from) {
  SLdrDroneMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDroneMP1);
