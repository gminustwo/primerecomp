// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeRelayMP1.hpp"

SLdrMetroidPrimeRelayMP1::SLdrMetroidPrimeRelayMP1()
: x48_(rstl::string_l("B_downstep_2_body"))
, x1300_(3)
, x1304_(3.0f)
, x1308_(4.0f)
, x130c_(2.0f)
, x1310_(0)
, x1314_(1)
, x1318_(3)
, x131c_(15)
, x1320_(false) {}

SLdrMetroidPrimeRelayMP1::~SLdrMetroidPrimeRelayMP1() {}

void SLdrMetroidPrimeRelayMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMetroidPrimeRelayMP1::Load(SLdrMetroidPrimeRelayMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd0b4dd0a:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0x1a159061:
      to.x48_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc8df9b2a:
      SLdrHealth_MP1Typedef::Load(to.x60_, in, context);
      break;
    case 0xfe6aad32:
      SLdrHealth_MP1Typedef::Load(to.x6c_, in, context);
      break;
    case 0xa5373954:
      SLdrIceAttackWeights_MP1Typedef::Load(to.x78_, in, context);
      break;
    case 0x4d2a4766:
      SLdrIceAttackWeights_MP1Typedef::Load(to.xb4_, in, context);
      break;
    case 0x1dd592ab:
      SLdrIceAttackWeights_MP1Typedef::Load(to.xf0_, in, context);
      break;
    case 0xfa6f4b38:
      SLdrIceAttackWeights_MP1Typedef::Load(to.x12c_, in, context);
      break;
    case 0x7e3d43f5:
      SLdrMetroidPrimeData_MP1Typedef::Load(to.mMetroidPrimeData, in, context);
      break;
    case 0xbd5ae0bf:
      to.x1300_ = in.ReadInt32();
      break;
    case 0x03aa996c:
      to.x1304_ = in.ReadReal32();
      break;
    case 0x93ebdef7:
      to.x1308_ = in.ReadReal32();
      break;
    case 0x6ab2ed95:
      to.x130c_ = in.ReadReal32();
      break;
    case 0x75194e14:
      to.x1310_ = in.ReadUint32();
      break;
    case 0xcbb18298:
      to.x1314_ = in.ReadInt32();
      break;
    case 0xf634e707:
      to.x1318_ = in.ReadInt32();
      break;
    case 0xe606756b:
      to.x131c_ = in.ReadInt32();
      break;
    case 0xc04ca22d:
      to.x1320_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMetroidPrimeRelayMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd0b4dd0a:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc8df9b2a:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfe6aad32:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa5373954:
      size += SLdrIceAttackWeights_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4d2a4766:
      size += SLdrIceAttackWeights_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1dd592ab:
      size += SLdrIceAttackWeights_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfa6f4b38:
      size += SLdrIceAttackWeights_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7e3d43f5:
      size += SLdrMetroidPrimeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMetroidPrimeRelayMP1::DeepCopyTo(const SLdrMetroidPrimeRelayMP1& from, SLdrMetroidPrimeRelayMP1& to) {
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  NScriptLoader::DeepCopy(from.x48_, to.x48_);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.x60_, to.x60_);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.x6c_, to.x6c_);
  SLdrIceAttackWeights_MP1Typedef::DeepCopyTo(from.x78_, to.x78_);
  SLdrIceAttackWeights_MP1Typedef::DeepCopyTo(from.xb4_, to.xb4_);
  SLdrIceAttackWeights_MP1Typedef::DeepCopyTo(from.xf0_, to.xf0_);
  SLdrIceAttackWeights_MP1Typedef::DeepCopyTo(from.x12c_, to.x12c_);
  SLdrMetroidPrimeData_MP1Typedef::DeepCopyTo(from.mMetroidPrimeData, to.mMetroidPrimeData);
  to.x1300_ = from.x1300_;
  to.x1304_ = from.x1304_;
  to.x1308_ = from.x1308_;
  to.x130c_ = from.x130c_;
  to.x1310_ = from.x1310_;
  to.x1314_ = from.x1314_;
  to.x1318_ = from.x1318_;
  to.x131c_ = from.x131c_;
  to.x1320_ = from.x1320_;
}

SLdrMetroidPrimeRelayMP1 SLdrMetroidPrimeRelayMP1::MakeCopy(const SLdrMetroidPrimeRelayMP1& from) {
  SLdrMetroidPrimeRelayMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMetroidPrimeRelayMP1);
