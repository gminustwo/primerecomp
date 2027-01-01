// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRetronomeDriver.hpp"

SLdrRetronomeDriver::SLdrRetronomeDriver()
: x30_(4)
, x34_(0)
, x38_(0)
, x3c_(0)
, x40_(true) {}

SLdrRetronomeDriver::~SLdrRetronomeDriver() {}

void SLdrRetronomeDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRetronomeDriver::Load(SLdrRetronomeDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf45e20cd:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0xe8d470be:
      to.x30_ = in.ReadInt32();
      break;
    case 0xfba49457:
      to.x34_ = in.ReadUint32();
      break;
    case 0xd10cd5aa:
      to.x38_ = in.ReadUint32();
      break;
    case 0x7f5566f8:
      to.x3c_ = in.ReadUint32();
      break;
    case 0xc566a747:
      to.x40_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRetronomeDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf45e20cd:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRetronomeDriver::DeepCopyTo(const SLdrRetronomeDriver& from, SLdrRetronomeDriver& to) {
  to.x8_ = from.x8_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
}

SLdrRetronomeDriver SLdrRetronomeDriver::MakeCopy(const SLdrRetronomeDriver& from) {
  SLdrRetronomeDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRetronomeDriver);
