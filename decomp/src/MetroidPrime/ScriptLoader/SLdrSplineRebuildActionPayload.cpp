// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSplineRebuildActionPayload.hpp"

SLdrSplineRebuildActionPayload::SLdrSplineRebuildActionPayload()
: mSplineRebuildOption(ELdrSplineRebuildOption(0)) {}

SLdrSplineRebuildActionPayload::~SLdrSplineRebuildActionPayload() {}

ETypedefInterfaceType SLdrSplineRebuildActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf714c12b); }

void SLdrSplineRebuildActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSplineRebuildActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrSplineRebuildActionPayload > copy = rstl::make_ncrc_ptr< SLdrSplineRebuildActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSplineRebuildActionPayload::Load(SLdrSplineRebuildActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0db962ed:
      to.mSplineRebuildOption = LdrToEnum_SplineRebuildOption(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSplineRebuildActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSplineRebuildActionPayload::DeepCopyTo(const SLdrSplineRebuildActionPayload& from, SLdrSplineRebuildActionPayload& to) {
  to.mSplineRebuildOption = from.mSplineRebuildOption;
}

SLdrSplineRebuildActionPayload SLdrSplineRebuildActionPayload::MakeCopy(const SLdrSplineRebuildActionPayload& from) {
  SLdrSplineRebuildActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSplineRebuildActionPayload);
