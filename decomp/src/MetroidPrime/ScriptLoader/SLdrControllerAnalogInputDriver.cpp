// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControllerAnalogInputDriver.hpp"

SLdrControllerAnalogInputDriver::SLdrControllerAnalogInputDriver()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid())
, x10_(CDataEnumValue::Invalid())
, x14_(CDataEnumValue::Invalid())
, xe8_(0.15f) {}

SLdrControllerAnalogInputDriver::~SLdrControllerAnalogInputDriver() {}

void SLdrControllerAnalogInputDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControllerAnalogInputDriver::Load(SLdrControllerAnalogInputDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4529ce64:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x6936f1a3:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0x8efa6397:
      to.x10_ = CDataEnumValue(in);
      break;
    case 0x8473a2ea:
      to.x14_ = CDataEnumValue(in);
      break;
    case 0x5de3b14f:
      SLdrAnalogControlTranslation::Load(to.mAnalogControlTranslation, in, context);
      break;
    case 0x0480c7c3:
      to.xe8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControllerAnalogInputDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5de3b14f:
      size += SLdrAnalogControlTranslation::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControllerAnalogInputDriver::DeepCopyTo(const SLdrControllerAnalogInputDriver& from, SLdrControllerAnalogInputDriver& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  SLdrAnalogControlTranslation::DeepCopyTo(from.mAnalogControlTranslation, to.mAnalogControlTranslation);
  to.xe8_ = from.xe8_;
}

SLdrControllerAnalogInputDriver SLdrControllerAnalogInputDriver::MakeCopy(const SLdrControllerAnalogInputDriver& from) {
  SLdrControllerAnalogInputDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControllerAnalogInputDriver);
