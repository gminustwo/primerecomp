// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBroadcastSpatial.hpp"

SLdrBroadcastSpatial::SLdrBroadcastSpatial()
: x8_(CObjectId::Invalid())
, x18_(CDataEnumValue::Invalid())
, x48_(false) {}

SLdrBroadcastSpatial::~SLdrBroadcastSpatial() {}

void SLdrBroadcastSpatial::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBroadcastSpatial::Load(SLdrBroadcastSpatial& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdb8b3cca:
      to.x8_ = CObjectId(in);
      break;
    case 0x6f1dc9b6:
      to.x18_ = CDataEnumValue(in);
      break;
    case 0x9ffd99b3:
      NScriptLoader::LoadTypedefs(to.x20_, in, context);
      break;
    case 0xb4cfb7c9:
      to.x48_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBroadcastSpatial::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ffd99b3:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBroadcastSpatial::DeepCopyTo(const SLdrBroadcastSpatial& from, SLdrBroadcastSpatial& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  to.x48_ = from.x48_;
}

SLdrBroadcastSpatial SLdrBroadcastSpatial::MakeCopy(const SLdrBroadcastSpatial& from) {
  SLdrBroadcastSpatial copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBroadcastSpatial);
