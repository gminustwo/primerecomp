// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerDetectionObjectTypes.hpp"

SLdrTriggerDetectionObjectTypes::SLdrTriggerDetectionObjectTypes()
: mWatchedObject(false)
, mAi(false)
, mCamera(false)
, mProjectile(false)
, mPlayer(true)
, x5_(false)
, mPickup(false) {}

SLdrTriggerDetectionObjectTypes::~SLdrTriggerDetectionObjectTypes() {}

void SLdrTriggerDetectionObjectTypes::Load(SLdrTriggerDetectionObjectTypes& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd3c335e2:
      to.mWatchedObject = in.ReadBool();
      break;
    case 0x2201b0d4:
      to.mAi = in.ReadBool();
      break;
    case 0x8b2f7c8f:
      to.mCamera = in.ReadBool();
      break;
    case 0x46ac2521:
      to.mProjectile = in.ReadBool();
      break;
    case 0x32fd1ee2:
      to.mPlayer = in.ReadBool();
      break;
    case 0xf661c54d:
      to.x5_ = in.ReadBool();
      break;
    case 0x63f28ef0:
      to.mPickup = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerDetectionObjectTypes::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTriggerDetectionObjectTypes::DeepCopyTo(const SLdrTriggerDetectionObjectTypes& from, SLdrTriggerDetectionObjectTypes& to) {
  to.mWatchedObject = from.mWatchedObject;
  to.mAi = from.mAi;
  to.mCamera = from.mCamera;
  to.mProjectile = from.mProjectile;
  to.mPlayer = from.mPlayer;
  to.x5_ = from.x5_;
  to.mPickup = from.mPickup;
}

SLdrTriggerDetectionObjectTypes SLdrTriggerDetectionObjectTypes::MakeCopy(const SLdrTriggerDetectionObjectTypes& from) {
  SLdrTriggerDetectionObjectTypes copy;
  DeepCopyTo(from, copy);
  return copy;
}
