// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProportionalConvergenceData.hpp"

SLdrProportionalConvergenceData::SLdrProportionalConvergenceData()
: mSpeed(0.0f) {}

SLdrProportionalConvergenceData::~SLdrProportionalConvergenceData() {}

ETypedefInterfaceType SLdrProportionalConvergenceData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfce7c683); }

void SLdrProportionalConvergenceData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProportionalConvergenceData::Clone() const {
  rstl::ncrc_ptr< SLdrProportionalConvergenceData > copy = rstl::make_ncrc_ptr< SLdrProportionalConvergenceData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProportionalConvergenceData::Load(SLdrProportionalConvergenceData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x172bc391:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x1762266e:
      to.mSpeed = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProportionalConvergenceData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x172bc391:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProportionalConvergenceData::DeepCopyTo(const SLdrProportionalConvergenceData& from, SLdrProportionalConvergenceData& to) {
  to.mSpline = from.mSpline;
  to.mSpeed = from.mSpeed;
}

SLdrProportionalConvergenceData SLdrProportionalConvergenceData::MakeCopy(const SLdrProportionalConvergenceData& from) {
  SLdrProportionalConvergenceData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProportionalConvergenceData);
