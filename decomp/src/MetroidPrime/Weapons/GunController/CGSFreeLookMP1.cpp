#include "MetroidPrime/Weapons/GunController/CGSFreeLookMP1.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Weapons/GunController/SamusGun.hpp"

CGSFreeLookMP1::CGSFreeLookMP1()
: mDelay(0.f), mCueAnimId(-1), mLoopState(-1), mGunId(0), mSetId(-1), mIdle(false) {}

bool CGSFreeLookMP1::Update(CAnimDataMP1& anim, float dt, CStateManager& mgr, CEntityMP1& entity) {
  if (mCueAnimId != -1) {
    mDelay -= dt;
    if (mDelay <= 0.f) {
      anim.SetAnimation(CAnimPlaybackParmsMP1(mCueAnimId, CAnimPlaybackParmsMP1::ELoop(mLoopState == 1), false));
      mDelay = 0.f;
      mCueAnimId = -1;
    }
  } else if (!anim.IsAnimTimeRemaining(0.001f)) {
    switch (mLoopState) {
    case 0:
      SetAnim(anim, mGunId, mSetId, 1, mgr, entity, 0.f);
      break;
    case 2:
      mLoopState = -1;
      return true;
    default:
      break;
    }
  }
  return false;
}

int CGSFreeLookMP1::SetAnim(CAnimDataMP1& anim, int gunId, int setId, int loopState, CStateManager&,
                            CEntityMP1& entity, float delay) {
  if (mIdle) {
    loopState = 1;
  }
  mIdle = false;
  const CPASAnimParmData parms(SamusGun::kAS_FreeLook, CPASAnimParm::FromInt32(gunId), CPASAnimParm::FromInt32(setId),
                               CPASAnimParm::FromEnum(loopState));
  const CPASSearchResult best = anim.FindBestPASAnimation(parms, entity.Area()->Random(), -1);
  const CPASAnimParm set = anim.GetAnimState(SamusGun::kAS_FreeLook)->GetAnimParmDataByIndex(best.mIndex, 1);
  mGunId = gunId;
  mSetId = set.GetInt32Value();
  mLoopState = loopState;
  if (delay == 0.f) {
    anim.SetAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::ELoop(loopState == 1), false));
  } else {
    mDelay = delay;
    mCueAnimId = best.second;
  }
  return best.second;
}
