// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEffectExternalVariableDefaultInfo.hpp"

SLdrEffectExternalVariableDefaultInfo::SLdrEffectExternalVariableDefaultInfo()
: x10_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x20_(CVector3f(0.0f, 0.0f, 0.0f))
, x2c_(0.0f)
, x30_(0) {}

SLdrEffectExternalVariableDefaultInfo::~SLdrEffectExternalVariableDefaultInfo() {}

void SLdrEffectExternalVariableDefaultInfo::Load(SLdrEffectExternalVariableDefaultInfo& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xae893172:
      SLdrEffectExternalVariableInfo::Load(to.mEffectExternalVariableInfo, in, context);
      break;
    case 0x45eff31d:
      to.x10_ = CColor4f(in);
      break;
    case 0x282df928:
      to.x20_ = CVector3f(in);
      break;
    case 0xfd41dc4b:
      to.x2c_ = in.ReadReal32();
      break;
    case 0xcd774f7a:
      to.x30_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEffectExternalVariableDefaultInfo::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xae893172:
      size += SLdrEffectExternalVariableInfo::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEffectExternalVariableDefaultInfo::DeepCopyTo(const SLdrEffectExternalVariableDefaultInfo& from, SLdrEffectExternalVariableDefaultInfo& to) {
  SLdrEffectExternalVariableInfo::DeepCopyTo(from.mEffectExternalVariableInfo, to.mEffectExternalVariableInfo);
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
}

SLdrEffectExternalVariableDefaultInfo SLdrEffectExternalVariableDefaultInfo::MakeCopy(const SLdrEffectExternalVariableDefaultInfo& from) {
  SLdrEffectExternalVariableDefaultInfo copy;
  DeepCopyTo(from, copy);
  return copy;
}
