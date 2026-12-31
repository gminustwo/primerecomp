// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFar_MP1Typedef.hpp"

SLdrFar_MP1Typedef::SLdrFar_MP1Typedef()
: mLurk(2e+01f)
, mTaunt(0.0f)
, mAttack(6e+01f)
, mMove(2e+01f)
, mLurkTime(2.0f)
, mChargeAttack(0.0f)
, mNumBolts(1)
, x1c_(true) {}

SLdrFar_MP1Typedef::~SLdrFar_MP1Typedef() {}

void SLdrFar_MP1Typedef::Load(SLdrFar_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6d83767b:
      to.mLurk = in.ReadReal32();
      break;
    case 0x261983de:
      to.mTaunt = in.ReadReal32();
      break;
    case 0x6df32e68:
      to.mAttack = in.ReadReal32();
      break;
    case 0x7350004f:
      to.mMove = in.ReadReal32();
      break;
    case 0x0b8ea0ab:
      to.mLurkTime = in.ReadReal32();
      break;
    case 0xe95b611a:
      to.mChargeAttack = in.ReadReal32();
      break;
    case 0x04ae25e3:
      to.mNumBolts = in.ReadInt32();
      break;
    case 0xe0302407:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFar_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFar_MP1Typedef::DeepCopyTo(const SLdrFar_MP1Typedef& from, SLdrFar_MP1Typedef& to) {
  to.mLurk = from.mLurk;
  to.mTaunt = from.mTaunt;
  to.mAttack = from.mAttack;
  to.mMove = from.mMove;
  to.mLurkTime = from.mLurkTime;
  to.mChargeAttack = from.mChargeAttack;
  to.mNumBolts = from.mNumBolts;
  to.x1c_ = from.x1c_;
}

SLdrFar_MP1Typedef SLdrFar_MP1Typedef::MakeCopy(const SLdrFar_MP1Typedef& from) {
  SLdrFar_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
