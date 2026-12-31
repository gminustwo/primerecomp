// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTouch.hpp"

SLdrTouch::SLdrTouch()
: xd8_(CDataEnumValue::Invalid())
, x108_(0)
, mTouchBoundsSource(ELdrTouchBoundsSource(0))
, x110_(true)
, x111_(false) {}

SLdrTouch::~SLdrTouch() {}

void SLdrTouch::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTouch::Load(SLdrTouch& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdf72ac7a:
      SLdrCommonTouchData::Load(to.mCommonTouchData, in, context);
      break;
    case 0xdae763c3:
      to.xd8_ = CDataEnumValue(in);
      break;
    case 0x8d27d0a3:
      NScriptLoader::LoadTypedefs(to.xe0_, in, context);
      break;
    case 0x6f94ba1a:
      to.x108_ = in.ReadUint32();
      break;
    case 0x2a1ed047:
      to.mTouchBoundsSource = LdrToEnum_TouchBoundsSource(in);
      break;
    case 0xbaed31c5:
      to.x110_ = in.ReadBool();
      break;
    case 0x01e31c3a:
      to.x111_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTouch::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdf72ac7a:
      size += SLdrCommonTouchData::CalculateAllocatedMemorySize(in);
      break;
    case 0x8d27d0a3:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTouch::DeepCopyTo(const SLdrTouch& from, SLdrTouch& to) {
  SLdrCommonTouchData::DeepCopyTo(from.mCommonTouchData, to.mCommonTouchData);
  to.xd8_ = from.xd8_;
  NScriptLoader::DeepCopy(from.xe0_, to.xe0_);
  to.x108_ = from.x108_;
  to.mTouchBoundsSource = from.mTouchBoundsSource;
  to.x110_ = from.x110_;
  to.x111_ = from.x111_;
}

SLdrTouch SLdrTouch::MakeCopy(const SLdrTouch& from) {
  SLdrTouch copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTouch);
