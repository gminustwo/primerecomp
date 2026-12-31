// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhazonPoolMP1.hpp"

SLdrPhazonPoolMP1::SLdrPhazonPoolMP1()
: x8_(CObjectId::Invalid())
, x18_(CObjectId::Invalid())
, x28_(CObjectId::Invalid())
, x38_(CObjectId::Invalid())
, x7c_(0)
, mTriggerFlags(1)
, x84_(1e+01f)
, x88_(0.5f)
, x8c_(1e+01f)
, x90_(4.0f)
, x94_(true) {}

SLdrPhazonPoolMP1::~SLdrPhazonPoolMP1() {}

void SLdrPhazonPoolMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPhazonPoolMP1::Load(SLdrPhazonPoolMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7b00bf31:
      to.x8_ = CObjectId(in);
      break;
    case 0x64003fe7:
      to.x18_ = CObjectId(in);
      break;
    case 0xd0196f22:
      to.x28_ = CObjectId(in);
      break;
    case 0x0cda650b:
      to.x38_ = CObjectId(in);
      break;
    case 0x9e46eae5:
      SLdrVector_MP1Typedef::Load(to.mOrientedForce, in, context);
      break;
    case 0x15b91b2a:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0xa8d08453:
      to.x7c_ = in.ReadUint32();
      break;
    case 0xc12fbe0b:
      to.mTriggerFlags = in.ReadInt32();
      break;
    case 0xa9244edf:
      to.x84_ = in.ReadReal32();
      break;
    case 0x0c6d3061:
      to.x88_ = in.ReadReal32();
      break;
    case 0xf86f61d8:
      to.x8c_ = in.ReadReal32();
      break;
    case 0x0607e940:
      to.x90_ = in.ReadReal32();
      break;
    case 0x7d3c0653:
      to.x94_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhazonPoolMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9e46eae5:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x15b91b2a:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhazonPoolMP1::DeepCopyTo(const SLdrPhazonPoolMP1& from, SLdrPhazonPoolMP1& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  to.x38_ = from.x38_;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mOrientedForce, to.mOrientedForce);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.x7c_ = from.x7c_;
  to.mTriggerFlags = from.mTriggerFlags;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
}

SLdrPhazonPoolMP1 SLdrPhazonPoolMP1::MakeCopy(const SLdrPhazonPoolMP1& from) {
  SLdrPhazonPoolMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPhazonPoolMP1);
