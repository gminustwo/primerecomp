// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraFilter.hpp"

SLdrCameraFilter::SLdrCameraFilter()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x18_(CObjectId::Invalid())
, mCameraFilterType(ELdrCameraFilterType(4))
, mEnableFilterTime(0.0f)
, mDisableFilterTime(0.0f)
, x34_(true)
, x35_(true) {}

SLdrCameraFilter::~SLdrCameraFilter() {}

void SLdrCameraFilter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraFilter::Load(SLdrCameraFilter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x094a13b4:
      to.x8_ = CColor4f(in);
      break;
    case 0xdac40cd0:
      to.x18_ = CObjectId(in);
      break;
    case 0x8173e4cd:
      to.mCameraFilterType = LdrToEnum_CameraFilterType(in);
      break;
    case 0xb454c648:
      to.mEnableFilterTime = in.ReadReal32();
      break;
    case 0xc622c7a4:
      to.mDisableFilterTime = in.ReadReal32();
      break;
    case 0x3407450d:
      to.x34_ = in.ReadBool();
      break;
    case 0x835200b9:
      to.x35_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraFilter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraFilter::DeepCopyTo(const SLdrCameraFilter& from, SLdrCameraFilter& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.mCameraFilterType = from.mCameraFilterType;
  to.mEnableFilterTime = from.mEnableFilterTime;
  to.mDisableFilterTime = from.mDisableFilterTime;
  to.x34_ = from.x34_;
  to.x35_ = from.x35_;
}

SLdrCameraFilter SLdrCameraFilter::MakeCopy(const SLdrCameraFilter& from) {
  SLdrCameraFilter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraFilter);
