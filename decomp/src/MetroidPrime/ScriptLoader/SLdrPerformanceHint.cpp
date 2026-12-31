// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPerformanceHint.hpp"

SLdrPerformanceHint::SLdrPerformanceHint()
: mDynamicResolutionMode(ELdrDynamicResolutionMode(1))
, xc_(2.666f)
, x10_(1.0f)
, x14_(0.85f)
, mDynamicResolutionTransition(ELdrDynamicResolutionTransition(1))
, x1c_(1.0f)
, x20_(0.2f)
, x24_(10)
, x28_(true) {}

SLdrPerformanceHint::~SLdrPerformanceHint() {}

void SLdrPerformanceHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPerformanceHint::Load(SLdrPerformanceHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe3f3f475:
      to.mDynamicResolutionMode = LdrToEnum_DynamicResolutionMode(in);
      break;
    case 0x9a18820b:
      to.xc_ = in.ReadReal32();
      break;
    case 0x10a1975d:
      to.x10_ = in.ReadReal32();
      break;
    case 0x5de8fdd2:
      to.x14_ = in.ReadReal32();
      break;
    case 0x4e4d81ee:
      to.mDynamicResolutionTransition = LdrToEnum_DynamicResolutionTransition(in);
      break;
    case 0x383a5c76:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xec24fc87:
      to.x20_ = in.ReadReal32();
      break;
    case 0xed72f1f2:
      to.x24_ = in.ReadInt32();
      break;
    case 0x66abf85b:
      to.x28_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPerformanceHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPerformanceHint::DeepCopyTo(const SLdrPerformanceHint& from, SLdrPerformanceHint& to) {
  to.mDynamicResolutionMode = from.mDynamicResolutionMode;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.mDynamicResolutionTransition = from.mDynamicResolutionTransition;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
}

SLdrPerformanceHint SLdrPerformanceHint::MakeCopy(const SLdrPerformanceHint& from) {
  SLdrPerformanceHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPerformanceHint);
