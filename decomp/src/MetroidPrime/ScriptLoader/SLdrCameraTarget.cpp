// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraTarget.hpp"

SLdrCameraTarget::SLdrCameraTarget()
: mLocatorName(rstl::string_l(""))
, mCameraTargetPriority(ELdrCameraTargetPriority(3))
, mActive(false)
, mUseBoundsShape(false)
, mUseMovementHeading(false) {}

SLdrCameraTarget::~SLdrCameraTarget() {}

void SLdrCameraTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraTarget::Load(SLdrCameraTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc006a4ae:
      to.mLocatorName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x8d08b8fd:
      to.mBoundsShape = NScriptLoader::LoadTypedef< SLdrAABoxShapeData >(in, context);
      break;
    case 0x19daa432:
      to.mCameraTargetPriority = LdrToEnum_CameraTargetPriority(in);
      break;
    case 0x577d9b50:
      to.mActive = in.ReadBool();
      break;
    case 0x657331fe:
      to.mUseBoundsShape = in.ReadBool();
      break;
    case 0x3567ecf7:
      to.mUseMovementHeading = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8d08b8fd:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraTarget::DeepCopyTo(const SLdrCameraTarget& from, SLdrCameraTarget& to) {
  NScriptLoader::DeepCopy(from.mLocatorName, to.mLocatorName);
  NScriptLoader::DeepCopy(from.mBoundsShape, to.mBoundsShape);
  to.mCameraTargetPriority = from.mCameraTargetPriority;
  to.mActive = from.mActive;
  to.mUseBoundsShape = from.mUseBoundsShape;
  to.mUseMovementHeading = from.mUseMovementHeading;
}

SLdrCameraTarget SLdrCameraTarget::MakeCopy(const SLdrCameraTarget& from) {
  SLdrCameraTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraTarget);
