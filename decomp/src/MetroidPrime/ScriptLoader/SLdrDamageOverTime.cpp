// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageOverTime.hpp"

SLdrDamageOverTime::SLdrDamageOverTime()
: x50_(CDataEnumValue::Invalid())
, x54_(1.0f)
, x58_(3)
, x5c_(1.0f)
, x60_(false)
, x61_(false)
, x62_(false)
, x63_(false) {}

SLdrDamageOverTime::~SLdrDamageOverTime() {}

void SLdrDamageOverTime::Load(SLdrDamageOverTime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x64e69bee:
      SLdrDamageTypeAmount::Load(to.mDamageTypeAmount, in, context);
      break;
    case 0x8b5db1c3:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x342d34d6:
      to.x50_ = CDataEnumValue(in);
      break;
    case 0x1b0cdfd2:
      to.x54_ = in.ReadReal32();
      break;
    case 0x103701b6:
      to.x58_ = in.ReadInt32();
      break;
    case 0xa64c4fba:
      to.x5c_ = in.ReadReal32();
      break;
    case 0xeb67eeaa:
      to.x60_ = in.ReadBool();
      break;
    case 0x942bfd5f:
      to.x61_ = in.ReadBool();
      break;
    case 0xf7f2efa4:
      to.x62_ = in.ReadBool();
      break;
    case 0x9a3eb3ae:
      to.x63_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDamageOverTime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x64e69bee:
      size += SLdrDamageTypeAmount::CalculateAllocatedMemorySize(in);
      break;
    case 0x8b5db1c3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDamageOverTime::DeepCopyTo(const SLdrDamageOverTime& from, SLdrDamageOverTime& to) {
  SLdrDamageTypeAmount::DeepCopyTo(from.mDamageTypeAmount, to.mDamageTypeAmount);
  to.mSpline = from.mSpline;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x61_ = from.x61_;
  to.x62_ = from.x62_;
  to.x63_ = from.x63_;
}

SLdrDamageOverTime SLdrDamageOverTime::MakeCopy(const SLdrDamageOverTime& from) {
  SLdrDamageOverTime copy;
  DeepCopyTo(from, copy);
  return copy;
}
