// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVelocityConvergenceData.hpp"

SLdrVelocityConvergenceData::SLdrVelocityConvergenceData()
: mMaxVelocity(0.0f)
, mAcceleration(0.0f)
, mMaxDistance(1e+02f) {}

SLdrVelocityConvergenceData::~SLdrVelocityConvergenceData() {}

ETypedefInterfaceType SLdrVelocityConvergenceData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc538d36f); }

void SLdrVelocityConvergenceData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrVelocityConvergenceData::Clone() const {
  rstl::ncrc_ptr< SLdrVelocityConvergenceData > copy = rstl::make_ncrc_ptr< SLdrVelocityConvergenceData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrVelocityConvergenceData::Load(SLdrVelocityConvergenceData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6f50cd2f:
      to.mMaxVelocity = in.ReadReal32();
      break;
    case 0xcbf76cb1:
      to.mAcceleration = in.ReadReal32();
      break;
    case 0xd2255c78:
      to.mMaxDistance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVelocityConvergenceData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVelocityConvergenceData::DeepCopyTo(const SLdrVelocityConvergenceData& from, SLdrVelocityConvergenceData& to) {
  to.mMaxVelocity = from.mMaxVelocity;
  to.mAcceleration = from.mAcceleration;
  to.mMaxDistance = from.mMaxDistance;
}

SLdrVelocityConvergenceData SLdrVelocityConvergenceData::MakeCopy(const SLdrVelocityConvergenceData& from) {
  SLdrVelocityConvergenceData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrVelocityConvergenceData);
