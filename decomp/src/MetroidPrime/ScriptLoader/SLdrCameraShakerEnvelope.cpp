// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraShakerEnvelope.hpp"

SLdrCameraShakerEnvelope::SLdrCameraShakerEnvelope()
: mCameraShakeShape(ELdrCameraShakeShape(0)) {}

SLdrCameraShakerEnvelope::~SLdrCameraShakerEnvelope() {}

void SLdrCameraShakerEnvelope::Load(SLdrCameraShakerEnvelope& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1c88abb2:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x74dfe6d6:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x56128db7:
      to.mCameraShakeShape = LdrToEnum_CameraShakeShape(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraShakerEnvelope::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1c88abb2:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x74dfe6d6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraShakerEnvelope::DeepCopyTo(const SLdrCameraShakerEnvelope& from, SLdrCameraShakerEnvelope& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.mCameraShakeShape = from.mCameraShakeShape;
}

SLdrCameraShakerEnvelope SLdrCameraShakerEnvelope::MakeCopy(const SLdrCameraShakerEnvelope& from) {
  SLdrCameraShakerEnvelope copy;
  DeepCopyTo(from, copy);
  return copy;
}
