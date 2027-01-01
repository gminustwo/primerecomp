// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealEventCriteria.hpp"

SLdrRealEventCriteria::SLdrRealEventCriteria()
: x8_(0) {}

SLdrRealEventCriteria::~SLdrRealEventCriteria() {}

ETypedefInterfaceType SLdrRealEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x72268f18); }

void SLdrRealEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRealEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrRealEventCriteria > copy = rstl::make_ncrc_ptr< SLdrRealEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRealEventCriteria::Load(SLdrRealEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe705c17a:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRealEventCriteria::DeepCopyTo(const SLdrRealEventCriteria& from, SLdrRealEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrRealEventCriteria SLdrRealEventCriteria::MakeCopy(const SLdrRealEventCriteria& from) {
  SLdrRealEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRealEventCriteria);
