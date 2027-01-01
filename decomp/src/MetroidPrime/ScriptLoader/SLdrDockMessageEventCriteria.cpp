// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDockMessageEventCriteria.hpp"

SLdrDockMessageEventCriteria::SLdrDockMessageEventCriteria()
: x8_(CDataEnumValue::Invalid()) {}

SLdrDockMessageEventCriteria::~SLdrDockMessageEventCriteria() {}

ETypedefInterfaceType SLdrDockMessageEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8a70d4c9); }

void SLdrDockMessageEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDockMessageEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrDockMessageEventCriteria > copy = rstl::make_ncrc_ptr< SLdrDockMessageEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDockMessageEventCriteria::Load(SLdrDockMessageEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8fe8ceac:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDockMessageEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDockMessageEventCriteria::DeepCopyTo(const SLdrDockMessageEventCriteria& from, SLdrDockMessageEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrDockMessageEventCriteria SLdrDockMessageEventCriteria::MakeCopy(const SLdrDockMessageEventCriteria& from) {
  SLdrDockMessageEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDockMessageEventCriteria);
