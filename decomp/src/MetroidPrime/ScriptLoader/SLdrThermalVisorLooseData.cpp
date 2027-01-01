// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrThermalVisorLooseData.hpp"

SLdrThermalVisorLooseData::SLdrThermalVisorLooseData()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, x40_(0.15f)
, x44_(0.5f)
, x48_(3)
, x4c_(1)
, x50_(true)
, x51_(false)
, x52_(false)
, x53_(true) {}

SLdrThermalVisorLooseData::~SLdrThermalVisorLooseData() {}

void SLdrThermalVisorLooseData::Load(SLdrThermalVisorLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6f982c5f:
      to.x0_ = CObjectId(in);
      break;
    case 0x154f4650:
      to.x10_ = CObjectId(in);
      break;
    case 0xaf1cb0cb:
      to.x20_ = CObjectId(in);
      break;
    case 0xc0d839bb:
      to.x30_ = CObjectId(in);
      break;
    case 0x4bf7f6b5:
      to.x40_ = in.ReadReal32();
      break;
    case 0x70b89f80:
      to.x44_ = in.ReadReal32();
      break;
    case 0x9368eb9b:
      to.x48_ = in.ReadInt32();
      break;
    case 0xf7d23194:
      to.x4c_ = in.ReadInt32();
      break;
    case 0xea2c87e7:
      to.x50_ = in.ReadBool();
      break;
    case 0xc33df3bb:
      to.x51_ = in.ReadBool();
      break;
    case 0x8d63e98e:
      to.x52_ = in.ReadBool();
      break;
    case 0x151fd718:
      to.x53_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrThermalVisorLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrThermalVisorLooseData::DeepCopyTo(const SLdrThermalVisorLooseData& from, SLdrThermalVisorLooseData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x51_ = from.x51_;
  to.x52_ = from.x52_;
  to.x53_ = from.x53_;
}

SLdrThermalVisorLooseData SLdrThermalVisorLooseData::MakeCopy(const SLdrThermalVisorLooseData& from) {
  SLdrThermalVisorLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
