// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDirectionEventCriteria.hpp"

SLdrDirectionEventCriteria::SLdrDirectionEventCriteria()
: mDirection(ELdrDirection(0)) {}

SLdrDirectionEventCriteria::~SLdrDirectionEventCriteria() {}

ETypedefInterfaceType SLdrDirectionEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x7c471701); }

void SLdrDirectionEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDirectionEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrDirectionEventCriteria > copy = rstl::make_ncrc_ptr< SLdrDirectionEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDirectionEventCriteria::Load(SLdrDirectionEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b14e0ad:
      to.mDirection = LdrToEnum_Direction(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDirectionEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDirectionEventCriteria::DeepCopyTo(const SLdrDirectionEventCriteria& from, SLdrDirectionEventCriteria& to) {
  to.mDirection = from.mDirection;
}

SLdrDirectionEventCriteria SLdrDirectionEventCriteria::MakeCopy(const SLdrDirectionEventCriteria& from) {
  SLdrDirectionEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDirectionEventCriteria);
