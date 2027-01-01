// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColorModifier.hpp"

SLdrColorModifier::SLdrColorModifier()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x18_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, mColorModifierMode(ELdrColorModifierMode(0))
, x160_(1.0f)
, x164_(1.0f) {}

SLdrColorModifier::~SLdrColorModifier() {}

void SLdrColorModifier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrColorModifier::Load(SLdrColorModifier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8133a24b:
      to.x8_ = CColor4f(in);
      break;
    case 0xd968bd8e:
      to.x18_ = CColor4f(in);
      break;
    case 0xdbe10078:
      to.mColorGradient.AssignFromStream(in, context.GetArena());
      break;
    case 0x34d88fef:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xb7bf28fd:
      SLdrColorModifierOptions::Load(to.mColorModifierOptions, in, context);
      break;
    case 0xa3fbf12b:
      to.mColorModifierMode = LdrToEnum_ColorModifierMode(in);
      break;
    case 0x627d5359:
      to.x160_ = in.ReadReal32();
      break;
    case 0xc1fd4866:
      to.x164_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColorModifier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdbe10078:
      size += CColorGradient::CalculateAllocatedMemorySize(in);
      break;
    case 0x34d88fef:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xb7bf28fd:
      size += SLdrColorModifierOptions::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrColorModifier::DeepCopyTo(const SLdrColorModifier& from, SLdrColorModifier& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.mColorGradient = from.mColorGradient;
  to.mSpline = from.mSpline;
  SLdrColorModifierOptions::DeepCopyTo(from.mColorModifierOptions, to.mColorModifierOptions);
  to.mColorModifierMode = from.mColorModifierMode;
  to.x160_ = from.x160_;
  to.x164_ = from.x164_;
}

SLdrColorModifier SLdrColorModifier::MakeCopy(const SLdrColorModifier& from) {
  SLdrColorModifier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrColorModifier);
