// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControllerMotionDriver.hpp"

SLdrControllerMotionDriver::SLdrControllerMotionDriver()
: x8_(CVector3f(1.0f, 1.0f, 1.0f))
, x14_(CVector3f(1.0f, 1.0f, 1.0f))
, x20_(CVector3f(1.0f, 1.0f, 1.0f))
, x2c_(CVector3f(0.0f, 0.0f, 0.0f))
, x38_(CVector3f(1.0f, 1.0f, 1.0f))
, x80_(CDataEnumValue::Invalid())
, x84_(CDataEnumValue::Invalid())
, x88_(CDataEnumValue::Invalid())
, x8c_(CDataEnumValue::Invalid())
, x90_(CDataEnumValue::Invalid())
, x94_(CDataEnumValue::Invalid())
, x98_(0.95f)
, x9c_(0.01f)
, xa0_(0.01f) {}

SLdrControllerMotionDriver::~SLdrControllerMotionDriver() {}

void SLdrControllerMotionDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControllerMotionDriver::Load(SLdrControllerMotionDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8dfbec96:
      to.x8_ = CVector3f(in);
      break;
    case 0x5107e572:
      to.x14_ = CVector3f(in);
      break;
    case 0xef0d5127:
      to.x20_ = CVector3f(in);
      break;
    case 0x7b8e9e60:
      to.x2c_ = CVector3f(in);
      break;
    case 0xf7b6bbf9:
      to.x38_ = CVector3f(in);
      break;
    case 0x677c9f69:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xaab46fdf:
      to.x80_ = CDataEnumValue(in);
      break;
    case 0x138e9974:
      to.x84_ = CDataEnumValue(in);
      break;
    case 0xacf288ea:
      to.x88_ = CDataEnumValue(in);
      break;
    case 0x8cee9c93:
      to.x8c_ = CDataEnumValue(in);
      break;
    case 0x8e5b5d74:
      to.x90_ = CDataEnumValue(in);
      break;
    case 0xa86569f1:
      to.x94_ = CDataEnumValue(in);
      break;
    case 0x13037de0:
      to.x98_ = in.ReadReal32();
      break;
    case 0xb920fab1:
      to.x9c_ = in.ReadReal32();
      break;
    case 0x65a3b9cb:
      to.xa0_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControllerMotionDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x677c9f69:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControllerMotionDriver::DeepCopyTo(const SLdrControllerMotionDriver& from, SLdrControllerMotionDriver& to) {
  to.x8_ = from.x8_;
  to.x14_ = from.x14_;
  to.x20_ = from.x20_;
  to.x2c_ = from.x2c_;
  to.x38_ = from.x38_;
  to.mSpline = from.mSpline;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
  to.xa0_ = from.xa0_;
}

SLdrControllerMotionDriver SLdrControllerMotionDriver::MakeCopy(const SLdrControllerMotionDriver& from) {
  SLdrControllerMotionDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControllerMotionDriver);
