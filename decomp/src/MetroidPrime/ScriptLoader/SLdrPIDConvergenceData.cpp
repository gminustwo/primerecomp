// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPIDConvergenceData.hpp"

SLdrPIDConvergenceData::SLdrPIDConvergenceData()
: mPIDType(ELdrPIDType(0))
, mProportional(0.0f)
, mIntegral(0.0f)
, mDerivative(0.0f)
, mTolerance(0.0f) {}

SLdrPIDConvergenceData::~SLdrPIDConvergenceData() {}

ETypedefInterfaceType SLdrPIDConvergenceData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x435c7f1c); }

void SLdrPIDConvergenceData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPIDConvergenceData::Clone() const {
  rstl::ncrc_ptr< SLdrPIDConvergenceData > copy = rstl::make_ncrc_ptr< SLdrPIDConvergenceData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPIDConvergenceData::Load(SLdrPIDConvergenceData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x548b2a96:
      to.mPIDType = LdrToEnum_PIDType(in);
      break;
    case 0xaf962ec8:
      to.mProportional = in.ReadReal32();
      break;
    case 0xf85035aa:
      to.mIntegral = in.ReadReal32();
      break;
    case 0xfd35a7a8:
      to.mDerivative = in.ReadReal32();
      break;
    case 0x7ff32405:
      to.mTolerance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPIDConvergenceData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPIDConvergenceData::DeepCopyTo(const SLdrPIDConvergenceData& from, SLdrPIDConvergenceData& to) {
  to.mPIDType = from.mPIDType;
  to.mProportional = from.mProportional;
  to.mIntegral = from.mIntegral;
  to.mDerivative = from.mDerivative;
  to.mTolerance = from.mTolerance;
}

SLdrPIDConvergenceData SLdrPIDConvergenceData::MakeCopy(const SLdrPIDConvergenceData& from) {
  SLdrPIDConvergenceData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPIDConvergenceData);
