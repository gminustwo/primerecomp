// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrApplyDamageAlongPathActionPayload.hpp"

SLdrApplyDamageAlongPathActionPayload::SLdrApplyDamageAlongPathActionPayload()
: x8_(2e+02f)
, mSplineAdvancementDirection(ELdrSplineAdvancementDirection(1)) {}

SLdrApplyDamageAlongPathActionPayload::~SLdrApplyDamageAlongPathActionPayload() {}

ETypedefInterfaceType SLdrApplyDamageAlongPathActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6afe5850); }

void SLdrApplyDamageAlongPathActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrApplyDamageAlongPathActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrApplyDamageAlongPathActionPayload > copy = rstl::make_ncrc_ptr< SLdrApplyDamageAlongPathActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrApplyDamageAlongPathActionPayload::Load(SLdrApplyDamageAlongPathActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x210ec99d:
      to.x8_ = in.ReadReal32();
      break;
    case 0x80f0d633:
      to.mSplineAdvancementDirection = LdrToEnum_SplineAdvancementDirection(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrApplyDamageAlongPathActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrApplyDamageAlongPathActionPayload::DeepCopyTo(const SLdrApplyDamageAlongPathActionPayload& from, SLdrApplyDamageAlongPathActionPayload& to) {
  to.x8_ = from.x8_;
  to.mSplineAdvancementDirection = from.mSplineAdvancementDirection;
}

SLdrApplyDamageAlongPathActionPayload SLdrApplyDamageAlongPathActionPayload::MakeCopy(const SLdrApplyDamageAlongPathActionPayload& from) {
  SLdrApplyDamageAlongPathActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrApplyDamageAlongPathActionPayload);
