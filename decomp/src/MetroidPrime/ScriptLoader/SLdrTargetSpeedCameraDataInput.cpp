// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSpeedCameraDataInput.hpp"

SLdrTargetSpeedCameraDataInput::SLdrTargetSpeedCameraDataInput()
: mHorizontal(true)
, mVertical(true)
, mAlongCamera(false) {}

SLdrTargetSpeedCameraDataInput::~SLdrTargetSpeedCameraDataInput() {}

ETypedefInterfaceType SLdrTargetSpeedCameraDataInput::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc1f9764f); }

void SLdrTargetSpeedCameraDataInput::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSpeedCameraDataInput::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSpeedCameraDataInput > copy = rstl::make_ncrc_ptr< SLdrTargetSpeedCameraDataInput >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSpeedCameraDataInput::Load(SLdrTargetSpeedCameraDataInput& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2a916a3e:
      to.mHorizontal = in.ReadBool();
      break;
    case 0x60a2bebb:
      to.mVertical = in.ReadBool();
      break;
    case 0x928ec7e7:
      to.mAlongCamera = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSpeedCameraDataInput::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetSpeedCameraDataInput::DeepCopyTo(const SLdrTargetSpeedCameraDataInput& from, SLdrTargetSpeedCameraDataInput& to) {
  to.mHorizontal = from.mHorizontal;
  to.mVertical = from.mVertical;
  to.mAlongCamera = from.mAlongCamera;
}

SLdrTargetSpeedCameraDataInput SLdrTargetSpeedCameraDataInput::MakeCopy(const SLdrTargetSpeedCameraDataInput& from) {
  SLdrTargetSpeedCameraDataInput copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSpeedCameraDataInput);
