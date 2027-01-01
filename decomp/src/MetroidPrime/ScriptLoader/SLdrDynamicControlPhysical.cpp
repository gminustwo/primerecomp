// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlPhysical.hpp"

SLdrDynamicControlPhysical::SLdrDynamicControlPhysical()
: mPhysicalControlEnum(ELdrPhysicalControlEnum(16)) {}

SLdrDynamicControlPhysical::~SLdrDynamicControlPhysical() {}

ETypedefInterfaceType SLdrDynamicControlPhysical::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x878ab37c); }

void SLdrDynamicControlPhysical::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlPhysical::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlPhysical > copy = rstl::make_ncrc_ptr< SLdrDynamicControlPhysical >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlPhysical::Load(SLdrDynamicControlPhysical& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x06fc8841:
      to.mPhysicalControlEnum = LdrToEnum_PhysicalControlEnum(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlPhysical::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicControlPhysical::DeepCopyTo(const SLdrDynamicControlPhysical& from, SLdrDynamicControlPhysical& to) {
  to.mPhysicalControlEnum = from.mPhysicalControlEnum;
}

SLdrDynamicControlPhysical SLdrDynamicControlPhysical::MakeCopy(const SLdrDynamicControlPhysical& from) {
  SLdrDynamicControlPhysical copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlPhysical);
