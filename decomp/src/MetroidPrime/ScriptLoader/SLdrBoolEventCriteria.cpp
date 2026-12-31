// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBoolEventCriteria.hpp"

SLdrBoolEventCriteria::SLdrBoolEventCriteria()
: x8_(false) {}

SLdrBoolEventCriteria::~SLdrBoolEventCriteria() {}

ETypedefInterfaceType SLdrBoolEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbcb6fefa); }

void SLdrBoolEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrBoolEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrBoolEventCriteria > copy = rstl::make_ncrc_ptr< SLdrBoolEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrBoolEventCriteria::Load(SLdrBoolEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf3dfae7d:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBoolEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBoolEventCriteria::DeepCopyTo(const SLdrBoolEventCriteria& from, SLdrBoolEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrBoolEventCriteria SLdrBoolEventCriteria::MakeCopy(const SLdrBoolEventCriteria& from) {
  SLdrBoolEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrBoolEventCriteria);
