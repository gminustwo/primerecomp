// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRumbleSensoryDefinition.hpp"

SLdrRumbleSensoryDefinition::SLdrRumbleSensoryDefinition()
: xe8_(0.0f)
, xec_(1.0f)
, xf0_(1.0f) {}

SLdrRumbleSensoryDefinition::~SLdrRumbleSensoryDefinition() {}

void SLdrRumbleSensoryDefinition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRumbleSensoryDefinition::Load(SLdrRumbleSensoryDefinition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8fa1d59:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0xc3c4f078:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0x0a344180:
      to.x78_.AssignFromStream(in, context.GetArena());
      break;
    case 0x4a1fe448:
      to.xb0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x02b86438:
      to.xe8_ = in.ReadReal32();
      break;
    case 0xf59bff96:
      to.xec_ = in.ReadReal32();
      break;
    case 0xdcb4d19e:
      to.xf0_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRumbleSensoryDefinition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8fa1d59:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xc3c4f078:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x0a344180:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x4a1fe448:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRumbleSensoryDefinition::DeepCopyTo(const SLdrRumbleSensoryDefinition& from, SLdrRumbleSensoryDefinition& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  to.xb0_ = from.xb0_;
  to.xe8_ = from.xe8_;
  to.xec_ = from.xec_;
  to.xf0_ = from.xf0_;
}

SLdrRumbleSensoryDefinition SLdrRumbleSensoryDefinition::MakeCopy(const SLdrRumbleSensoryDefinition& from) {
  SLdrRumbleSensoryDefinition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRumbleSensoryDefinition);
