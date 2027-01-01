// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrConvergeCameraDataInput.hpp"

SLdrConvergeCameraDataInput::SLdrConvergeCameraDataInput() {}

SLdrConvergeCameraDataInput::~SLdrConvergeCameraDataInput() {}

ETypedefInterfaceType SLdrConvergeCameraDataInput::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb1503217); }

void SLdrConvergeCameraDataInput::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrConvergeCameraDataInput::Clone() const {
  rstl::ncrc_ptr< SLdrConvergeCameraDataInput > copy = rstl::make_ncrc_ptr< SLdrConvergeCameraDataInput >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrConvergeCameraDataInput::Load(SLdrConvergeCameraDataInput& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x671c2a2e:
      to.mInput = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x7e5d46ac:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrConvergeCameraDataInput::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x671c2a2e:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x7e5d46ac:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrConvergeCameraDataInput::DeepCopyTo(const SLdrConvergeCameraDataInput& from, SLdrConvergeCameraDataInput& to) {
  NScriptLoader::DeepCopy(from.mInput, to.mInput);
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
}

SLdrConvergeCameraDataInput SLdrConvergeCameraDataInput::MakeCopy(const SLdrConvergeCameraDataInput& from) {
  SLdrConvergeCameraDataInput copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrConvergeCameraDataInput);
