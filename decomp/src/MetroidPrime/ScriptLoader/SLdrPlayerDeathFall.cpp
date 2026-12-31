// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerDeathFall.hpp"

SLdrPlayerDeathFall::SLdrPlayerDeathFall()
: x1c_(CDataEnumValue::Invalid())
, x20_(0)
, x24_(false)
, x25_(false) {}

SLdrPlayerDeathFall::~SLdrPlayerDeathFall() {}

void SLdrPlayerDeathFall::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerDeathFall::Load(SLdrPlayerDeathFall& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf312f12e:
      SLdrPlayerRespawnData::Load(to.mPlayerRespawnData, in, context);
      break;
    case 0x81b89e32:
      to.x1c_ = CDataEnumValue(in);
      break;
    case 0xb0a91738:
      to.x20_ = in.ReadUint32();
      break;
    case 0x02ec7ce3:
      to.x24_ = in.ReadBool();
      break;
    case 0xab2bebc7:
      to.x25_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerDeathFall::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf312f12e:
      size += SLdrPlayerRespawnData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerDeathFall::DeepCopyTo(const SLdrPlayerDeathFall& from, SLdrPlayerDeathFall& to) {
  SLdrPlayerRespawnData::DeepCopyTo(from.mPlayerRespawnData, to.mPlayerRespawnData);
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x25_ = from.x25_;
}

SLdrPlayerDeathFall SLdrPlayerDeathFall::MakeCopy(const SLdrPlayerDeathFall& from) {
  SLdrPlayerDeathFall copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerDeathFall);
