// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterFlow.hpp"

SLdrWaterFlow::SLdrWaterFlow()
: x0_(CObjectId::Invalid())
, x38_(0.25f)
, x3c_(1e+01f)
, x40_(0.2f)
, x44_(5.0f)
, x48_(1.0f)
, x4c_(0.5f)
, x50_(6e+01f)
, x54_(-1.0f)
, x58_(-1.0f)
, x5c_(-1.0f) {}

SLdrWaterFlow::~SLdrWaterFlow() {}

void SLdrWaterFlow::Load(SLdrWaterFlow& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb541d215:
      to.x0_ = CObjectId(in);
      break;
    case 0xeb8ee3a3:
      NScriptLoader::LoadStructures(to.x10_, in, context);
      break;
    case 0xf60b04b8:
      to.x38_ = in.ReadReal32();
      break;
    case 0x50cab2c8:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x41dd7b3f:
      to.x40_ = in.ReadReal32();
      break;
    case 0x86e7335b:
      to.x44_ = in.ReadReal32();
      break;
    case 0xd3a38db6:
      to.x48_ = in.ReadReal32();
      break;
    case 0x7ec506d9:
      to.x4c_ = in.ReadReal32();
      break;
    case 0x2aebbce6:
      to.x50_ = in.ReadReal32();
      break;
    case 0xfe1e05a7:
      to.x54_ = in.ReadReal32();
      break;
    case 0x74ee7d86:
      to.x58_ = in.ReadReal32();
      break;
    case 0xf7a95b7e:
      to.x5c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterFlow::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeb8ee3a3:
      NScriptLoader::AddListSize< SLdrFluidSurfaceSimRect >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWaterFlow::DeepCopyTo(const SLdrWaterFlow& from, SLdrWaterFlow& to) {
  to.x0_ = from.x0_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
}

SLdrWaterFlow SLdrWaterFlow::MakeCopy(const SLdrWaterFlow& from) {
  SLdrWaterFlow copy;
  DeepCopyTo(from, copy);
  return copy;
}
