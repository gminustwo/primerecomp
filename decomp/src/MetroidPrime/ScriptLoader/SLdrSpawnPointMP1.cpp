// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpawnPointMP1.hpp"

SLdrSpawnPointMP1::SLdrSpawnPointMP1()
: mPowerBeam(1)
, mIceBeam(0)
, mWaveBeam(0)
, mPlasmaBeam(0)
, mMissiles(5)
, mScanVisor(1)
, mMorphBallBombs(1)
, mPowerBombs(0)
, mFlamethrower(0)
, mThermalVisor(1)
, mChargeBeam(0)
, mSuperMissile(0)
, mGrappleBeam(0)
, mXRayVisor(1)
, mIceSpreader(0)
, mSpaceJumpBoots(1)
, mMorphBall(1)
, mCombatVisor(1)
, mBoostBall(1)
, mSpiderBall(1)
, mPowerSuit(1)
, mGravitySuit(0)
, mVariaSuit(0)
, mPhazonSuit(0)
, mEnergyTanks(0)
, mUnknownItem1(0)
, mHealthRefill(0)
, mUnknownItem2(0)
, mWavebuster(0)
, mDefaultSpawn(true)
, mMorphed(false)
, x7e_(false) {}

SLdrSpawnPointMP1::~SLdrSpawnPointMP1() {}

void SLdrSpawnPointMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSpawnPointMP1::Load(SLdrSpawnPointMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc4794c20:
      to.mPowerBeam = in.ReadInt32();
      break;
    case 0x9660b106:
      to.mIceBeam = in.ReadInt32();
      break;
    case 0x894ba7f9:
      to.mWaveBeam = in.ReadInt32();
      break;
    case 0x89d806e0:
      to.mPlasmaBeam = in.ReadInt32();
      break;
    case 0xad0871eb:
      to.mMissiles = in.ReadInt32();
      break;
    case 0x803f834e:
      to.mScanVisor = in.ReadInt32();
      break;
    case 0x047737bc:
      to.mMorphBallBombs = in.ReadInt32();
      break;
    case 0x095b4b9d:
      to.mPowerBombs = in.ReadInt32();
      break;
    case 0x17b312bd:
      to.mFlamethrower = in.ReadInt32();
      break;
    case 0xa86d3095:
      to.mThermalVisor = in.ReadInt32();
      break;
    case 0x2943e17c:
      to.mChargeBeam = in.ReadInt32();
      break;
    case 0x57d46048:
      to.mSuperMissile = in.ReadInt32();
      break;
    case 0xa3da215e:
      to.mGrappleBeam = in.ReadInt32();
      break;
    case 0x5ac09c92:
      to.mXRayVisor = in.ReadInt32();
      break;
    case 0xeaf037ca:
      to.mIceSpreader = in.ReadInt32();
      break;
    case 0x6726489b:
      to.mSpaceJumpBoots = in.ReadInt32();
      break;
    case 0xaad9822e:
      to.mMorphBall = in.ReadInt32();
      break;
    case 0x0e4ad1d7:
      to.mCombatVisor = in.ReadInt32();
      break;
    case 0x552fa53d:
      to.mBoostBall = in.ReadInt32();
      break;
    case 0x23f2173a:
      to.mSpiderBall = in.ReadInt32();
      break;
    case 0xe57bbae8:
      to.mPowerSuit = in.ReadInt32();
      break;
    case 0xc3b37caf:
      to.mGravitySuit = in.ReadInt32();
      break;
    case 0x46cc0793:
      to.mVariaSuit = in.ReadInt32();
      break;
    case 0xa3602d69:
      to.mPhazonSuit = in.ReadInt32();
      break;
    case 0xa94149ab:
      to.mEnergyTanks = in.ReadInt32();
      break;
    case 0xf61a9904:
      to.mUnknownItem1 = in.ReadInt32();
      break;
    case 0xf16cc79b:
      to.mHealthRefill = in.ReadInt32();
      break;
    case 0xbae1b12d:
      to.mUnknownItem2 = in.ReadInt32();
      break;
    case 0xe28495c9:
      to.mWavebuster = in.ReadInt32();
      break;
    case 0x7446cf22:
      to.mDefaultSpawn = in.ReadBool();
      break;
    case 0xafde76b0:
      to.mMorphed = in.ReadBool();
      break;
    case 0x9e4913b4:
      to.x7e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpawnPointMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSpawnPointMP1::DeepCopyTo(const SLdrSpawnPointMP1& from, SLdrSpawnPointMP1& to) {
  to.mPowerBeam = from.mPowerBeam;
  to.mIceBeam = from.mIceBeam;
  to.mWaveBeam = from.mWaveBeam;
  to.mPlasmaBeam = from.mPlasmaBeam;
  to.mMissiles = from.mMissiles;
  to.mScanVisor = from.mScanVisor;
  to.mMorphBallBombs = from.mMorphBallBombs;
  to.mPowerBombs = from.mPowerBombs;
  to.mFlamethrower = from.mFlamethrower;
  to.mThermalVisor = from.mThermalVisor;
  to.mChargeBeam = from.mChargeBeam;
  to.mSuperMissile = from.mSuperMissile;
  to.mGrappleBeam = from.mGrappleBeam;
  to.mXRayVisor = from.mXRayVisor;
  to.mIceSpreader = from.mIceSpreader;
  to.mSpaceJumpBoots = from.mSpaceJumpBoots;
  to.mMorphBall = from.mMorphBall;
  to.mCombatVisor = from.mCombatVisor;
  to.mBoostBall = from.mBoostBall;
  to.mSpiderBall = from.mSpiderBall;
  to.mPowerSuit = from.mPowerSuit;
  to.mGravitySuit = from.mGravitySuit;
  to.mVariaSuit = from.mVariaSuit;
  to.mPhazonSuit = from.mPhazonSuit;
  to.mEnergyTanks = from.mEnergyTanks;
  to.mUnknownItem1 = from.mUnknownItem1;
  to.mHealthRefill = from.mHealthRefill;
  to.mUnknownItem2 = from.mUnknownItem2;
  to.mWavebuster = from.mWavebuster;
  to.mDefaultSpawn = from.mDefaultSpawn;
  to.mMorphed = from.mMorphed;
  to.x7e_ = from.x7e_;
}

SLdrSpawnPointMP1 SLdrSpawnPointMP1::MakeCopy(const SLdrSpawnPointMP1& from) {
  SLdrSpawnPointMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSpawnPointMP1);
