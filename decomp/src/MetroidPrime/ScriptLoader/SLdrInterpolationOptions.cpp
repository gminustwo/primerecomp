// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInterpolationOptions.hpp"

SLdrInterpolationOptions::SLdrInterpolationOptions()
: x0_(1e+02f)
, x4_(135.0f)
, x8_(true)
, x9_(false)
, xa_(false)
, xb_(false)
, xc_(false)
, xd_(false)
, xe_(false)
, xf_(false) {}

SLdrInterpolationOptions::~SLdrInterpolationOptions() {}

void SLdrInterpolationOptions::Load(SLdrInterpolationOptions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc743a088:
      to.x0_ = in.ReadReal32();
      break;
    case 0x3a563699:
      to.x4_ = in.ReadReal32();
      break;
    case 0x1bdac22e:
      to.x8_ = in.ReadBool();
      break;
    case 0x9757c8f5:
      to.x9_ = in.ReadBool();
      break;
    case 0xc6023d4f:
      to.xa_ = in.ReadBool();
      break;
    case 0xbf385824:
      to.xb_ = in.ReadBool();
      break;
    case 0xe63fd530:
      to.xc_ = in.ReadBool();
      break;
    case 0x40da8304:
      to.xd_ = in.ReadBool();
      break;
    case 0xfa45672d:
      to.xe_ = in.ReadBool();
      break;
    case 0xb6809a3d:
      to.xf_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInterpolationOptions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInterpolationOptions::DeepCopyTo(const SLdrInterpolationOptions& from, SLdrInterpolationOptions& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
  to.xb_ = from.xb_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
  to.xe_ = from.xe_;
  to.xf_ = from.xf_;
}

SLdrInterpolationOptions SLdrInterpolationOptions::MakeCopy(const SLdrInterpolationOptions& from) {
  SLdrInterpolationOptions copy;
  DeepCopyTo(from, copy);
  return copy;
}
