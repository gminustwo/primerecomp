// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTouchableTrigger.hpp"

SLdrTouchableTrigger::SLdrTouchableTrigger()
: x100_(CVector3f(0.0f, 0.0f, 0.0f))
, x10c_(CDataEnumValue::Invalid())
, x110_(false)
, x111_(false)
, x112_(false) {}

SLdrTouchableTrigger::~SLdrTouchableTrigger() {}

void SLdrTouchableTrigger::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTouchableTrigger::Load(SLdrTouchableTrigger& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x073475bb:
      SLdrCommonTouchData::Load(to.mCommonTouchData, in, context);
      break;
    case 0xb3df0d94:
      NScriptLoader::LoadTypedefs(to.xd8_, in, context);
      break;
    case 0x3b0a3f58:
      to.x100_ = CVector3f(in);
      break;
    case 0x3e62283b:
      to.x10c_ = CDataEnumValue(in);
      break;
    case 0xb204d21f:
      to.x110_ = in.ReadBool();
      break;
    case 0xf3b6e210:
      to.x111_ = in.ReadBool();
      break;
    case 0x938e24f1:
      to.x112_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTouchableTrigger::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x073475bb:
      size += SLdrCommonTouchData::CalculateAllocatedMemorySize(in);
      break;
    case 0xb3df0d94:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTouchableTrigger::DeepCopyTo(const SLdrTouchableTrigger& from, SLdrTouchableTrigger& to) {
  SLdrCommonTouchData::DeepCopyTo(from.mCommonTouchData, to.mCommonTouchData);
  NScriptLoader::DeepCopy(from.xd8_, to.xd8_);
  to.x100_ = from.x100_;
  to.x10c_ = from.x10c_;
  to.x110_ = from.x110_;
  to.x111_ = from.x111_;
  to.x112_ = from.x112_;
}

SLdrTouchableTrigger SLdrTouchableTrigger::MakeCopy(const SLdrTouchableTrigger& from) {
  SLdrTouchableTrigger copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTouchableTrigger);
