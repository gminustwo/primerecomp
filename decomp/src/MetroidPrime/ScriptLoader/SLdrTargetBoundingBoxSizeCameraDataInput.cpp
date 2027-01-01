// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetBoundingBoxSizeCameraDataInput.hpp"

SLdrTargetBoundingBoxSizeCameraDataInput::SLdrTargetBoundingBoxSizeCameraDataInput()
: mUseWidth(true)
, mUseHeight(true)
, mScaleByAspectRatio(true) {}

SLdrTargetBoundingBoxSizeCameraDataInput::~SLdrTargetBoundingBoxSizeCameraDataInput() {}

ETypedefInterfaceType SLdrTargetBoundingBoxSizeCameraDataInput::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8633a644); }

void SLdrTargetBoundingBoxSizeCameraDataInput::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetBoundingBoxSizeCameraDataInput::Clone() const {
  rstl::ncrc_ptr< SLdrTargetBoundingBoxSizeCameraDataInput > copy = rstl::make_ncrc_ptr< SLdrTargetBoundingBoxSizeCameraDataInput >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetBoundingBoxSizeCameraDataInput::Load(SLdrTargetBoundingBoxSizeCameraDataInput& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3cb545e3:
      to.mUseWidth = in.ReadBool();
      break;
    case 0x75bc1920:
      to.mUseHeight = in.ReadBool();
      break;
    case 0xfeaf5364:
      to.mScaleByAspectRatio = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetBoundingBoxSizeCameraDataInput::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetBoundingBoxSizeCameraDataInput::DeepCopyTo(const SLdrTargetBoundingBoxSizeCameraDataInput& from, SLdrTargetBoundingBoxSizeCameraDataInput& to) {
  to.mUseWidth = from.mUseWidth;
  to.mUseHeight = from.mUseHeight;
  to.mScaleByAspectRatio = from.mScaleByAspectRatio;
}

SLdrTargetBoundingBoxSizeCameraDataInput SLdrTargetBoundingBoxSizeCameraDataInput::MakeCopy(const SLdrTargetBoundingBoxSizeCameraDataInput& from) {
  SLdrTargetBoundingBoxSizeCameraDataInput copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetBoundingBoxSizeCameraDataInput);
