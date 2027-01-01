// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerMorphBallStateMP1EventCriteria.hpp"

SLdrPlayerMorphBallStateMP1EventCriteria::SLdrPlayerMorphBallStateMP1EventCriteria()
: mPlayerMorphBallStateMP1(ELdrPlayerMorphBallStateMP1(0)) {}

SLdrPlayerMorphBallStateMP1EventCriteria::~SLdrPlayerMorphBallStateMP1EventCriteria() {}

ETypedefInterfaceType SLdrPlayerMorphBallStateMP1EventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfd382654); }

void SLdrPlayerMorphBallStateMP1EventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPlayerMorphBallStateMP1EventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrPlayerMorphBallStateMP1EventCriteria > copy = rstl::make_ncrc_ptr< SLdrPlayerMorphBallStateMP1EventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPlayerMorphBallStateMP1EventCriteria::Load(SLdrPlayerMorphBallStateMP1EventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8c48290:
      to.mPlayerMorphBallStateMP1 = LdrToEnum_PlayerMorphBallStateMP1(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerMorphBallStateMP1EventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerMorphBallStateMP1EventCriteria::DeepCopyTo(const SLdrPlayerMorphBallStateMP1EventCriteria& from, SLdrPlayerMorphBallStateMP1EventCriteria& to) {
  to.mPlayerMorphBallStateMP1 = from.mPlayerMorphBallStateMP1;
}

SLdrPlayerMorphBallStateMP1EventCriteria SLdrPlayerMorphBallStateMP1EventCriteria::MakeCopy(const SLdrPlayerMorphBallStateMP1EventCriteria& from) {
  SLdrPlayerMorphBallStateMP1EventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPlayerMorphBallStateMP1EventCriteria);
