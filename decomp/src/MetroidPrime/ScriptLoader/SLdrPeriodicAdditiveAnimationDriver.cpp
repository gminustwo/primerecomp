// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPeriodicAdditiveAnimationDriver.hpp"

SLdrPeriodicAdditiveAnimationDriver::SLdrPeriodicAdditiveAnimationDriver()
: x8_(CObjectId::Invalid()) {}

SLdrPeriodicAdditiveAnimationDriver::~SLdrPeriodicAdditiveAnimationDriver() {}

void SLdrPeriodicAdditiveAnimationDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPeriodicAdditiveAnimationDriver::Load(SLdrPeriodicAdditiveAnimationDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x39d002f9:
      to.x8_ = CObjectId(in);
      break;
    case 0x78dc004e:
      NScriptLoader::LoadStructures(to.x18_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPeriodicAdditiveAnimationDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x78dc004e:
      NScriptLoader::AddListSize< SLdrPeriodicAdditiveAnimation >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPeriodicAdditiveAnimationDriver::DeepCopyTo(const SLdrPeriodicAdditiveAnimationDriver& from, SLdrPeriodicAdditiveAnimationDriver& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
}

SLdrPeriodicAdditiveAnimationDriver SLdrPeriodicAdditiveAnimationDriver::MakeCopy(const SLdrPeriodicAdditiveAnimationDriver& from) {
  SLdrPeriodicAdditiveAnimationDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPeriodicAdditiveAnimationDriver);
