// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerInhabitant.hpp"

SLdrTriggerInhabitant::SLdrTriggerInhabitant()
: x100_(CDataEnumValue::Invalid())
, x104_(false) {}

SLdrTriggerInhabitant::~SLdrTriggerInhabitant() {}

void SLdrTriggerInhabitant::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTriggerInhabitant::Load(SLdrTriggerInhabitant& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x90395d58:
      SLdrCommonTouchData::Load(to.mCommonTouchData, in, context);
      break;
    case 0x1d911d71:
      NScriptLoader::LoadTypedefs(to.xd8_, in, context);
      break;
    case 0x9e4085a1:
      to.x100_ = CDataEnumValue(in);
      break;
    case 0x55218af6:
      to.x104_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerInhabitant::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x90395d58:
      size += SLdrCommonTouchData::CalculateAllocatedMemorySize(in);
      break;
    case 0x1d911d71:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTriggerInhabitant::DeepCopyTo(const SLdrTriggerInhabitant& from, SLdrTriggerInhabitant& to) {
  SLdrCommonTouchData::DeepCopyTo(from.mCommonTouchData, to.mCommonTouchData);
  NScriptLoader::DeepCopy(from.xd8_, to.xd8_);
  to.x100_ = from.x100_;
  to.x104_ = from.x104_;
}

SLdrTriggerInhabitant SLdrTriggerInhabitant::MakeCopy(const SLdrTriggerInhabitant& from) {
  SLdrTriggerInhabitant copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTriggerInhabitant);
