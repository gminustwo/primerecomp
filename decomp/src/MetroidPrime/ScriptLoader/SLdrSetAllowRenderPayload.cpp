// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSetAllowRenderPayload.hpp"

SLdrSetAllowRenderPayload::SLdrSetAllowRenderPayload()
: x8_(false) {}

SLdrSetAllowRenderPayload::~SLdrSetAllowRenderPayload() {}

ETypedefInterfaceType SLdrSetAllowRenderPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd1975cf3); }

void SLdrSetAllowRenderPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSetAllowRenderPayload::Clone() const {
  rstl::ncrc_ptr< SLdrSetAllowRenderPayload > copy = rstl::make_ncrc_ptr< SLdrSetAllowRenderPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSetAllowRenderPayload::Load(SLdrSetAllowRenderPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeee4e615:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSetAllowRenderPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSetAllowRenderPayload::DeepCopyTo(const SLdrSetAllowRenderPayload& from, SLdrSetAllowRenderPayload& to) {
  to.x8_ = from.x8_;
}

SLdrSetAllowRenderPayload SLdrSetAllowRenderPayload::MakeCopy(const SLdrSetAllowRenderPayload& from) {
  SLdrSetAllowRenderPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSetAllowRenderPayload);
