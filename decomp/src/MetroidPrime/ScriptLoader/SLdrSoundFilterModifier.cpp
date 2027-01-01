// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSoundFilterModifier.hpp"

SLdrSoundFilterModifier::SLdrSoundFilterModifier()
: x40_(rstl::string_l(""))
, x90_(false)
, x91_(false) {}

SLdrSoundFilterModifier::~SLdrSoundFilterModifier() {}

void SLdrSoundFilterModifier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSoundFilterModifier::Load(SLdrSoundFilterModifier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x420c073d:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x0e2049e6:
      to.x40_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7fd52258:
      to.x58_.AssignFromStream(in, context.GetArena());
      break;
    case 0x1efd881f:
      to.x90_ = in.ReadBool();
      break;
    case 0xde4c4dcf:
      to.x91_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSoundFilterModifier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x420c073d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x7fd52258:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSoundFilterModifier::DeepCopyTo(const SLdrSoundFilterModifier& from, SLdrSoundFilterModifier& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x40_, to.x40_);
  to.x58_ = from.x58_;
  to.x90_ = from.x90_;
  to.x91_ = from.x91_;
}

SLdrSoundFilterModifier SLdrSoundFilterModifier::MakeCopy(const SLdrSoundFilterModifier& from) {
  SLdrSoundFilterModifier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSoundFilterModifier);
