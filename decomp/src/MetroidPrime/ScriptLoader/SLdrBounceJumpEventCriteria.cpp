// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBounceJumpEventCriteria.hpp"

SLdrBounceJumpEventCriteria::SLdrBounceJumpEventCriteria()
: mBounceJumpType(ELdrBounceJumpType(0)) {}

SLdrBounceJumpEventCriteria::~SLdrBounceJumpEventCriteria() {}

ETypedefInterfaceType SLdrBounceJumpEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe1db472f); }

void SLdrBounceJumpEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrBounceJumpEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrBounceJumpEventCriteria > copy = rstl::make_ncrc_ptr< SLdrBounceJumpEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrBounceJumpEventCriteria::Load(SLdrBounceJumpEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x020b2640:
      to.mBounceJumpType = LdrToEnum_BounceJumpType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBounceJumpEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBounceJumpEventCriteria::DeepCopyTo(const SLdrBounceJumpEventCriteria& from, SLdrBounceJumpEventCriteria& to) {
  to.mBounceJumpType = from.mBounceJumpType;
}

SLdrBounceJumpEventCriteria SLdrBounceJumpEventCriteria::MakeCopy(const SLdrBounceJumpEventCriteria& from) {
  SLdrBounceJumpEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrBounceJumpEventCriteria);
