// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScanStateEventMP1EventCriteria.hpp"

SLdrScanStateEventMP1EventCriteria::SLdrScanStateEventMP1EventCriteria()
: mScanStateEventMP1(ELdrScanStateEventMP1(0)) {}

SLdrScanStateEventMP1EventCriteria::~SLdrScanStateEventMP1EventCriteria() {}

ETypedefInterfaceType SLdrScanStateEventMP1EventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9705f9da); }

void SLdrScanStateEventMP1EventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScanStateEventMP1EventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrScanStateEventMP1EventCriteria > copy = rstl::make_ncrc_ptr< SLdrScanStateEventMP1EventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScanStateEventMP1EventCriteria::Load(SLdrScanStateEventMP1EventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x56d20206:
      to.mScanStateEventMP1 = LdrToEnum_ScanStateEventMP1(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScanStateEventMP1EventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScanStateEventMP1EventCriteria::DeepCopyTo(const SLdrScanStateEventMP1EventCriteria& from, SLdrScanStateEventMP1EventCriteria& to) {
  to.mScanStateEventMP1 = from.mScanStateEventMP1;
}

SLdrScanStateEventMP1EventCriteria SLdrScanStateEventMP1EventCriteria::MakeCopy(const SLdrScanStateEventMP1EventCriteria& from) {
  SLdrScanStateEventMP1EventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScanStateEventMP1EventCriteria);
