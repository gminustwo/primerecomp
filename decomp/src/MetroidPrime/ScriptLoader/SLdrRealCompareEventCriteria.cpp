// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealCompareEventCriteria.hpp"

SLdrRealCompareEventCriteria::SLdrRealCompareEventCriteria()
: mRelationalOperator(ELdrRelationalOperator(0))
, xc_(0) {}

SLdrRealCompareEventCriteria::~SLdrRealCompareEventCriteria() {}

ETypedefInterfaceType SLdrRealCompareEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x96686e6c); }

void SLdrRealCompareEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRealCompareEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrRealCompareEventCriteria > copy = rstl::make_ncrc_ptr< SLdrRealCompareEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRealCompareEventCriteria::Load(SLdrRealCompareEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0c08ded3:
      to.mRelationalOperator = LdrToEnum_RelationalOperator(in);
      break;
    case 0x972e2ab7:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealCompareEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRealCompareEventCriteria::DeepCopyTo(const SLdrRealCompareEventCriteria& from, SLdrRealCompareEventCriteria& to) {
  to.mRelationalOperator = from.mRelationalOperator;
  to.xc_ = from.xc_;
}

SLdrRealCompareEventCriteria SLdrRealCompareEventCriteria::MakeCopy(const SLdrRealCompareEventCriteria& from) {
  SLdrRealCompareEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRealCompareEventCriteria);
