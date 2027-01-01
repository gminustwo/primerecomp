#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSpawnPointMP1 final : SGOComponentProperties {
  int mPowerBeam;
  int mIceBeam;
  int mWaveBeam;
  int mPlasmaBeam;
  int mMissiles;
  int mScanVisor;
  int mMorphBallBombs;
  int mPowerBombs;
  int mFlamethrower;
  int mThermalVisor;
  int mChargeBeam;
  int mSuperMissile;
  int mGrappleBeam;
  int mXRayVisor;
  int mIceSpreader;
  int mSpaceJumpBoots;
  int mMorphBall;
  int mCombatVisor;
  int mBoostBall;
  int mSpiderBall;
  int mPowerSuit;
  int mGravitySuit;
  int mVariaSuit;
  int mPhazonSuit;
  int mEnergyTanks;
  int mUnknownItem1;
  int mHealthRefill;
  int mUnknownItem2;
  int mWavebuster;
  bool mDefaultSpawn;
  bool mMorphed;
  bool x7e_;

  SLdrSpawnPointMP1();
  SLdrSpawnPointMP1(SLdrSpawnPointMP1&& other) = default;
  ~SLdrSpawnPointMP1() override;
  SLdrSpawnPointMP1& operator=(SLdrSpawnPointMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSpawnPointMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpawnPointMP1& from, SLdrSpawnPointMP1& to);
  static SLdrSpawnPointMP1 MakeCopy(const SLdrSpawnPointMP1& from);
};
CHECK_SIZEOF(SLdrSpawnPointMP1, 0x80);
