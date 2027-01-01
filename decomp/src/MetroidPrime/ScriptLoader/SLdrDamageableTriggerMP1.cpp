// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageableTriggerMP1.hpp"

SLdrDamageableTriggerMP1::SLdrDamageableTriggerMP1()
: x90_(0.3f)
, x94_(0)
, mCanOrbit(false)
, x99_(false)
, x9a_(false) {}

SLdrDamageableTriggerMP1::~SLdrDamageableTriggerMP1() {}

void SLdrDamageableTriggerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDamageableTriggerMP1::Load(SLdrDamageableTriggerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1d50d4cf:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0xe6dee921:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0xbb01204f:
      SLdrVisor_MP1Typedef::Load(to.mVisor, in, context);
      break;
    case 0xe70bfd22:
      to.x90_ = in.ReadReal32();
      break;
    case 0xe6aa3cb4:
      to.x94_ = in.ReadInt32();
      break;
    case 0x2a1dc6fb:
      to.mCanOrbit = in.ReadBool();
      break;
    case 0x304579ad:
      to.x99_ = in.ReadBool();
      break;
    case 0x30fbf6db:
      to.x9a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDamageableTriggerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1d50d4cf:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe6dee921:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbb01204f:
      size += SLdrVisor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDamageableTriggerMP1::DeepCopyTo(const SLdrDamageableTriggerMP1& from, SLdrDamageableTriggerMP1& to) {
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  SLdrVisor_MP1Typedef::DeepCopyTo(from.mVisor, to.mVisor);
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.mCanOrbit = from.mCanOrbit;
  to.x99_ = from.x99_;
  to.x9a_ = from.x9a_;
}

SLdrDamageableTriggerMP1 SLdrDamageableTriggerMP1::MakeCopy(const SLdrDamageableTriggerMP1& from) {
  SLdrDamageableTriggerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDamageableTriggerMP1);
