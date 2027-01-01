// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealCompareActionPayload.hpp"

SLdrRealCompareActionPayload::SLdrRealCompareActionPayload()
: mRelationalOperator(ELdrRelationalOperator(0))
, xc_(0) {}

SLdrRealCompareActionPayload::~SLdrRealCompareActionPayload() {}

ETypedefInterfaceType SLdrRealCompareActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9cb93e77); }

void SLdrRealCompareActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRealCompareActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrRealCompareActionPayload > copy = rstl::make_ncrc_ptr< SLdrRealCompareActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRealCompareActionPayload::Load(SLdrRealCompareActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x924758d3:
      to.mRelationalOperator = LdrToEnum_RelationalOperator(in);
      break;
    case 0x32da63c8:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealCompareActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRealCompareActionPayload::DeepCopyTo(const SLdrRealCompareActionPayload& from, SLdrRealCompareActionPayload& to) {
  to.mRelationalOperator = from.mRelationalOperator;
  to.xc_ = from.xc_;
}

SLdrRealCompareActionPayload SLdrRealCompareActionPayload::MakeCopy(const SLdrRealCompareActionPayload& from) {
  SLdrRealCompareActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRealCompareActionPayload);
