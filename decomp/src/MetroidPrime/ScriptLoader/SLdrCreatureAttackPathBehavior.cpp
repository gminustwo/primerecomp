// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureAttackPathBehavior.hpp"

SLdrCreatureAttackPathBehavior::SLdrCreatureAttackPathBehavior()
: x18_(1.0f)
, mLocomotionAnimation(ELdrLocomotionAnimation(4))
, x20_(false)
, x21_(true) {}

SLdrCreatureAttackPathBehavior::~SLdrCreatureAttackPathBehavior() {}

void SLdrCreatureAttackPathBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureAttackPathBehavior::Load(SLdrCreatureAttackPathBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1f1346c6:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xed962bf9:
      to.x18_ = in.ReadReal32();
      break;
    case 0x57541d0d:
      to.mLocomotionAnimation = LdrToEnum_LocomotionAnimation(in);
      break;
    case 0x7b7ca3f0:
      to.x20_ = in.ReadBool();
      break;
    case 0xe237769a:
      to.x21_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureAttackPathBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1f1346c6:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureAttackPathBehavior::DeepCopyTo(const SLdrCreatureAttackPathBehavior& from, SLdrCreatureAttackPathBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.mLocomotionAnimation = from.mLocomotionAnimation;
  to.x20_ = from.x20_;
  to.x21_ = from.x21_;
}

SLdrCreatureAttackPathBehavior SLdrCreatureAttackPathBehavior::MakeCopy(const SLdrCreatureAttackPathBehavior& from) {
  SLdrCreatureAttackPathBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureAttackPathBehavior);
