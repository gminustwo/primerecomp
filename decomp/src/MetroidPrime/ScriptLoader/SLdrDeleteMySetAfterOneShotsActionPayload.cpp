// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDeleteMySetAfterOneShotsActionPayload.hpp"

SLdrDeleteMySetAfterOneShotsActionPayload::SLdrDeleteMySetAfterOneShotsActionPayload()
: x8_(false) {}

SLdrDeleteMySetAfterOneShotsActionPayload::~SLdrDeleteMySetAfterOneShotsActionPayload() {}

ETypedefInterfaceType SLdrDeleteMySetAfterOneShotsActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x961dd741); }

void SLdrDeleteMySetAfterOneShotsActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDeleteMySetAfterOneShotsActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrDeleteMySetAfterOneShotsActionPayload > copy = rstl::make_ncrc_ptr< SLdrDeleteMySetAfterOneShotsActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDeleteMySetAfterOneShotsActionPayload::Load(SLdrDeleteMySetAfterOneShotsActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa7ff384f:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDeleteMySetAfterOneShotsActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDeleteMySetAfterOneShotsActionPayload::DeepCopyTo(const SLdrDeleteMySetAfterOneShotsActionPayload& from, SLdrDeleteMySetAfterOneShotsActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrDeleteMySetAfterOneShotsActionPayload SLdrDeleteMySetAfterOneShotsActionPayload::MakeCopy(const SLdrDeleteMySetAfterOneShotsActionPayload& from) {
  SLdrDeleteMySetAfterOneShotsActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDeleteMySetAfterOneShotsActionPayload);
