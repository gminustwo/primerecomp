// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpringConvergenceData.hpp"

SLdrSpringConvergenceData::SLdrSpringConvergenceData()
: mSpringConstant(1e+01f)
, mDampingConstant(0.0f)
, x10_(0.01f)
, mMaxDistance(1e+01f)
, mTimeScale(1.0f)
, mCriticalDamping(true) {}

SLdrSpringConvergenceData::~SLdrSpringConvergenceData() {}

ETypedefInterfaceType SLdrSpringConvergenceData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x66596967); }

void SLdrSpringConvergenceData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSpringConvergenceData::Clone() const {
  rstl::ncrc_ptr< SLdrSpringConvergenceData > copy = rstl::make_ncrc_ptr< SLdrSpringConvergenceData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSpringConvergenceData::Load(SLdrSpringConvergenceData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9881db50:
      to.mSpringConstant = in.ReadReal32();
      break;
    case 0x7b4df5db:
      to.mDampingConstant = in.ReadReal32();
      break;
    case 0xdeaefe7c:
      to.x10_ = in.ReadReal32();
      break;
    case 0x3e186cd0:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0x05fdbd37:
      to.mTimeScale = in.ReadReal32();
      break;
    case 0xb8f2fee8:
      to.mCriticalDamping = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpringConvergenceData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSpringConvergenceData::DeepCopyTo(const SLdrSpringConvergenceData& from, SLdrSpringConvergenceData& to) {
  to.mSpringConstant = from.mSpringConstant;
  to.mDampingConstant = from.mDampingConstant;
  to.x10_ = from.x10_;
  to.mMaxDistance = from.mMaxDistance;
  to.mTimeScale = from.mTimeScale;
  to.mCriticalDamping = from.mCriticalDamping;
}

SLdrSpringConvergenceData SLdrSpringConvergenceData::MakeCopy(const SLdrSpringConvergenceData& from) {
  SLdrSpringConvergenceData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSpringConvergenceData);
