#include "MetroidPrime/Weapons/GunController/CGunControllerMP1.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Weapons/GunController/SamusGun.hpp"

CGunControllerMP1::CGunControllerMP1(CModelDataMP1& modelData)
: mModelData(modelData), mGunState(kGS_Inactive), mCurAnimId(-1), mAnimDone(true), mEnteredComboFire(false) {}

void CGunControllerMP1::EnterFreeLook(CStateManager& mgr, int gunId, CEntityMP1& entity, int setId) {
  if (mGunState == kGS_ComboFire || mEnteredComboFire) {
    mFreeLook.SetLoopState(mComboFire.GetLoopState());
  } else {
    mCurAnimId = mFreeLook.SetAnim(*mModelData.AnimationData(), gunId, setId, 0, mgr, entity, 0.f);
  }
  mGunState = kGS_FreeLook;
}

void CGunControllerMP1::EnterComboFire(CStateManager& mgr, int gunId, CEntityMP1& entity) {
  if (mGunState == kGS_FreeLook) {
    mComboFire.SetLoopState(mFreeLook.GetLoopState());
  } else {
    mCurAnimId = mComboFire.SetAnim(*mModelData.AnimationData(), gunId, 0, mgr, entity, 0.f);
  }
  mGunState = kGS_ComboFire;
  mEnteredComboFire = true;
}

void CGunControllerMP1::EnterFidget(CStateManager& mgr, int type, int gunId, int animSet, CEntityMP1& entity) {
  mCurAnimId = mFidget.SetAnim(*mModelData.AnimationData(), type, gunId, animSet, mgr, entity);
  mGunState = kGS_Fidget;
}

void CGunControllerMP1::EnterStruck(CStateManager&, float angle, bool bigStrike, bool notInFreeLook,
                                    CEntityMP1& entity) {
  switch (mGunState) {
  case kGS_Inactive:
  case kGS_Fidget:
    break;
  case kGS_FreeLook:
    mFreeLook.SetIdle(true);
    break;
  default:
    return;
  }
  const CPASAnimParmData parms(SamusGun::kAS_Struck, CPASAnimParm::FromInt32(mFreeLook.GetGunId()),
                               CPASAnimParm::FromReal32(angle), CPASAnimParm::FromBool(bigStrike),
                               CPASAnimParm::FromBool(notInFreeLook));
  CAnimDataMP1& anim = *mModelData.AnimationData();
  const CPASSearchResult best = anim.FindBestPASAnimation(parms, entity.Area()->Random(), -1);
  anim.SetAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  mGunState = bigStrike ? kGS_BigStrike : kGS_Struck;
  mCurAnimId = best.second;
}

void CGunControllerMP1::LoadFidgetAnimAsync(CStateManager& mgr, int type, int gunId, int animSet) {
  mFidget.LoadAnimAsync(*mModelData.AnimationData(), type, gunId, animSet, mgr);
}

bool CGunControllerMP1::Update(float dt, CStateManager& mgr, CEntityMP1& entity) {
  CAnimDataMP1* const anim = mModelData.AnimationData();
  if (anim == nullptr) {
    return false;
  }
  mAnimDone = false;
  switch (mGunState) {
  case kGS_FreeLook:
    mAnimDone = mFreeLook.Update(*anim, dt, mgr, entity);
    if (mEnteredComboFire && mAnimDone) {
      EnterComboFire(mgr, mFreeLook.GetGunId(), entity);
      mAnimDone = false;
    }
    break;
  case kGS_ComboFire:
    mAnimDone = mComboFire.Update(*anim, dt, mgr, entity);
    break;
  case kGS_Fidget:
    mAnimDone = mFidget.Update(*anim, dt, mgr);
    break;
  case kGS_Struck:
    if (!anim->IsAnimTimeRemaining(0.001f)) {
      mCurAnimId = mFreeLook.SetAnim(*mModelData.AnimationData(), mFreeLook.GetGunId(), mFreeLook.GetSetId(), 0, mgr,
                                     entity, 0.f);
      mGunState = kGS_FreeLook;
    }
    break;
  case kGS_BigStrike:
    mAnimDone = !anim->IsAnimTimeRemaining(0.001f);
    break;
  default:
    break;
  }
  if (mAnimDone) {
    mGunState = kGS_Inactive;
    mEnteredComboFire = false;
    return true;
  }
  return false;
}

void CGunControllerMP1::EnterIdle(CStateManager&, CEntityMP1& entity) {
  CPASAnimParm parm = CPASAnimParm::NoParameter();
  switch (mGunState) {
  case kGS_ComboFire:
    parm = CPASAnimParm::FromEnum(1);
    mComboFire.SetIdle(true);
    break;
  case kGS_FreeLook:
    parm = CPASAnimParm::FromEnum(1);
    mFreeLook.SetIdle(true);
    break;
  default:
    return;
  }
  CAnimDataMP1& anim = *mModelData.AnimationData();
  const CPASSearchResult best =
      anim.FindBestPASAnimation(CPASAnimParmData(SamusGun::kAS_Idle, parm), entity.Area()->Random(), -1);
  anim.SetAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  mGunState = kGS_Idle;
  mCurAnimId = best.second;
  mEnteredComboFire = false;
}

void CGunControllerMP1::ReturnToDefault(CStateManager& mgr, CEntityMP1& entity, float dt, bool setState) {
  CAnimDataMP1& anim = *mModelData.AnimationData();
  switch (mGunState) {
  case kGS_ComboFire:
    mCurAnimId = mComboFire.SetAnim(anim, mComboFire.GetGunId(), 2, mgr, entity, dt);
    break;
  case kGS_Struck:
    mGunState = kGS_FreeLook;
    // fall through
  case kGS_Idle:
    mFreeLook.SetIdle(false);
    // fall through
  case kGS_FreeLook:
    if (!setState) {
      mCurAnimId = mFreeLook.SetAnim(anim, mFreeLook.GetGunId(), mFreeLook.GetSetId(), 2, mgr, entity, dt);
      mEnteredComboFire = false;
    }
    break;
  case kGS_Fidget:
    ReturnToBasePosition(mgr, entity);
    break;
  case kGS_BigStrike:
    mFreeLook.SetIdle(false);
    break;
  default:
    break;
  }
  if (setState) {
    mGunState = kGS_Default;
  }
}

void CGunControllerMP1::ReturnToBasePosition(CStateManager&, CEntityMP1& entity) {
  CAnimDataMP1& anim = *mModelData.AnimationData();
  const CPASSearchResult best =
      anim.FindBestPASAnimation(CPASAnimParmData(0x3703cd9), entity.Area()->Random(), -1);
  anim.SetAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
  mCurAnimId = best.second;
  mEnteredComboFire = false;
}

void CGunControllerMP1::Reset() {
  mAnimDone = true;
  mEnteredComboFire = false;
  mGunState = kGS_Inactive;
}
