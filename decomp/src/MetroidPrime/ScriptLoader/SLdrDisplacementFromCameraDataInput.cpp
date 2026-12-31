// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDisplacementFromCameraDataInput.hpp"

SLdrDisplacementFromCameraDataInput::SLdrDisplacementFromCameraDataInput()
: mFrom(ELdrCameraDataInputPositionType(1))
, mTo(ELdrCameraDataInputPositionType(1))
, mCameraDataInputDisplacementType(ELdrCameraDataInputDisplacementType(0)) {}

SLdrDisplacementFromCameraDataInput::~SLdrDisplacementFromCameraDataInput() {}

ETypedefInterfaceType SLdrDisplacementFromCameraDataInput::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb4f0a604); }

void SLdrDisplacementFromCameraDataInput::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDisplacementFromCameraDataInput::Clone() const {
  rstl::ncrc_ptr< SLdrDisplacementFromCameraDataInput > copy = rstl::make_ncrc_ptr< SLdrDisplacementFromCameraDataInput >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDisplacementFromCameraDataInput::Load(SLdrDisplacementFromCameraDataInput& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe9558211:
      to.mFrom = LdrToEnum_CameraDataInputPositionType(in);
      break;
    case 0xa651b3ea:
      to.mTo = LdrToEnum_CameraDataInputPositionType(in);
      break;
    case 0x9c961a62:
      to.mCameraDataInputDisplacementType = LdrToEnum_CameraDataInputDisplacementType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDisplacementFromCameraDataInput::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDisplacementFromCameraDataInput::DeepCopyTo(const SLdrDisplacementFromCameraDataInput& from, SLdrDisplacementFromCameraDataInput& to) {
  to.mFrom = from.mFrom;
  to.mTo = from.mTo;
  to.mCameraDataInputDisplacementType = from.mCameraDataInputDisplacementType;
}

SLdrDisplacementFromCameraDataInput SLdrDisplacementFromCameraDataInput::MakeCopy(const SLdrDisplacementFromCameraDataInput& from) {
  SLdrDisplacementFromCameraDataInput copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDisplacementFromCameraDataInput);
