// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFootprintRenderData.hpp"

SLdrFootprintRenderData::SLdrFootprintRenderData()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, x40_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x50_(0)
, x54_(true)
, x55_(true) {}

SLdrFootprintRenderData::~SLdrFootprintRenderData() {}

void SLdrFootprintRenderData::Load(SLdrFootprintRenderData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9444d5df:
      to.x0_ = CObjectId(in);
      break;
    case 0xcfbf711c:
      to.x10_ = CObjectId(in);
      break;
    case 0xa4d8f331:
      to.x20_ = CObjectId(in);
      break;
    case 0x8e89f784:
      to.x30_ = CObjectId(in);
      break;
    case 0x4bcc4234:
      to.x40_ = CColor4f(in);
      break;
    case 0xaeaa6a53:
      to.x50_ = in.ReadUint32();
      break;
    case 0x3975ea51:
      to.x54_ = in.ReadBool();
      break;
    case 0xc436acea:
      to.x55_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFootprintRenderData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFootprintRenderData::DeepCopyTo(const SLdrFootprintRenderData& from, SLdrFootprintRenderData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x55_ = from.x55_;
}

SLdrFootprintRenderData SLdrFootprintRenderData::MakeCopy(const SLdrFootprintRenderData& from) {
  SLdrFootprintRenderData copy;
  DeepCopyTo(from, copy);
  return copy;
}
