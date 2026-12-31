// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWidgetStateActionPayload.hpp"

SLdrWidgetStateActionPayload::SLdrWidgetStateActionPayload()
: mUIWidgetState(ELdrUIWidgetState(0))
, xc_(false) {}

SLdrWidgetStateActionPayload::~SLdrWidgetStateActionPayload() {}

ETypedefInterfaceType SLdrWidgetStateActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x781cf6a7); }

void SLdrWidgetStateActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrWidgetStateActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrWidgetStateActionPayload > copy = rstl::make_ncrc_ptr< SLdrWidgetStateActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrWidgetStateActionPayload::Load(SLdrWidgetStateActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6668e057:
      to.mUIWidgetState = LdrToEnum_UIWidgetState(in);
      break;
    case 0xb2404b05:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWidgetStateActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWidgetStateActionPayload::DeepCopyTo(const SLdrWidgetStateActionPayload& from, SLdrWidgetStateActionPayload& to) {
  to.mUIWidgetState = from.mUIWidgetState;
  to.xc_ = from.xc_;
}

SLdrWidgetStateActionPayload SLdrWidgetStateActionPayload::MakeCopy(const SLdrWidgetStateActionPayload& from) {
  SLdrWidgetStateActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrWidgetStateActionPayload);
