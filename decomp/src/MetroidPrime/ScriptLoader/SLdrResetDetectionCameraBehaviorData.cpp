// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrResetDetectionCameraBehaviorData.hpp"

SLdrResetDetectionCameraBehaviorData::SLdrResetDetectionCameraBehaviorData()
: mDistance(0.5f)
, mDetectNewTarget(false)
, mCheckOnScreen(false) {}

SLdrResetDetectionCameraBehaviorData::~SLdrResetDetectionCameraBehaviorData() {}

ETypedefInterfaceType SLdrResetDetectionCameraBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x28c6d69a); }

void SLdrResetDetectionCameraBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrResetDetectionCameraBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrResetDetectionCameraBehaviorData > copy = rstl::make_ncrc_ptr< SLdrResetDetectionCameraBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrResetDetectionCameraBehaviorData::Load(SLdrResetDetectionCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcc6c7350:
      to.mDistance = in.ReadReal32();
      break;
    case 0xd8be6fe1:
      to.mDetectNewTarget = in.ReadBool();
      break;
    case 0xa3f69626:
      to.mCheckOnScreen = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrResetDetectionCameraBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrResetDetectionCameraBehaviorData::DeepCopyTo(const SLdrResetDetectionCameraBehaviorData& from, SLdrResetDetectionCameraBehaviorData& to) {
  to.mDistance = from.mDistance;
  to.mDetectNewTarget = from.mDetectNewTarget;
  to.mCheckOnScreen = from.mCheckOnScreen;
}

SLdrResetDetectionCameraBehaviorData SLdrResetDetectionCameraBehaviorData::MakeCopy(const SLdrResetDetectionCameraBehaviorData& from) {
  SLdrResetDetectionCameraBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrResetDetectionCameraBehaviorData);
