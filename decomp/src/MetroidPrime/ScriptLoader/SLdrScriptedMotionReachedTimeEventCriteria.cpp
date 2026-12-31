// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionReachedTimeEventCriteria.hpp"

SLdrScriptedMotionReachedTimeEventCriteria::SLdrScriptedMotionReachedTimeEventCriteria()
: x8_(0)
, mScriptedMotionReachedTimeDirection(ELdrScriptedMotionReachedTimeDirection(0)) {}

SLdrScriptedMotionReachedTimeEventCriteria::~SLdrScriptedMotionReachedTimeEventCriteria() {}

ETypedefInterfaceType SLdrScriptedMotionReachedTimeEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe8fc4979); }

void SLdrScriptedMotionReachedTimeEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionReachedTimeEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionReachedTimeEventCriteria > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionReachedTimeEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionReachedTimeEventCriteria::Load(SLdrScriptedMotionReachedTimeEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1a971476:
      to.x8_ = in.ReadUint32();
      break;
    case 0x6440624f:
      to.mScriptedMotionReachedTimeDirection = LdrToEnum_ScriptedMotionReachedTimeDirection(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionReachedTimeEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedMotionReachedTimeEventCriteria::DeepCopyTo(const SLdrScriptedMotionReachedTimeEventCriteria& from, SLdrScriptedMotionReachedTimeEventCriteria& to) {
  to.x8_ = from.x8_;
  to.mScriptedMotionReachedTimeDirection = from.mScriptedMotionReachedTimeDirection;
}

SLdrScriptedMotionReachedTimeEventCriteria SLdrScriptedMotionReachedTimeEventCriteria::MakeCopy(const SLdrScriptedMotionReachedTimeEventCriteria& from) {
  SLdrScriptedMotionReachedTimeEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionReachedTimeEventCriteria);
