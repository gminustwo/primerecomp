// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpecialFunctionMP1.hpp"

SLdrSpecialFunctionMP1::SLdrSpecialFunctionMP1()
: mLocatorName(rstl::string_l(""))
, x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, x40_(CObjectId::Invalid())
, mSpecialFunction(0)
, x7c_(0.0f)
, x80_(0.0f)
, x84_(0.0f)
, mItemType(0)
, x8c_(0.0f) {}

SLdrSpecialFunctionMP1::~SLdrSpecialFunctionMP1() {}

void SLdrSpecialFunctionMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSpecialFunctionMP1::Load(SLdrSpecialFunctionMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1f300597:
      to.mLocatorName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x40d888b9:
      to.x20_ = CObjectId(in);
      break;
    case 0xd64bf056:
      to.x30_ = CObjectId(in);
      break;
    case 0x07fe8730:
      to.x40_ = CObjectId(in);
      break;
    case 0xb86dec9b:
      SLdrMasterLayer_MP1Typedef::Load(to.mMasterLayer, in, context);
      break;
    case 0x0d86d1bf:
      to.mSpecialFunction = in.ReadInt32();
      break;
    case 0x2854cbc1:
      to.x7c_ = in.ReadReal32();
      break;
    case 0x17d02312:
      to.x80_ = in.ReadReal32();
      break;
    case 0xa4d647d3:
      to.x84_ = in.ReadReal32();
      break;
    case 0x04fc7524:
      to.mItemType = in.ReadInt32();
      break;
    case 0xc9b0ad29:
      to.x8c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpecialFunctionMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb86dec9b:
      size += SLdrMasterLayer_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSpecialFunctionMP1::DeepCopyTo(const SLdrSpecialFunctionMP1& from, SLdrSpecialFunctionMP1& to) {
  NScriptLoader::DeepCopy(from.mLocatorName, to.mLocatorName);
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  SLdrMasterLayer_MP1Typedef::DeepCopyTo(from.mMasterLayer, to.mMasterLayer);
  to.mSpecialFunction = from.mSpecialFunction;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.mItemType = from.mItemType;
  to.x8c_ = from.x8c_;
}

SLdrSpecialFunctionMP1 SLdrSpecialFunctionMP1::MakeCopy(const SLdrSpecialFunctionMP1& from) {
  SLdrSpecialFunctionMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSpecialFunctionMP1);
