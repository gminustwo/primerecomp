// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnalogDriver.hpp"

SLdrAnalogDriver::SLdrAnalogDriver()
: x120_(CDataEnumValue::Invalid())
, x124_(CDataEnumValue::Invalid())
, x128_(0)
, x12c_(1.0f)
, x130_(0)
, x134_(1.0f)
, x138_(1e+06f)
, x13c_(-1e+06f)
, x140_(1.0f)
, x144_(false)
, x145_(false)
, x146_(false)
, x147_(false)
, x148_(false)
, x149_(true)
, x14a_(true)
, x14b_(true)
, x14c_(true)
, x14d_(false) {}

SLdrAnalogDriver::~SLdrAnalogDriver() {}

void SLdrAnalogDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnalogDriver::Load(SLdrAnalogDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b6d16cc:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x171ac2e6:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0xf82b8c91:
      to.x78_.AssignFromStream(in, context.GetArena());
      break;
    case 0xa4c413c6:
      to.xb0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x2298f6c7:
      to.xe8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x89dbb1f8:
      to.x120_ = CDataEnumValue(in);
      break;
    case 0x07c34eba:
      to.x124_ = CDataEnumValue(in);
      break;
    case 0x2c5b1d26:
      to.x128_ = in.ReadUint32();
      break;
    case 0x2a53d177:
      to.x12c_ = in.ReadReal32();
      break;
    case 0x60de9107:
      to.x130_ = in.ReadUint32();
      break;
    case 0xc12d4d95:
      to.x134_ = in.ReadReal32();
      break;
    case 0x3b41acfc:
      to.x138_ = in.ReadReal32();
      break;
    case 0x053a2867:
      to.x13c_ = in.ReadReal32();
      break;
    case 0x06e23b5d:
      to.x140_ = in.ReadReal32();
      break;
    case 0xc8ecebf0:
      to.x144_ = in.ReadBool();
      break;
    case 0xfbb4f91d:
      to.x145_ = in.ReadBool();
      break;
    case 0x69f8d19a:
      to.x146_ = in.ReadBool();
      break;
    case 0xbbca548d:
      to.x147_ = in.ReadBool();
      break;
    case 0x7c719836:
      to.x148_ = in.ReadBool();
      break;
    case 0x4fccb84b:
      to.x149_ = in.ReadBool();
      break;
    case 0x8a001501:
      to.x14a_ = in.ReadBool();
      break;
    case 0x9c757633:
      to.x14b_ = in.ReadBool();
      break;
    case 0x64e292fc:
      to.x14c_ = in.ReadBool();
      break;
    case 0xc784a85c:
      to.x14d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnalogDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b6d16cc:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x171ac2e6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xf82b8c91:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xa4c413c6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x2298f6c7:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnalogDriver::DeepCopyTo(const SLdrAnalogDriver& from, SLdrAnalogDriver& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  to.xb0_ = from.xb0_;
  to.xe8_ = from.xe8_;
  to.x120_ = from.x120_;
  to.x124_ = from.x124_;
  to.x128_ = from.x128_;
  to.x12c_ = from.x12c_;
  to.x130_ = from.x130_;
  to.x134_ = from.x134_;
  to.x138_ = from.x138_;
  to.x13c_ = from.x13c_;
  to.x140_ = from.x140_;
  to.x144_ = from.x144_;
  to.x145_ = from.x145_;
  to.x146_ = from.x146_;
  to.x147_ = from.x147_;
  to.x148_ = from.x148_;
  to.x149_ = from.x149_;
  to.x14a_ = from.x14a_;
  to.x14b_ = from.x14b_;
  to.x14c_ = from.x14c_;
  to.x14d_ = from.x14d_;
}

SLdrAnalogDriver SLdrAnalogDriver::MakeCopy(const SLdrAnalogDriver& from) {
  SLdrAnalogDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnalogDriver);
