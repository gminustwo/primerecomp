// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimationVariableReal.hpp"

SLdrAnimationVariableReal::SLdrAnimationVariableReal()
: x8_(rstl::string_l(""))
, x20_(0) {}

SLdrAnimationVariableReal::~SLdrAnimationVariableReal() {}

void SLdrAnimationVariableReal::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimationVariableReal::Load(SLdrAnimationVariableReal& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0092ade4:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x673dbb5b:
      to.x20_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimationVariableReal::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimationVariableReal::DeepCopyTo(const SLdrAnimationVariableReal& from, SLdrAnimationVariableReal& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
}

SLdrAnimationVariableReal SLdrAnimationVariableReal::MakeCopy(const SLdrAnimationVariableReal& from) {
  SLdrAnimationVariableReal copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimationVariableReal);
