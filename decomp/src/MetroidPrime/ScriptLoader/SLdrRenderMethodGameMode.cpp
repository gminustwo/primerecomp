// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderMethodGameMode.hpp"

SLdrRenderMethodGameMode::SLdrRenderMethodGameMode() {}

SLdrRenderMethodGameMode::~SLdrRenderMethodGameMode() {}

ETypedefInterfaceType SLdrRenderMethodGameMode::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x91f17031); }

void SLdrRenderMethodGameMode::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRenderMethodGameMode::Clone() const {
  rstl::ncrc_ptr< SLdrRenderMethodGameMode > copy = rstl::make_ncrc_ptr< SLdrRenderMethodGameMode >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRenderMethodGameMode::Load(SLdrRenderMethodGameMode& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6f3201b9:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderMethodGameMode::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6f3201b9:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderMethodGameMode::DeepCopyTo(const SLdrRenderMethodGameMode& from, SLdrRenderMethodGameMode& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrRenderMethodGameMode SLdrRenderMethodGameMode::MakeCopy(const SLdrRenderMethodGameMode& from) {
  SLdrRenderMethodGameMode copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRenderMethodGameMode);
