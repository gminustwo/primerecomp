// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCircle.hpp"

SLdrCircle::SLdrCircle()
: x8_(1.0f)
, xc_(0) {}

SLdrCircle::~SLdrCircle() {}

ETypedefInterfaceType SLdrCircle::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfd5cf041); }

void SLdrCircle::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCircle::Clone() const {
  rstl::ncrc_ptr< SLdrCircle > copy = rstl::make_ncrc_ptr< SLdrCircle >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCircle::Load(SLdrCircle& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe25ff5c0:
      to.x8_ = in.ReadReal32();
      break;
    case 0x307e8242:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCircle::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCircle::DeepCopyTo(const SLdrCircle& from, SLdrCircle& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrCircle SLdrCircle::MakeCopy(const SLdrCircle& from) {
  SLdrCircle copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCircle);
