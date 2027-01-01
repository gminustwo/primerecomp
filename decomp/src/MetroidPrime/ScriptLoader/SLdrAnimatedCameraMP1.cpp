// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraMP1.hpp"

SLdrAnimatedCameraMP1::SLdrAnimatedCameraMP1()
: x18_(2.0f)
, x1c_(2.0f)
, x20_(0.25f)
, x24_(1.0f)
, x28_(false)
, x29_(false)
, x2a_(false) {}

SLdrAnimatedCameraMP1::~SLdrAnimatedCameraMP1() {}

void SLdrAnimatedCameraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimatedCameraMP1::Load(SLdrAnimatedCameraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x910b5526:
      to.x8_ = NScriptLoader::LoadTypedef< SLdrAnimatedCameraBehaviorData >(in, context);
      break;
    case 0xaaf68b6e:
      to.x18_ = in.ReadReal32();
      break;
    case 0x77a60362:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x277f9b6b:
      to.x20_ = in.ReadReal32();
      break;
    case 0xf2d2fc10:
      to.x24_ = in.ReadReal32();
      break;
    case 0xf19b7250:
      to.x28_ = in.ReadBool();
      break;
    case 0xce6ee43a:
      to.x29_ = in.ReadBool();
      break;
    case 0x688a33c3:
      to.x2a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimatedCameraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x910b5526:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimatedCameraMP1::DeepCopyTo(const SLdrAnimatedCameraMP1& from, SLdrAnimatedCameraMP1& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x29_ = from.x29_;
  to.x2a_ = from.x2a_;
}

SLdrAnimatedCameraMP1 SLdrAnimatedCameraMP1::MakeCopy(const SLdrAnimatedCameraMP1& from) {
  SLdrAnimatedCameraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimatedCameraMP1);
