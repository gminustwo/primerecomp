#include "MetroidPrime/Tweaks/CTweakGunResMP1.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_GunRes_MP1Typedef.hpp"

static inline const CObjectId& get_asset_id_from_name(const char* name) {
  const CObjectTag* tag = gpResourceFactory->GetResourceIdByName(name);
  return tag ? tag->GetId() : gkInvalidAssetId;
}

CTweakGunResMP1::CTweakGunResMP1(const SLdrTwk_GunRes_MP1Typedef& from)
: mGunMotion(gkInvalidAssetId)
, mGrappleArm(gkInvalidAssetId)
, mRightHand(gkInvalidAssetId)
, mPowerBeam(gkInvalidAssetId)
, mIceBeam(gkInvalidAssetId)
, mWaveBeam(gkInvalidAssetId)
, mPlasmaBeam(gkInvalidAssetId)
, mPhazonBeam(gkInvalidAssetId)
, mHoloTransition(gkInvalidAssetId)
, mBombSet(gkInvalidAssetId)
, mBombAttract(gkInvalidAssetId)
, mBombExplode(gkInvalidAssetId)
, mPowerBombExplode(gkInvalidAssetId)
, mPowerBombSecondary(gkInvalidAssetId)
, mGrappleSegment(gkInvalidAssetId)
, mGrappleClaw(gkInvalidAssetId)
, mGrappleHit(gkInvalidAssetId)
, mGrappleMuzzle(gkInvalidAssetId)
, mGrappleSwoosh(gkInvalidAssetId) {
  mGunMotion = get_asset_id_from_name(from.mTwk_ACSAnim.mGunMotion.c_str());
  mGrappleArm = get_asset_id_from_name(from.mTwk_ACSAnim.mGrappleArm.c_str());
  mRightHand = get_asset_id_from_name(from.mTwk_ACSAnim.mRightHand.c_str());
  mPowerBeam = get_asset_id_from_name(from.mTwk_ACSAnim.mPowerBeam.c_str());
  mIceBeam = get_asset_id_from_name(from.mTwk_ACSAnim.mIceBeam.c_str());
  mWaveBeam = get_asset_id_from_name(from.mTwk_ACSAnim.mWaveBeam.c_str());
  mPlasmaBeam = get_asset_id_from_name(from.mTwk_ACSAnim.mPlasmaBeam.c_str());
  mPhazonBeam = get_asset_id_from_name(from.mTwk_ACSAnim.mPhazonBeam.c_str());
  mHoloTransition = get_asset_id_from_name(from.mHoloTransition.c_str());
  mBombSet = get_asset_id_from_name(from.mTwk_BombExplosion.mBombSet.c_str());
  mBombAttract = get_asset_id_from_name(from.mTwk_BombExplosion.mBombAttract.c_str());
  mBombExplode = get_asset_id_from_name(from.mTwk_BombExplosion.mBombExplode.c_str());
  mPowerBombExplode = get_asset_id_from_name(from.mPowerBombExplode.c_str());
  mPowerBombSecondary = get_asset_id_from_name(from.mPowerBombSecondary.c_str());

  mWeaponPower.assign(2, gkInvalidAssetId);
  mWeaponPower[0] = get_asset_id_from_name(from.mPowerBeam.mTwk_ProjectileEnergyLevel.mNormal.c_str());
  mWeaponPower[1] = get_asset_id_from_name(from.mPowerBeam.mTwk_ProjectileEnergyLevel.mCharged.c_str());
  mWeaponIce.assign(2, gkInvalidAssetId);
  mWeaponIce[0] = get_asset_id_from_name(from.mIceBeam.mTwk_ProjectileEnergyLevel.mNormal.c_str());
  mWeaponIce[1] = get_asset_id_from_name(from.mIceBeam.mTwk_ProjectileEnergyLevel.mCharged.c_str());
  mWeaponWave.assign(2, gkInvalidAssetId);
  mWeaponWave[0] = get_asset_id_from_name(from.mWaveBeam.mTwk_ProjectileEnergyLevel.mNormal.c_str());
  mWeaponWave[1] = get_asset_id_from_name(from.mWaveBeam.mTwk_ProjectileEnergyLevel.mCharged.c_str());
  mWeaponPlasma.assign(2, gkInvalidAssetId);
  mWeaponPlasma[0] = get_asset_id_from_name(from.mPlasmaBeam.mTwk_ProjectileEnergyLevel.mNormal.c_str());
  mWeaponPlasma[1] = get_asset_id_from_name(from.mPlasmaBeam.mTwk_ProjectileEnergyLevel.mCharged.c_str());
  mWeaponPhazon.assign(2, gkInvalidAssetId);
  mWeaponPhazon[0] = get_asset_id_from_name(from.mPhazonBeam.mTwk_ProjectileEnergyLevel.mNormal.c_str());
  mWeaponPhazon[1] = get_asset_id_from_name(from.mPhazonBeam.mTwk_ProjectileEnergyLevel.mCharged.c_str());

  mMuzzle.assign(5, gkInvalidAssetId);
  mMuzzle[0] = get_asset_id_from_name(from.mMuzzle.mPowerBeam.c_str());
  mMuzzle[1] = get_asset_id_from_name(from.mMuzzle.mIceBeam.c_str());
  mMuzzle[2] = get_asset_id_from_name(from.mMuzzle.mWaveBeam.c_str());
  mMuzzle[3] = get_asset_id_from_name(from.mMuzzle.mPlasmaBeam.c_str());
  mMuzzle[4] = get_asset_id_from_name(from.mMuzzle.mPhazonBeam.c_str());

  mCharge.assign(5, gkInvalidAssetId);
  mCharge[0] = get_asset_id_from_name(from.mCharge.mPowerBeam.c_str());
  mCharge[1] = get_asset_id_from_name(from.mCharge.mIceBeam.c_str());
  mCharge[2] = get_asset_id_from_name(from.mCharge.mWaveBeam.c_str());
  mCharge[3] = get_asset_id_from_name(from.mCharge.mPlasmaBeam.c_str());
  mCharge[4] = get_asset_id_from_name(from.mCharge.mPhazonBeam.c_str());

  mAuxMuzzle.assign(5, gkInvalidAssetId);
  mAuxMuzzle[2] = get_asset_id_from_name(from.mAuxMuzzle.mWaveBeam.c_str());

  GetGrappleBeamFx(from);
}

