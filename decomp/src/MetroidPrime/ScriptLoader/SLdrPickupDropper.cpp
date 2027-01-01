// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupDropper.hpp"

SLdrPickupDropper::SLdrPickupDropper()
: x8_(CVector3f(0.0f, 0.0f, 0.0f))
, x28_(CDataEnumValue::Invalid())
, mPickupDropEvent(ELdrPickupDropEvent(0))
, x30_(false)
, x31_(false)
, x32_(false)
, x33_(false) {}

SLdrPickupDropper::~SLdrPickupDropper() {}

void SLdrPickupDropper::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPickupDropper::Load(SLdrPickupDropper& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6d250f7b:
      to.x8_ = CVector3f(in);
      break;
    case 0x0e3abd8b:
      to.x18_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x380705dc:
      to.x28_ = CDataEnumValue(in);
      break;
    case 0x5f287b72:
      to.mPickupDropEvent = LdrToEnum_PickupDropEvent(in);
      break;
    case 0x4bde7c82:
      to.x30_ = in.ReadBool();
      break;
    case 0x4c8e0150:
      to.x31_ = in.ReadBool();
      break;
    case 0x3da2daa5:
      to.x32_ = in.ReadBool();
      break;
    case 0xce67bbe9:
      to.x33_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupDropper::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e3abd8b:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickupDropper::DeepCopyTo(const SLdrPickupDropper& from, SLdrPickupDropper& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x28_ = from.x28_;
  to.mPickupDropEvent = from.mPickupDropEvent;
  to.x30_ = from.x30_;
  to.x31_ = from.x31_;
  to.x32_ = from.x32_;
  to.x33_ = from.x33_;
}

SLdrPickupDropper SLdrPickupDropper::MakeCopy(const SLdrPickupDropper& from) {
  SLdrPickupDropper copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPickupDropper);
