// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChoreographyColorEventCriteria.hpp"

SLdrChoreographyColorEventCriteria::SLdrChoreographyColorEventCriteria()
: mChoreographyColor(ELdrChoreographyColor(0)) {}

SLdrChoreographyColorEventCriteria::~SLdrChoreographyColorEventCriteria() {}

ETypedefInterfaceType SLdrChoreographyColorEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8419534c); }

void SLdrChoreographyColorEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrChoreographyColorEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrChoreographyColorEventCriteria > copy = rstl::make_ncrc_ptr< SLdrChoreographyColorEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrChoreographyColorEventCriteria::Load(SLdrChoreographyColorEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdaddd19d:
      to.mChoreographyColor = LdrToEnum_ChoreographyColor(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChoreographyColorEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrChoreographyColorEventCriteria::DeepCopyTo(const SLdrChoreographyColorEventCriteria& from, SLdrChoreographyColorEventCriteria& to) {
  to.mChoreographyColor = from.mChoreographyColor;
}

SLdrChoreographyColorEventCriteria SLdrChoreographyColorEventCriteria::MakeCopy(const SLdrChoreographyColorEventCriteria& from) {
  SLdrChoreographyColorEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrChoreographyColorEventCriteria);
