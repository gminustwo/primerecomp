// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBroadcastSpatialListener.hpp"

SLdrBroadcastSpatialListener::SLdrBroadcastSpatialListener()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l(""))
, x30_(CDataEnumValue::Invalid()) {}

SLdrBroadcastSpatialListener::~SLdrBroadcastSpatialListener() {}

void SLdrBroadcastSpatialListener::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBroadcastSpatialListener::Load(SLdrBroadcastSpatialListener& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x70051659:
      to.x8_ = CObjectId(in);
      break;
    case 0x5f843598:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x4510d848:
      to.x30_ = CDataEnumValue(in);
      break;
    case 0x27cd1acf:
      NScriptLoader::LoadTypedefs(to.x38_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBroadcastSpatialListener::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x27cd1acf:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBroadcastSpatialListener::DeepCopyTo(const SLdrBroadcastSpatialListener& from, SLdrBroadcastSpatialListener& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x30_ = from.x30_;
  NScriptLoader::DeepCopy(from.x38_, to.x38_);
}

SLdrBroadcastSpatialListener SLdrBroadcastSpatialListener::MakeCopy(const SLdrBroadcastSpatialListener& from) {
  SLdrBroadcastSpatialListener copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBroadcastSpatialListener);
