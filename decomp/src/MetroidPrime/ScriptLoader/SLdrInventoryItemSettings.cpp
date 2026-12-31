// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInventoryItemSettings.hpp"

SLdrInventoryItemSettings::SLdrInventoryItemSettings()
: x0_(CDataEnumValue::Invalid())
, x4_(0)
, x8_(0)
, xc_(0) {}

SLdrInventoryItemSettings::~SLdrInventoryItemSettings() {}

void SLdrInventoryItemSettings::Load(SLdrInventoryItemSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8cc1445:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xde07db41:
      to.x4_ = in.ReadUint32();
      break;
    case 0x50e71c92:
      to.x8_ = in.ReadUint32();
      break;
    case 0xa2f877da:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInventoryItemSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInventoryItemSettings::DeepCopyTo(const SLdrInventoryItemSettings& from, SLdrInventoryItemSettings& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrInventoryItemSettings SLdrInventoryItemSettings::MakeCopy(const SLdrInventoryItemSettings& from) {
  SLdrInventoryItemSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
