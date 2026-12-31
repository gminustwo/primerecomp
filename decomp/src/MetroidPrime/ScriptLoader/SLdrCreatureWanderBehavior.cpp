// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureWanderBehavior.hpp"

SLdrCreatureWanderBehavior::SLdrCreatureWanderBehavior()
: x30_(3e+01f)
, mLocomotionAnimation(ELdrLocomotionAnimation(1))
, x38_(1.0f)
, x3c_(5.0f)
, x40_(false)
, x41_(true)
, x42_(false) {}

SLdrCreatureWanderBehavior::~SLdrCreatureWanderBehavior() {}

void SLdrCreatureWanderBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureWanderBehavior::Load(SLdrCreatureWanderBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79ed4d9c:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x890669de:
      to.x30_ = in.ReadReal32();
      break;
    case 0x8adb5d97:
      to.mLocomotionAnimation = LdrToEnum_LocomotionAnimation(in);
      break;
    case 0xe606c82b:
      to.x38_ = in.ReadReal32();
      break;
    case 0xeb6a800f:
      to.x3c_ = in.ReadReal32();
      break;
    case 0xa614770f:
      to.x40_ = in.ReadBool();
      break;
    case 0x807a2cd4:
      to.x41_ = in.ReadBool();
      break;
    case 0x5bae58f7:
      to.x42_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureWanderBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79ed4d9c:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIAIPostScoringCriterion > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureWanderBehavior::DeepCopyTo(const SLdrCreatureWanderBehavior& from, SLdrCreatureWanderBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.mLocomotionAnimation = from.mLocomotionAnimation;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
  to.x42_ = from.x42_;
}

SLdrCreatureWanderBehavior SLdrCreatureWanderBehavior::MakeCopy(const SLdrCreatureWanderBehavior& from) {
  SLdrCreatureWanderBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureWanderBehavior);
