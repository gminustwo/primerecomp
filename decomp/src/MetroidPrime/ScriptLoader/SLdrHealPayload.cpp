// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHealPayload.hpp"

SLdrHealPayload::SLdrHealPayload()
: x8_(0)
, xc_(0)
, x10_(false)
, x11_(false)
, x12_(false) {}

SLdrHealPayload::~SLdrHealPayload() {}

ETypedefInterfaceType SLdrHealPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xff642290); }

void SLdrHealPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrHealPayload::Clone() const {
  rstl::ncrc_ptr< SLdrHealPayload > copy = rstl::make_ncrc_ptr< SLdrHealPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrHealPayload::Load(SLdrHealPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfa916fca:
      to.x8_ = in.ReadUint32();
      break;
    case 0x6f1180ea:
      to.xc_ = in.ReadUint32();
      break;
    case 0xeb992bad:
      to.x10_ = in.ReadBool();
      break;
    case 0x4670f868:
      to.x11_ = in.ReadBool();
      break;
    case 0x1d6156c3:
      to.x12_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHealPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHealPayload::DeepCopyTo(const SLdrHealPayload& from, SLdrHealPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
  to.x12_ = from.x12_;
}

SLdrHealPayload SLdrHealPayload::MakeCopy(const SLdrHealPayload& from) {
  SLdrHealPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrHealPayload);
