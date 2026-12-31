#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/vector.hpp"

struct SLdrTwk_GunRes_MP1Typedef;

class CTweakGunResMP1 : public ITweakObjectMP1, public TOneStatic< CTweakGunResMP1 > {
public:
  typedef CObjectId ResId;
  typedef rstl::vector< ResId > ResIdVec;

  CTweakGunResMP1(const SLdrTwk_GunRes_MP1Typedef& from);

  void GetGrappleBeamFx(const SLdrTwk_GunRes_MP1Typedef& from);
  const ResIdVec& GetBeamResIdVec(CPlayerStateMP1::EBeamId beam) const;
  const ResIdVec& GetMuzzleResIdVec() const;

  ResId mGunMotion;
  ResId mGrappleArm;
  ResId mRightHand;
  ResId mPowerBeam;
  ResId mIceBeam;
  ResId mWaveBeam;
  ResId mPlasmaBeam;
  ResId mPhazonBeam;
  ResId mHoloTransition;
  ResId mBombSet;
  ResId mBombAttract;
  ResId mBombExplode;
  ResId mPowerBombExplode;
  ResId mPowerBombSecondary;

  // The beam's shot and the charged one's.
  ResIdVec mWeaponPower;
  ResIdVec mWeaponIce;
  ResIdVec mWeaponWave;
  ResIdVec mWeaponPlasma;
  ResIdVec mWeaponPhazon;

  // By beam. Of the last only the wave beam's is there.
  ResIdVec mMuzzle;
  ResIdVec mCharge;
  ResIdVec mAuxMuzzle;

  ResId mGrappleSegment;
  ResId mGrappleClaw;
  ResId mGrappleHit;
  ResId mGrappleMuzzle;
  ResId mGrappleSwoosh;
};
CHECK_OFFSETOF(CTweakGunResMP1, mBombSet, 0x98);
CHECK_OFFSETOF(CTweakGunResMP1, mWeaponPower, 0xe8);
CHECK_OFFSETOF(CTweakGunResMP1, mMuzzle, 0x138);
CHECK_OFFSETOF(CTweakGunResMP1, mGrappleSegment, 0x168);
CHECK_SIZEOF(CTweakGunResMP1, 0x1b8);

extern CTweakGunResMP1* gpTweakGunRes;
