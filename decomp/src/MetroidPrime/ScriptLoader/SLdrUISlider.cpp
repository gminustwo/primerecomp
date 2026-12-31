// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUISlider.hpp"

SLdrUISlider::SLdrUISlider()
: x8_(CDataEnumValue::Invalid())
, xc_(1e+02f) {}

SLdrUISlider::~SLdrUISlider() {}

void SLdrUISlider::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrUISlider::Load(SLdrUISlider& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa7c6d8df:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x7e36f95b:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUISlider::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrUISlider::DeepCopyTo(const SLdrUISlider& from, SLdrUISlider& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrUISlider SLdrUISlider::MakeCopy(const SLdrUISlider& from) {
  SLdrUISlider copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrUISlider);
