// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAccumulatedTimeCameraDataInput.hpp"

SLdrAccumulatedTimeCameraDataInput::SLdrAccumulatedTimeCameraDataInput()
: mMaxTime(0.0f)
, mLoop(false) {}

SLdrAccumulatedTimeCameraDataInput::~SLdrAccumulatedTimeCameraDataInput() {}

ETypedefInterfaceType SLdrAccumulatedTimeCameraDataInput::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2783fb7f); }

void SLdrAccumulatedTimeCameraDataInput::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAccumulatedTimeCameraDataInput::Clone() const {
  rstl::ncrc_ptr< SLdrAccumulatedTimeCameraDataInput > copy = rstl::make_ncrc_ptr< SLdrAccumulatedTimeCameraDataInput >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAccumulatedTimeCameraDataInput::Load(SLdrAccumulatedTimeCameraDataInput& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaaf264f4:
      to.mMaxTime = in.ReadReal32();
      break;
    case 0x7c120de8:
      to.mLoop = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAccumulatedTimeCameraDataInput::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAccumulatedTimeCameraDataInput::DeepCopyTo(const SLdrAccumulatedTimeCameraDataInput& from, SLdrAccumulatedTimeCameraDataInput& to) {
  to.mMaxTime = from.mMaxTime;
  to.mLoop = from.mLoop;
}

SLdrAccumulatedTimeCameraDataInput SLdrAccumulatedTimeCameraDataInput::MakeCopy(const SLdrAccumulatedTimeCameraDataInput& from) {
  SLdrAccumulatedTimeCameraDataInput copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAccumulatedTimeCameraDataInput);
