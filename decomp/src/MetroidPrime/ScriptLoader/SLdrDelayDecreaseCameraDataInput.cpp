// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDelayDecreaseCameraDataInput.hpp"

SLdrDelayDecreaseCameraDataInput::SLdrDelayDecreaseCameraDataInput()
: mDelay(0.0f)
, mResetDelayOnIncrease(false) {}

SLdrDelayDecreaseCameraDataInput::~SLdrDelayDecreaseCameraDataInput() {}

ETypedefInterfaceType SLdrDelayDecreaseCameraDataInput::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xeb849ee6); }

void SLdrDelayDecreaseCameraDataInput::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDelayDecreaseCameraDataInput::Clone() const {
  rstl::ncrc_ptr< SLdrDelayDecreaseCameraDataInput > copy = rstl::make_ncrc_ptr< SLdrDelayDecreaseCameraDataInput >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDelayDecreaseCameraDataInput::Load(SLdrDelayDecreaseCameraDataInput& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdd9598f7:
      to.mInput = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xc61f6c3b:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x1c1e645e:
      to.mDelay = in.ReadReal32();
      break;
    case 0x36c8f489:
      to.mResetDelayOnIncrease = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDelayDecreaseCameraDataInput::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdd9598f7:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xc61f6c3b:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDelayDecreaseCameraDataInput::DeepCopyTo(const SLdrDelayDecreaseCameraDataInput& from, SLdrDelayDecreaseCameraDataInput& to) {
  NScriptLoader::DeepCopy(from.mInput, to.mInput);
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mDelay = from.mDelay;
  to.mResetDelayOnIncrease = from.mResetDelayOnIncrease;
}

SLdrDelayDecreaseCameraDataInput SLdrDelayDecreaseCameraDataInput::MakeCopy(const SLdrDelayDecreaseCameraDataInput& from) {
  SLdrDelayDecreaseCameraDataInput copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDelayDecreaseCameraDataInput);
