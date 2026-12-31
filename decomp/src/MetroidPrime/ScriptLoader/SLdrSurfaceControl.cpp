// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSurfaceControl.hpp"

SLdrSurfaceControl::SLdrSurfaceControl() {}

SLdrSurfaceControl::~SLdrSurfaceControl() {}

void SLdrSurfaceControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSurfaceControl::Load(SLdrSurfaceControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc90670e4:
      to.mSurface = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSurfaceControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc90670e4:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSurfaceControl::DeepCopyTo(const SLdrSurfaceControl& from, SLdrSurfaceControl& to) {
  NScriptLoader::DeepCopy(from.mSurface, to.mSurface);
}

SLdrSurfaceControl SLdrSurfaceControl::MakeCopy(const SLdrSurfaceControl& from) {
  SLdrSurfaceControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSurfaceControl);
