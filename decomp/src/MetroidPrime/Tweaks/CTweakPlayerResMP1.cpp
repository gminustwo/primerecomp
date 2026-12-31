#define MPR_GUID_TEXT
#include "MetroidPrime/Tweaks/CTweakPlayerResMP1.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_PlayerRes_MP1Typedef.hpp"

static CObjectId get_asset_id_from_name(const char* name) {
  if (const CObjectTag* tag = gpResourceFactory->GetResourceIdByName(name)) {
    return tag->GetId();
  }
  static const CObjectId missing =
      CObjectId::FromString(rstl::string_l("9E929AE7-2BB2-4982-A2D4-805B3F634C47"));
  return missing;
}

// Only the map icons: the buttons' pictures after them, 32 of them, aren't used any more.
static inline rstl::reserved_vector< CObjectId, 15 > GetMapIcons(const SLdrTwk_PlayerRes_MP1Typedef& from) {
  rstl::reserved_vector< CObjectId, 15 > icons;
  icons.push_back(get_asset_id_from_name(from.mMapIconA.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapIconE.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapIconG.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapIconL.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapIconM.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapIconO.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapIconR.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapIconS.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapIconT.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapArrowUp1.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapArrowDown1.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapArrowUp2.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapArrowDown2.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapArrowUp3.c_str()));
  icons.push_back(get_asset_id_from_name(from.mMapArrowDown3.c_str()));
  return icons;
}

CTweakPlayerResMP1::CTweakPlayerResMP1(const SLdrTwk_PlayerRes_MP1Typedef& from)
: mBallTransitionsANCS(CObjectId::Invalid())
, mCinematicMoveOutofIntoPlayerDistance(5.0f)
, mMapIcons(GetMapIcons(from)) {
  const SLdrTwk_TBallTransitionResources_MP1Typedef& ball = from.mTwk_TBallTransitionResources;
  mBallTransitionsANCS = get_asset_id_from_name(ball.mBallTransitionsANCS.c_str());
  mBallTransitions.push_back(get_asset_id_from_name(ball.mTwk_TGunResources.mPowerBeam.c_str()));
  mBallTransitions.push_back(get_asset_id_from_name(ball.mTwk_TGunResources.mIceBeam.c_str()));
  mBallTransitions.push_back(get_asset_id_from_name(ball.mTwk_TGunResources.mWaveBeam.c_str()));
  mBallTransitions.push_back(get_asset_id_from_name(ball.mTwk_TGunResources.mPlasmaBeam.c_str()));
  mBallTransitions.push_back(get_asset_id_from_name(ball.mTwk_TGunResources.mPhazonBeam.c_str()));
  const SLdrTwk_TGunResources_MP1Typedef& guns = from.mTwk_TCinematicResources.mTwk_TGunResources;
  mCineGun.push_back(get_asset_id_from_name(guns.mPowerBeam.c_str()));
  mCineGun.push_back(get_asset_id_from_name(guns.mIceBeam.c_str()));
  mCineGun.push_back(get_asset_id_from_name(guns.mWaveBeam.c_str()));
  mCineGun.push_back(get_asset_id_from_name(guns.mPlasmaBeam.c_str()));
  mCineGun.push_back(get_asset_id_from_name(guns.mPhazonBeam.c_str()));
  mCinematicMoveOutofIntoPlayerDistance = from.mCinematicMoveOutofIntoPlayerDistance;
}

CObjectId CTweakPlayerResMP1::GetBallTransitionBeamResId(CPlayerStateMP1::EBeamId beam) const {
  if (beam < CPlayerStateMP1::kBI_Power || beam > CPlayerStateMP1::kBI_Phazon) {
    return mBallTransitions[0];
  }
  return mBallTransitions[beam];
}

CObjectId CTweakPlayerResMP1::GetCinematicBeamResId(CPlayerStateMP1::EBeamId beam) const {
  if (beam < CPlayerStateMP1::kBI_Power || beam > CPlayerStateMP1::kBI_Phazon) {
    return mCineGun[0];
  }
  return mCineGun[beam];
}
