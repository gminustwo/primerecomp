// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSlideShowFrame.hpp"

SLdrSlideShowFrame::SLdrSlideShowFrame()
: x0_(CObjectId::Invalid())
, x10_(rstl::string_l(""))
, x28_(CObjectId::Invalid())
, x38_(0) {}

SLdrSlideShowFrame::~SLdrSlideShowFrame() {}

void SLdrSlideShowFrame::Load(SLdrSlideShowFrame& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46bf0f8a:
      to.x0_ = CObjectId(in);
      break;
    case 0xfc457405:
      to.x10_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xdf0ed9a1:
      to.x28_ = CObjectId(in);
      break;
    case 0xa7b19838:
      to.x38_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSlideShowFrame::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSlideShowFrame::DeepCopyTo(const SLdrSlideShowFrame& from, SLdrSlideShowFrame& to) {
  to.x0_ = from.x0_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  to.x28_ = from.x28_;
  to.x38_ = from.x38_;
}

SLdrSlideShowFrame SLdrSlideShowFrame::MakeCopy(const SLdrSlideShowFrame& from) {
  SLdrSlideShowFrame copy;
  DeepCopyTo(from, copy);
  return copy;
}
