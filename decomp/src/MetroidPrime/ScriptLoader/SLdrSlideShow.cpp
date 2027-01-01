// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSlideShow.hpp"

SLdrSlideShow::SLdrSlideShow()
: x30_(CVector3f(0.0f, 0.0f, -5.0f))
, x3c_(0)
, x40_(0)
, x44_(false)
, x45_(false) {}

SLdrSlideShow::~SLdrSlideShow() {}

void SLdrSlideShow::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSlideShow::Load(SLdrSlideShow& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b5fbae1:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0xa3ae3109:
      to.x30_ = CVector3f(in);
      break;
    case 0x444f6e8b:
      to.x3c_ = in.ReadUint32();
      break;
    case 0x97d59c6a:
      to.x40_ = in.ReadUint32();
      break;
    case 0x0c9f49ba:
      to.x44_ = in.ReadBool();
      break;
    case 0xec52467a:
      to.x45_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSlideShow::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b5fbae1:
      NScriptLoader::AddListSize< SLdrSlideShowFrame >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSlideShow::DeepCopyTo(const SLdrSlideShow& from, SLdrSlideShow& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x45_ = from.x45_;
}

SLdrSlideShow SLdrSlideShow::MakeCopy(const SLdrSlideShow& from) {
  SLdrSlideShow copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSlideShow);
