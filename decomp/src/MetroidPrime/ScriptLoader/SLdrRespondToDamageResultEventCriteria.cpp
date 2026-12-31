// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRespondToDamageResultEventCriteria.hpp"

SLdrRespondToDamageResultEventCriteria::SLdrRespondToDamageResultEventCriteria()
: mDamageResult(ELdrDamageResult(0))
, xc_(true) {}

SLdrRespondToDamageResultEventCriteria::~SLdrRespondToDamageResultEventCriteria() {}

ETypedefInterfaceType SLdrRespondToDamageResultEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc2f99479); }

void SLdrRespondToDamageResultEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRespondToDamageResultEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrRespondToDamageResultEventCriteria > copy = rstl::make_ncrc_ptr< SLdrRespondToDamageResultEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRespondToDamageResultEventCriteria::Load(SLdrRespondToDamageResultEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x24d5a3a0:
      to.mDamageResult = LdrToEnum_DamageResult(in);
      break;
    case 0x28361bd2:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRespondToDamageResultEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRespondToDamageResultEventCriteria::DeepCopyTo(const SLdrRespondToDamageResultEventCriteria& from, SLdrRespondToDamageResultEventCriteria& to) {
  to.mDamageResult = from.mDamageResult;
  to.xc_ = from.xc_;
}

SLdrRespondToDamageResultEventCriteria SLdrRespondToDamageResultEventCriteria::MakeCopy(const SLdrRespondToDamageResultEventCriteria& from) {
  SLdrRespondToDamageResultEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRespondToDamageResultEventCriteria);
