// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingPhysical.hpp"

SLdrControlCommandMappingPhysical::SLdrControlCommandMappingPhysical()
: mPhysicalControlEnum(ELdrPhysicalControlEnum(16)) {}

SLdrControlCommandMappingPhysical::~SLdrControlCommandMappingPhysical() {}

void SLdrControlCommandMappingPhysical::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingPhysical::Load(SLdrControlCommandMappingPhysical& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf487cc3e:
      to.mPhysicalControlEnum = LdrToEnum_PhysicalControlEnum(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingPhysical::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingPhysical::DeepCopyTo(const SLdrControlCommandMappingPhysical& from, SLdrControlCommandMappingPhysical& to) {
  to.mPhysicalControlEnum = from.mPhysicalControlEnum;
}

SLdrControlCommandMappingPhysical SLdrControlCommandMappingPhysical::MakeCopy(const SLdrControlCommandMappingPhysical& from) {
  SLdrControlCommandMappingPhysical copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingPhysical);
