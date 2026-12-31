#include "MetroidPrime/Weapons/GunController/CGSComboFireMP1.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Weapons/GunController/SamusGun.hpp"

CGSComboFireMP1::CGSComboFireMP1()
: mDelay(0.f), mLoopState(-1), mCueAnimId(-1), mGunId(-1), mOver(false), mIdle(false) {}

bool CGSComboFireMP1::Update(CAnimDataMP1& anim, float dt, CStateManager& mgr, CEntityMP1& entity) {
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
      SetAnim(anim, mGunId, 1, mgr, entity, 0.f);
      switch (mGunId) {
      case 0:
      case 1:
      case 4:
        mOver = true;
        break;
      default:
        break;
      }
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

int CGSComboFireMP1::SetAnim(CAnimDataMP1& anim, int gunId, int loopState, CStateManager&, CEntityMP1& entity,
                             float delay) {
  if (mIdle) {
    loopState = 2;
  }
  mIdle = false;
  const CPASAnimParmData parms(SamusGun::kAS_ComboFire, CPASAnimParm::FromInt32(gunId),
                               CPASAnimParm::FromEnum(loopState));
  const CPASSearchResult best = anim.FindBestPASAnimation(parms, entity.Area()->Random(), -1);
  mGunId = gunId;
  mLoopState = loopState;
  mOver = false;
  if (delay == 0.f) {
    anim.SetAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::ELoop(loopState == 1), false));
  } else {
    mDelay = delay;
    mCueAnimId = best.second;
  }
  return best.second;
}
