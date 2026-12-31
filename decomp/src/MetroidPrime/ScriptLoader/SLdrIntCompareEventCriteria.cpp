// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIntCompareEventCriteria.hpp"

SLdrIntCompareEventCriteria::SLdrIntCompareEventCriteria()
: mRelationalOperator(ELdrRelationalOperator(0))
, xc_(0) {}

SLdrIntCompareEventCriteria::~SLdrIntCompareEventCriteria() {}

ETypedefInterfaceType SLdrIntCompareEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x96bcd2cf); }

void SLdrIntCompareEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrIntCompareEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrIntCompareEventCriteria > copy = rstl::make_ncrc_ptr< SLdrIntCompareEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrIntCompareEventCriteria::Load(SLdrIntCompareEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7ed94084:
      to.mRelationalOperator = LdrToEnum_RelationalOperator(in);
      break;
    case 0x68922137:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIntCompareEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrIntCompareEventCriteria::DeepCopyTo(const SLdrIntCompareEventCriteria& from, SLdrIntCompareEventCriteria& to) {
  to.mRelationalOperator = from.mRelationalOperator;
  to.xc_ = from.xc_;
}

SLdrIntCompareEventCriteria SLdrIntCompareEventCriteria::MakeCopy(const SLdrIntCompareEventCriteria& from) {
  SLdrIntCompareEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrIntCompareEventCriteria);
