// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhysicsDriverMotionJump.hpp"

SLdrPhysicsDriverMotionJump::SLdrPhysicsDriverMotionJump()
: mPhysicsDriverMotionJumpCalculation(ELdrPhysicsDriverMotionJumpCalculation(0))
, mHeight(0.0f)
, mTimeToApex(0.0f)
, mStopFirst(true) {}

SLdrPhysicsDriverMotionJump::~SLdrPhysicsDriverMotionJump() {}

ETypedefInterfaceType SLdrPhysicsDriverMotionJump::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x38f6cb24); }

void SLdrPhysicsDriverMotionJump::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPhysicsDriverMotionJump::Clone() const {
  rstl::ncrc_ptr< SLdrPhysicsDriverMotionJump > copy = rstl::make_ncrc_ptr< SLdrPhysicsDriverMotionJump >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPhysicsDriverMotionJump::Load(SLdrPhysicsDriverMotionJump& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x99359ea8:
      to.mPhysicsDriverMotionJumpCalculation = LdrToEnum_PhysicsDriverMotionJumpCalculation(in);
      break;
    case 0xbf4cff25:
      to.mHeight = in.ReadReal32();
      break;
    case 0x19ce2526:
      to.mTimeToApex = in.ReadReal32();
      break;
    case 0xe5a5d43e:
      to.mStopFirst = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhysicsDriverMotionJump::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPhysicsDriverMotionJump::DeepCopyTo(const SLdrPhysicsDriverMotionJump& from, SLdrPhysicsDriverMotionJump& to) {
  to.mPhysicsDriverMotionJumpCalculation = from.mPhysicsDriverMotionJumpCalculation;
  to.mHeight = from.mHeight;
  to.mTimeToApex = from.mTimeToApex;
  to.mStopFirst = from.mStopFirst;
}

SLdrPhysicsDriverMotionJump SLdrPhysicsDriverMotionJump::MakeCopy(const SLdrPhysicsDriverMotionJump& from) {
  SLdrPhysicsDriverMotionJump copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPhysicsDriverMotionJump);
