// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCounterConditionEventCriteria.hpp"

SLdrCounterConditionEventCriteria::SLdrCounterConditionEventCriteria()
: x8_(0) {}

SLdrCounterConditionEventCriteria::~SLdrCounterConditionEventCriteria() {}

ETypedefInterfaceType SLdrCounterConditionEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf0e34255); }

void SLdrCounterConditionEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCounterConditionEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrCounterConditionEventCriteria > copy = rstl::make_ncrc_ptr< SLdrCounterConditionEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCounterConditionEventCriteria::Load(SLdrCounterConditionEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4aeb1e08:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCounterConditionEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCounterConditionEventCriteria::DeepCopyTo(const SLdrCounterConditionEventCriteria& from, SLdrCounterConditionEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrCounterConditionEventCriteria SLdrCounterConditionEventCriteria::MakeCopy(const SLdrCounterConditionEventCriteria& from) {
  SLdrCounterConditionEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCounterConditionEventCriteria);
