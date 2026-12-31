// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTouchLooseData.hpp"

SLdrTouchLooseData::SLdrTouchLooseData()
: x0_()
, x68_(CDataEnumValue::Invalid())
, x6c_(CDataEnumValue::Invalid())
, x70_(CDataEnumValue::Invalid())
, x74_(CDataEnumValue::Invalid())
, x78_(CDataEnumValue::Invalid())
, x7c_(CDataEnumValue::Invalid())
, x80_(CDataEnumValue::Invalid())
, x84_(CDataEnumValue::Invalid())
, x88_(CDataEnumValue::Invalid())
, x90_() {}

SLdrTouchLooseData::~SLdrTouchLooseData() {}

void SLdrTouchLooseData::Load(SLdrTouchLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf692ffdf:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xf4e97530:
      to.x68_ = CDataEnumValue(in);
      break;
    case 0x3b06eee9:
      to.x6c_ = CDataEnumValue(in);
      break;
    case 0x146375b3:
      to.x70_ = CDataEnumValue(in);
      break;
    case 0xbc0293ca:
      to.x74_ = CDataEnumValue(in);
      break;
    case 0xb5772200:
      to.x78_ = CDataEnumValue(in);
      break;
    case 0xd568d666:
      to.x7c_ = CDataEnumValue(in);
      break;
    case 0xdcecff09:
      to.x80_ = CDataEnumValue(in);
      break;
    case 0x642e3623:
      to.x84_ = CDataEnumValue(in);
      break;
    case 0x03b5c05c:
      to.x88_ = CDataEnumValue(in);
      break;
    case 0xf76c2c2b:
      to.x90_.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTouchLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf692ffdf:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xf76c2c2b:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTouchLooseData::DeepCopyTo(const SLdrTouchLooseData& from, SLdrTouchLooseData& to) {
  to.x0_ = from.x0_;
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
  to.x70_ = from.x70_;
  to.x74_ = from.x74_;
  to.x78_ = from.x78_;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x90_ = from.x90_;
}

SLdrTouchLooseData SLdrTouchLooseData::MakeCopy(const SLdrTouchLooseData& from) {
  SLdrTouchLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
