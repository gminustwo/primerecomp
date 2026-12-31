// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraLetterBox.hpp"

SLdrCameraLetterBox::SLdrCameraLetterBox()
: x8_(CColor4f(0.0f, 0.0f, 0.0f, 1.0f))
, x18_(6.0f)
, mEnableLetterboxTime(0.0f)
, mDisableLetterboxTime(0.0f)
, x24_(true)
, x25_(true) {}

SLdrCameraLetterBox::~SLdrCameraLetterBox() {}

void SLdrCameraLetterBox::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraLetterBox::Load(SLdrCameraLetterBox& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x948acfd1:
      to.x8_ = CColor4f(in);
      break;
    case 0x5ef945be:
      to.x18_ = in.ReadReal32();
      break;
    case 0x7ee07ea5:
      to.mEnableLetterboxTime = in.ReadReal32();
      break;
    case 0xc9b51b55:
      to.mDisableLetterboxTime = in.ReadReal32();
      break;
    case 0x81a44574:
      to.x24_ = in.ReadBool();
      break;
    case 0x5067dadc:
      to.x25_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraLetterBox::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraLetterBox::DeepCopyTo(const SLdrCameraLetterBox& from, SLdrCameraLetterBox& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.mEnableLetterboxTime = from.mEnableLetterboxTime;
  to.mDisableLetterboxTime = from.mDisableLetterboxTime;
  to.x24_ = from.x24_;
  to.x25_ = from.x25_;
}

SLdrCameraLetterBox SLdrCameraLetterBox::MakeCopy(const SLdrCameraLetterBox& from) {
  SLdrCameraLetterBox copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraLetterBox);
