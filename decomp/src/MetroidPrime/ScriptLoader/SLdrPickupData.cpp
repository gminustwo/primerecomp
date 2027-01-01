// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupData.hpp"

SLdrPickupData::SLdrPickupData()
: x0_(CDataEnumValue::Invalid())
, x3c_(CObjectId::Invalid())
, x4c_(CObjectId::Invalid())
, x5c_(CObjectId::Invalid())
, x6c_(CObjectId::Invalid())
, x7c_(CObjectId::Invalid())
, x8c_(0)
, x90_(0)
, x94_(1)
, x98_(0)
, x9c_(0)
, xa0_(0)
, xa4_(2.0f)
, xa8_(0)
, xac_(0)
, xb0_(0)
, xb4_(35.0f)
, mPickupMovement(ELdrPickupMovement(1))
, xbc_(false)
, xbd_(true)
, xbe_(true)
, xbf_(false)
, xc0_(false)
, xc1_(false)
, xc2_(false)
, xc3_(true) {}

SLdrPickupData::~SLdrPickupData() {}

void SLdrPickupData::Load(SLdrPickupData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4efdf365:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xed5f6939:
      SLdrExplosionData::Load(to.mExplosionData, in, context);
      break;
    case 0xb0a5a868:
      to.x3c_ = CObjectId(in);
      break;
    case 0x3e9a51ef:
      to.x4c_ = CObjectId(in);
      break;
    case 0xbab95890:
      to.x5c_ = CObjectId(in);
      break;
    case 0x4a0fde55:
      to.x6c_ = CObjectId(in);
      break;
    case 0x11964e92:
      to.x7c_ = CObjectId(in);
      break;
    case 0x50f5e550:
      to.x8c_ = in.ReadUint32();
      break;
    case 0x3721e29f:
      to.x90_ = in.ReadUint32();
      break;
    case 0x94183c92:
      to.x94_ = in.ReadInt32();
      break;
    case 0x6c220acd:
      to.x98_ = in.ReadUint32();
      break;
    case 0x1b9a0ae9:
      to.x9c_ = in.ReadUint32();
      break;
    case 0x786eaf71:
      to.xa0_ = in.ReadUint32();
      break;
    case 0xea48d94e:
      to.xa4_ = in.ReadReal32();
      break;
    case 0x4b726a1e:
      to.xa8_ = in.ReadUint32();
      break;
    case 0xc74e3210:
      to.xac_ = in.ReadUint32();
      break;
    case 0x41a5daae:
      to.xb0_ = in.ReadUint32();
      break;
    case 0xe39415a9:
      to.xb4_ = in.ReadReal32();
      break;
    case 0xe0dc536a:
      to.mPickupMovement = LdrToEnum_PickupMovement(in);
      break;
    case 0xc574f6ad:
      to.xbc_ = in.ReadBool();
      break;
    case 0xc70e7bd4:
      to.xbd_ = in.ReadBool();
      break;
    case 0xa8591eff:
      to.xbe_ = in.ReadBool();
      break;
    case 0xe756a85b:
      to.xbf_ = in.ReadBool();
      break;
    case 0x35fb2e6a:
      to.xc0_ = in.ReadBool();
      break;
    case 0x53f86bc5:
      to.xc1_ = in.ReadBool();
      break;
    case 0x6a16018a:
      to.xc2_ = in.ReadBool();
      break;
    case 0xdfab7540:
      to.xc3_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xed5f6939:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickupData::DeepCopyTo(const SLdrPickupData& from, SLdrPickupData& to) {
  to.x0_ = from.x0_;
  SLdrExplosionData::DeepCopyTo(from.mExplosionData, to.mExplosionData);
  to.x3c_ = from.x3c_;
  to.x4c_ = from.x4c_;
  to.x5c_ = from.x5c_;
  to.x6c_ = from.x6c_;
  to.x7c_ = from.x7c_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
  to.xa0_ = from.xa0_;
  to.xa4_ = from.xa4_;
  to.xa8_ = from.xa8_;
  to.xac_ = from.xac_;
  to.xb0_ = from.xb0_;
  to.xb4_ = from.xb4_;
  to.mPickupMovement = from.mPickupMovement;
  to.xbc_ = from.xbc_;
  to.xbd_ = from.xbd_;
  to.xbe_ = from.xbe_;
  to.xbf_ = from.xbf_;
  to.xc0_ = from.xc0_;
  to.xc1_ = from.xc1_;
  to.xc2_ = from.xc2_;
  to.xc3_ = from.xc3_;
}

SLdrPickupData SLdrPickupData::MakeCopy(const SLdrPickupData& from) {
  SLdrPickupData copy;
  DeepCopyTo(from, copy);
  return copy;
}
