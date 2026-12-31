// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCounterAdapterLogic_Health.hpp"

SLdrCounterAdapterLogic_Health::SLdrCounterAdapterLogic_Health() {}

SLdrCounterAdapterLogic_Health::~SLdrCounterAdapterLogic_Health() {}

ETypedefInterfaceType SLdrCounterAdapterLogic_Health::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9516c419); }

void SLdrCounterAdapterLogic_Health::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCounterAdapterLogic_Health::Clone() const {
  rstl::ncrc_ptr< SLdrCounterAdapterLogic_Health > copy = rstl::make_ncrc_ptr< SLdrCounterAdapterLogic_Health >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCounterAdapterLogic_Health::Load(SLdrCounterAdapterLogic_Health& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCounterAdapterLogic_Health::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCounterAdapterLogic_Health::DeepCopyTo(const SLdrCounterAdapterLogic_Health& from, SLdrCounterAdapterLogic_Health& to) {
}

SLdrCounterAdapterLogic_Health SLdrCounterAdapterLogic_Health::MakeCopy(const SLdrCounterAdapterLogic_Health& from) {
  SLdrCounterAdapterLogic_Health copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCounterAdapterLogic_Health);
