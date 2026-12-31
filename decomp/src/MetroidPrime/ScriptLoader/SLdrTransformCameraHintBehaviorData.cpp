// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTransformCameraHintBehaviorData.hpp"

SLdrTransformCameraHintBehaviorData::SLdrTransformCameraHintBehaviorData()
: mAdoptPosition(false)
, mAdoptOrientation(false) {}

SLdrTransformCameraHintBehaviorData::~SLdrTransformCameraHintBehaviorData() {}

ETypedefInterfaceType SLdrTransformCameraHintBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x74f8410a); }

void SLdrTransformCameraHintBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTransformCameraHintBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrTransformCameraHintBehaviorData > copy = rstl::make_ncrc_ptr< SLdrTransformCameraHintBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTransformCameraHintBehaviorData::Load(SLdrTransformCameraHintBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x27bc3778:
      to.mAdoptPosition = in.ReadBool();
      break;
    case 0x0e75f616:
      to.mAdoptOrientation = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTransformCameraHintBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTransformCameraHintBehaviorData::DeepCopyTo(const SLdrTransformCameraHintBehaviorData& from, SLdrTransformCameraHintBehaviorData& to) {
  to.mAdoptPosition = from.mAdoptPosition;
  to.mAdoptOrientation = from.mAdoptOrientation;
}

SLdrTransformCameraHintBehaviorData SLdrTransformCameraHintBehaviorData::MakeCopy(const SLdrTransformCameraHintBehaviorData& from) {
  SLdrTransformCameraHintBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTransformCameraHintBehaviorData);
