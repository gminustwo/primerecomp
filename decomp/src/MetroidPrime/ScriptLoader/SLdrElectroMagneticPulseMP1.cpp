// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrElectroMagneticPulseMP1.hpp"

SLdrElectroMagneticPulseMP1::SLdrElectroMagneticPulseMP1()
: mParticleDesc(CObjectId::Invalid())
, mInitialRadius(0.1f)
, mFinalRadius(34.0f)
, mDuration(1.333f)
, mInterferenceDur(1.0f)
, x28_(3.0f)
, mInterferenceMag(0.4f)
, x30_(0.8f) {}

SLdrElectroMagneticPulseMP1::~SLdrElectroMagneticPulseMP1() {}

void SLdrElectroMagneticPulseMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrElectroMagneticPulseMP1::Load(SLdrElectroMagneticPulseMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe4633137:
      to.mParticleDesc = CObjectId(in);
      break;
    case 0xc5e8ed04:
      to.mInitialRadius = in.ReadReal32();
      break;
    case 0x4ef60973:
      to.mFinalRadius = in.ReadReal32();
      break;
    case 0x9ee1cf31:
      to.mDuration = in.ReadReal32();
      break;
    case 0x106a190d:
      to.mInterferenceDur = in.ReadReal32();
      break;
    case 0x659afabb:
      to.x28_ = in.ReadReal32();
      break;
    case 0x43e8fb6b:
      to.mInterferenceMag = in.ReadReal32();
      break;
    case 0xd761e101:
      to.x30_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrElectroMagneticPulseMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrElectroMagneticPulseMP1::DeepCopyTo(const SLdrElectroMagneticPulseMP1& from, SLdrElectroMagneticPulseMP1& to) {
  to.mParticleDesc = from.mParticleDesc;
  to.mInitialRadius = from.mInitialRadius;
  to.mFinalRadius = from.mFinalRadius;
  to.mDuration = from.mDuration;
  to.mInterferenceDur = from.mInterferenceDur;
  to.x28_ = from.x28_;
  to.mInterferenceMag = from.mInterferenceMag;
  to.x30_ = from.x30_;
}

SLdrElectroMagneticPulseMP1 SLdrElectroMagneticPulseMP1::MakeCopy(const SLdrElectroMagneticPulseMP1& from) {
  SLdrElectroMagneticPulseMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrElectroMagneticPulseMP1);
