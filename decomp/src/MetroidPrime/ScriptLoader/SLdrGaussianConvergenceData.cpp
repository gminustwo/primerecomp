// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGaussianConvergenceData.hpp"

SLdrGaussianConvergenceData::SLdrGaussianConvergenceData()
: mSigma(1.0f) {}

SLdrGaussianConvergenceData::~SLdrGaussianConvergenceData() {}

ETypedefInterfaceType SLdrGaussianConvergenceData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfc929767); }

void SLdrGaussianConvergenceData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGaussianConvergenceData::Clone() const {
  rstl::ncrc_ptr< SLdrGaussianConvergenceData > copy = rstl::make_ncrc_ptr< SLdrGaussianConvergenceData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGaussianConvergenceData::Load(SLdrGaussianConvergenceData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7a8467d3:
      to.mSigma = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGaussianConvergenceData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGaussianConvergenceData::DeepCopyTo(const SLdrGaussianConvergenceData& from, SLdrGaussianConvergenceData& to) {
  to.mSigma = from.mSigma;
}

SLdrGaussianConvergenceData SLdrGaussianConvergenceData::MakeCopy(const SLdrGaussianConvergenceData& from) {
  SLdrGaussianConvergenceData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGaussianConvergenceData);
