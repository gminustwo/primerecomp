// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCinematicCameraSettings.hpp"

SLdrCinematicCameraSettings::SLdrCinematicCameraSettings()
: x68_(1e+01f)
, x6c_(true)
, x6d_(false)
, x6e_(true)
, x6f_(false)
, x70_(false)
, x71_(false)
, x72_(false)
, x73_(false)
, x74_(true)
, x75_(false) {}

SLdrCinematicCameraSettings::~SLdrCinematicCameraSettings() {}

void SLdrCinematicCameraSettings::Load(SLdrCinematicCameraSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x73371078:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    case 0x6005cccd:
      to.x68_ = in.ReadReal32();
      break;
    case 0x2b9f834d:
      to.x6c_ = in.ReadBool();
      break;
    case 0xe0f823fc:
      to.x6d_ = in.ReadBool();
      break;
    case 0x1af20994:
      to.x6e_ = in.ReadBool();
      break;
    case 0xb066904c:
      to.x6f_ = in.ReadBool();
      break;
    case 0x628bd43b:
      to.x70_ = in.ReadBool();
      break;
    case 0x69d6e80b:
      to.x71_ = in.ReadBool();
      break;
    case 0x509a6312:
      to.x72_ = in.ReadBool();
      break;
    case 0x13818a9f:
      to.x73_ = in.ReadBool();
      break;
    case 0xa1f143a6:
      to.x74_ = in.ReadBool();
      break;
    case 0x03ff9143:
      to.x75_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCinematicCameraSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x73371078:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCinematicCameraSettings::DeepCopyTo(const SLdrCinematicCameraSettings& from, SLdrCinematicCameraSettings& to) {
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
  to.x6d_ = from.x6d_;
  to.x6e_ = from.x6e_;
  to.x6f_ = from.x6f_;
  to.x70_ = from.x70_;
  to.x71_ = from.x71_;
  to.x72_ = from.x72_;
  to.x73_ = from.x73_;
  to.x74_ = from.x74_;
  to.x75_ = from.x75_;
}

SLdrCinematicCameraSettings SLdrCinematicCameraSettings::MakeCopy(const SLdrCinematicCameraSettings& from) {
  SLdrCinematicCameraSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
