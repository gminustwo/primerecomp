// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRectangle.hpp"

SLdrRectangle::SLdrRectangle()
: x8_(1.0f)
, xc_(1.0f) {}

SLdrRectangle::~SLdrRectangle() {}

ETypedefInterfaceType SLdrRectangle::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1d8fdce1); }

void SLdrRectangle::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRectangle::Clone() const {
  rstl::ncrc_ptr< SLdrRectangle > copy = rstl::make_ncrc_ptr< SLdrRectangle >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRectangle::Load(SLdrRectangle& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5794204e:
      to.x8_ = in.ReadReal32();
      break;
    case 0x72103d5e:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRectangle::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRectangle::DeepCopyTo(const SLdrRectangle& from, SLdrRectangle& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrRectangle SLdrRectangle::MakeCopy(const SLdrRectangle& from) {
  SLdrRectangle copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRectangle);
