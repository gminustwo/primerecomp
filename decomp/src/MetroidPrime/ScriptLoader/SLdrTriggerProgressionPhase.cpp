// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerProgressionPhase.hpp"

SLdrTriggerProgressionPhase::SLdrTriggerProgressionPhase()
: x68_(0)
, x6c_(true)
, x6d_(false)
, x6e_(false) {}

SLdrTriggerProgressionPhase::~SLdrTriggerProgressionPhase() {}

void SLdrTriggerProgressionPhase::Load(SLdrTriggerProgressionPhase& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0f2734aa:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x4dd28ab4:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xceee73be:
      to.x68_ = in.ReadUint32();
      break;
    case 0x3f540741:
      to.x6c_ = in.ReadBool();
      break;
    case 0x08377fef:
      to.x6d_ = in.ReadBool();
      break;
    case 0xf28d93ba:
      to.x6e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerProgressionPhase::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0f2734aa:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x4dd28ab4:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTriggerProgressionPhase::DeepCopyTo(const SLdrTriggerProgressionPhase& from, SLdrTriggerProgressionPhase& to) {
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mSpline = from.mSpline;
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
  to.x6d_ = from.x6d_;
  to.x6e_ = from.x6e_;
}

SLdrTriggerProgressionPhase SLdrTriggerProgressionPhase::MakeCopy(const SLdrTriggerProgressionPhase& from) {
  SLdrTriggerProgressionPhase copy;
  DeepCopyTo(from, copy);
  return copy;
}
