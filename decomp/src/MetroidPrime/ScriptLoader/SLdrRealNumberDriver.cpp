// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealNumberDriver.hpp"

SLdrRealNumberDriver::SLdrRealNumberDriver()
: x40_(false)
, x41_(false)
, x42_(true) {}

SLdrRealNumberDriver::~SLdrRealNumberDriver() {}

void SLdrRealNumberDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRealNumberDriver::Load(SLdrRealNumberDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4675e9d0:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xb167c1bf:
      to.x40_ = in.ReadBool();
      break;
    case 0xbb95d4d9:
      to.x41_ = in.ReadBool();
      break;
    case 0x2819c55f:
      to.x42_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealNumberDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4675e9d0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRealNumberDriver::DeepCopyTo(const SLdrRealNumberDriver& from, SLdrRealNumberDriver& to) {
  to.mSpline = from.mSpline;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
  to.x42_ = from.x42_;
}

SLdrRealNumberDriver SLdrRealNumberDriver::MakeCopy(const SLdrRealNumberDriver& from) {
  SLdrRealNumberDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRealNumberDriver);
