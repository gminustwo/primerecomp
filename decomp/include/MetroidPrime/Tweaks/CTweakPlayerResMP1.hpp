#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/reserved_vector.hpp"

struct SLdrTwk_PlayerRes_MP1Typedef;

class CTweakPlayerResMP1 : public ITweakObjectMP1, public TOneStatic< CTweakPlayerResMP1 > {
public:
  CTweakPlayerResMP1(const SLdrTwk_PlayerRes_MP1Typedef& from);

  CObjectId GetBallTransitionBeamResId(CPlayerStateMP1::EBeamId beam) const;
  CObjectId GetCinematicBeamResId(CPlayerStateMP1::EBeamId beam) const;

  inline const CObjectId& GetBallTransitionANCSId() const { return mBallTransitionsANCS; }
  inline float GetCinematicMoveOutofIntoPlayerDistance() const {
    return mCinematicMoveOutofIntoPlayerDistance;
  }
  // Which one is for what in which language: CMappableObjectMP1::GetMapIcon.
  inline const CObjectId& GetMapIcon(int icon) const { return mMapIcons[icon]; }

private:
  CObjectId mBallTransitionsANCS;
  float mCinematicMoveOutofIntoPlayerDistance;
  rstl::reserved_vector< CObjectId, 15 > mMapIcons;
  rstl::reserved_vector< CObjectId, 5 > mBallTransitions;
  rstl::reserved_vector< CObjectId, 5 > mCineGun;

  friend struct STweakPlayerResLayout;
};

struct STweakPlayerResLayout {
  CHECK_OFFSETOF(CTweakPlayerResMP1, mMapIcons, 0x1c);
  CHECK_OFFSETOF(CTweakPlayerResMP1, mBallTransitions, 0x110);
  CHECK_OFFSETOF(CTweakPlayerResMP1, mCineGun, 0x164);
};
CHECK_SIZEOF(CTweakPlayerResMP1, 0x1b8);

extern CTweakPlayerResMP1* gpTweakPlayerRes;