void CTweakGunResMP1::GetGrappleBeamFx(const SLdrTwk_GunRes_MP1Typedef& from) {
  const rstl::string grappleSegment = from.mTwk_Grapple_Beam_Resource.mGrappleSegment;
  mGrappleSegment = get_asset_id_from_name(grappleSegment.c_str());
  const rstl::string grappleClaw = from.mTwk_Grapple_Beam_Resource.mGrappleClaw;
  mGrappleClaw = get_asset_id_from_name(grappleClaw.c_str());
  const rstl::string grappleHit = from.mTwk_Grapple_Beam_Resource.mGrappleHit;
  mGrappleHit = get_asset_id_from_name(grappleHit.c_str());
  const rstl::string grappleMuzzle = from.mTwk_Grapple_Beam_Resource.mGrappleMuzzle;
  mGrappleMuzzle = get_asset_id_from_name(grappleMuzzle.c_str());
  const rstl::string grappleSwoosh = from.mTwk_Grapple_Beam_Resource.mGrappleSwoosh;
  mGrappleSwoosh = get_asset_id_from_name(grappleSwoosh.c_str());
}

const CTweakGunResMP1::ResIdVec& CTweakGunResMP1::GetBeamResIdVec(CPlayerStateMP1::EBeamId beam) const {
  const ResIdVec* vectors[5] = {&mWeaponPower, &mWeaponIce, &mWeaponWave, &mWeaponPlasma, &mWeaponPhazon};
  if (beam < CPlayerStateMP1::kBI_Power || beam > CPlayerStateMP1::kBI_Phazon) {
    return mWeaponPower;
  }
  return *vectors[beam];
}

const CTweakGunResMP1::ResIdVec& CTweakGunResMP1::GetMuzzleResIdVec() const { return mMuzzle; }
