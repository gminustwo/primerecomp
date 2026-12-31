// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrConvergenceActionPayload.hpp"

SLdrConvergenceActionPayload::SLdrConvergenceActionPayload() {}

SLdrConvergenceActionPayload::~SLdrConvergenceActionPayload() {}

ETypedefInterfaceType SLdrConvergenceActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x4ce75ae1); }

void SLdrConvergenceActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrConvergenceActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrConvergenceActionPayload > copy = rstl::make_ncrc_ptr< SLdrConvergenceActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrConvergenceActionPayload::Load(SLdrConvergenceActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x81bed3b2:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrConvergenceActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x81bed3b2:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrConvergenceActionPayload::DeepCopyTo(const SLdrConvergenceActionPayload& from, SLdrConvergenceActionPayload& to) {
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
}

SLdrConvergenceActionPayload SLdrConvergenceActionPayload::MakeCopy(const SLdrConvergenceActionPayload& from) {
  SLdrConvergenceActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrConvergenceActionPayload);
