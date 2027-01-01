// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioSamplerProxy.hpp"

SLdrAudioSamplerProxy::SLdrAudioSamplerProxy()
: x8_(0)
, xc_(0)
, x10_(0)
, x14_(0)
, mAudioSamplerPositionSource(ELdrAudioSamplerPositionSource(0))
, x1c_(false) {}

SLdrAudioSamplerProxy::~SLdrAudioSamplerProxy() {}

void SLdrAudioSamplerProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioSamplerProxy::Load(SLdrAudioSamplerProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe7d8936c:
      to.x8_ = in.ReadUint32();
      break;
    case 0x49cf1929:
      to.xc_ = in.ReadUint32();
      break;
    case 0x37a1f560:
      to.x10_ = in.ReadUint32();
      break;
    case 0xbcf1f61e:
      to.x14_ = in.ReadUint32();
      break;
    case 0xf2adde71:
      to.mAudioSamplerPositionSource = LdrToEnum_AudioSamplerPositionSource(in);
      break;
    case 0x816b6e9c:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioSamplerProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioSamplerProxy::DeepCopyTo(const SLdrAudioSamplerProxy& from, SLdrAudioSamplerProxy& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.mAudioSamplerPositionSource = from.mAudioSamplerPositionSource;
  to.x1c_ = from.x1c_;
}

SLdrAudioSamplerProxy SLdrAudioSamplerProxy::MakeCopy(const SLdrAudioSamplerProxy& from) {
  SLdrAudioSamplerProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioSamplerProxy);
