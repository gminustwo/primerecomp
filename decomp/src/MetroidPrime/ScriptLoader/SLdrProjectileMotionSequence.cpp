// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionSequence.hpp"

SLdrProjectileMotionSequence::SLdrProjectileMotionSequence()
: mAdvanceOnBounce(false) {}

SLdrProjectileMotionSequence::~SLdrProjectileMotionSequence() {}

ETypedefInterfaceType SLdrProjectileMotionSequence::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x7b6d66c4); }

void SLdrProjectileMotionSequence::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileMotionSequence::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileMotionSequence > copy = rstl::make_ncrc_ptr< SLdrProjectileMotionSequence >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileMotionSequence::Load(SLdrProjectileMotionSequence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3cac468d:
      NScriptLoader::LoadTypedefs(to.mMotions, in, context);
      break;
    case 0x5d4d731f:
      to.mAdvanceOnBounce = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionSequence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3cac468d:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIProjectileMotion > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileMotionSequence::DeepCopyTo(const SLdrProjectileMotionSequence& from, SLdrProjectileMotionSequence& to) {
  NScriptLoader::DeepCopy(from.mMotions, to.mMotions);
  to.mAdvanceOnBounce = from.mAdvanceOnBounce;
}

SLdrProjectileMotionSequence SLdrProjectileMotionSequence::MakeCopy(const SLdrProjectileMotionSequence& from) {
  SLdrProjectileMotionSequence copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileMotionSequence);
