// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFog.hpp"

SLdrVolumetricFog::SLdrVolumetricFog()
: x8_(CColor4f(0.0f, 0.0f, 0.0f, 1.0f))
, x18_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x7c_(2.5e+02f)
, x80_(0.01f)
, x84_(2e+01f)
, x88_(1.0f)
, x8c_(1.0f)
, x90_(3.4028235e+37f)
, x94_(1.0f)
, x98_(1.0f)
, x9c_(0.95f)
, xa0_(false) {}

SLdrVolumetricFog::~SLdrVolumetricFog() {}

void SLdrVolumetricFog::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrVolumetricFog::Load(SLdrVolumetricFog& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdac710d4:
      to.x8_ = CColor4f(in);
      break;
    case 0x3029e6aa:
      to.x18_ = CColor4f(in);
      break;
    case 0x7bc5ef27:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xac68c5ae:
      SLdrVolumetricFogAttenuation::Load(to.mVolumetricFogAttenuation, in, context);
      break;
    case 0x8efd902b:
      SLdrVolumetricFogWind::Load(to.mVolumetricFogWind, in, context);
      break;
    case 0xf259966e:
      to.x7c_ = in.ReadReal32();
      break;
    case 0x33cd9d58:
      to.x80_ = in.ReadReal32();
      break;
    case 0x9c1e9f8f:
      to.x84_ = in.ReadReal32();
      break;
    case 0xbf9b3481:
      to.x88_ = in.ReadReal32();
      break;
    case 0xe020e7c4:
      to.x8c_ = in.ReadReal32();
      break;
    case 0x2074d13d:
      to.x90_ = in.ReadReal32();
      break;
    case 0x22096751:
      to.x94_ = in.ReadReal32();
      break;
    case 0x95e259b4:
      to.x98_ = in.ReadReal32();
      break;
    case 0xdd36a237:
      to.x9c_ = in.ReadReal32();
      break;
    case 0xe3b56cab:
      to.xa0_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFog::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7bc5ef27:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xac68c5ae:
      size += SLdrVolumetricFogAttenuation::CalculateAllocatedMemorySize(in);
      break;
    case 0x8efd902b:
      size += SLdrVolumetricFogWind::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrVolumetricFog::DeepCopyTo(const SLdrVolumetricFog& from, SLdrVolumetricFog& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.mSpline = from.mSpline;
  SLdrVolumetricFogAttenuation::DeepCopyTo(from.mVolumetricFogAttenuation, to.mVolumetricFogAttenuation);
  SLdrVolumetricFogWind::DeepCopyTo(from.mVolumetricFogWind, to.mVolumetricFogWind);
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
  to.xa0_ = from.xa0_;
}

SLdrVolumetricFog SLdrVolumetricFog::MakeCopy(const SLdrVolumetricFog& from) {
  SLdrVolumetricFog copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrVolumetricFog);
