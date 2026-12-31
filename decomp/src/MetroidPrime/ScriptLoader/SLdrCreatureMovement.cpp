// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureMovement.hpp"

SLdrCreatureMovement::SLdrCreatureMovement()
: mMovementContext(ELdrMovementContext(0))
, mMovementDirection(ELdrMovementDirection(0))
, mAlignmentMode(ELdrAlignmentMode(1))
, x2c_(true)
, x2d_(true)
, x2e_(false) {}

SLdrCreatureMovement::~SLdrCreatureMovement() {}

void SLdrCreatureMovement::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureMovement::Load(SLdrCreatureMovement& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x65b8306e:
      SLdrTerrainAlignmentData::Load(to.mTerrainAlignmentData, in, context);
      break;
    case 0x4de7a8ec:
      to.mMovementContext = LdrToEnum_MovementContext(in);
      break;
    case 0x7d3aae91:
      to.mMovementDirection = LdrToEnum_MovementDirection(in);
      break;
    case 0x6ee290f8:
      to.mAlignmentMode = LdrToEnum_AlignmentMode(in);
      break;
    case 0x93f88a57:
      to.x2c_ = in.ReadBool();
      break;
    case 0xbf187e30:
      to.x2d_ = in.ReadBool();
      break;
    case 0xeb20a01e:
      to.x2e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureMovement::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x65b8306e:
      size += SLdrTerrainAlignmentData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureMovement::DeepCopyTo(const SLdrCreatureMovement& from, SLdrCreatureMovement& to) {
  SLdrTerrainAlignmentData::DeepCopyTo(from.mTerrainAlignmentData, to.mTerrainAlignmentData);
  to.mMovementContext = from.mMovementContext;
  to.mMovementDirection = from.mMovementDirection;
  to.mAlignmentMode = from.mAlignmentMode;
  to.x2c_ = from.x2c_;
  to.x2d_ = from.x2d_;
  to.x2e_ = from.x2e_;
}

SLdrCreatureMovement SLdrCreatureMovement::MakeCopy(const SLdrCreatureMovement& from) {
  SLdrCreatureMovement copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureMovement);
