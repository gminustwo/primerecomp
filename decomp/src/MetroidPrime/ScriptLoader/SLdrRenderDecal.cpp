// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderDecal.hpp"

SLdrRenderDecal::SLdrRenderDecal()
: x8_(CObjectId::Invalid())
, x18_(1.0f)
, x1c_(9e+01f)
, x20_(0)
, x24_(true)
, x25_(true)
, x26_(false)
, x27_(false) {}

SLdrRenderDecal::~SLdrRenderDecal() {}

void SLdrRenderDecal::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRenderDecal::Load(SLdrRenderDecal& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ece1151:
      to.x8_ = CObjectId(in);
      break;
    case 0x66de09bc:
      to.x18_ = in.ReadReal32();
      break;
    case 0xacf40707:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x82acaafa:
      to.x20_ = in.ReadUint32();
      break;
    case 0xa09ccd3b:
      to.x24_ = in.ReadBool();
      break;
    case 0x5471ff96:
      to.x25_ = in.ReadBool();
      break;
    case 0xc124d7a5:
      to.x26_ = in.ReadBool();
      break;
    case 0x7be4b168:
      to.x27_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderDecal::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderDecal::DeepCopyTo(const SLdrRenderDecal& from, SLdrRenderDecal& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x25_ = from.x25_;
  to.x26_ = from.x26_;
  to.x27_ = from.x27_;
}

SLdrRenderDecal SLdrRenderDecal::MakeCopy(const SLdrRenderDecal& from) {
  SLdrRenderDecal copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRenderDecal);
