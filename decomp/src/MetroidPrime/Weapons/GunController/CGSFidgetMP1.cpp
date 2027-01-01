#include "MetroidPrime/Weapons/GunController/CGSFidgetMP1.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"

static const int skFidgetState = 0x57dbe1a6; // guess

CGSFidgetMP1::CGSFidgetMP1() : mType(-1), mGunId(-1), mAnimSet(-1) {}

bool CGSFidgetMP1::Update(CAnimDataMP1& anim, float, CStateManager&) { return !anim.IsAnimTimeRemaining(0.001f); }

int CGSFidgetMP1::SetAnim(CAnimDataMP1& anim, int type, int gunId, int animSet, CStateManager&, CEntityMP1& entity) {
  const CPASAnimParmData parms(skFidgetState, CPASAnimParm::FromEnum(type), CPASAnimParm::FromInt32(gunId),
                               CPASAnimParm::FromInt32(animSet));
  const CPASSearchResult best = anim.FindBestPASAnimation(parms, entity.Area()->Random(), -1);
  const bool loop = anim.GetAnimState(skFidgetState)->GetAnimParmDataByIndex(best.mIndex, 3).GetBoolValue();
  mGunId = gunId;
  mAnimSet = animSet;
  if (best.second != -1) {
    anim.SetAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::ELoop(loop), false));
  }
  return best.second;
}

void CGSFidgetMP1::UnLoadAnim() {}

void CGSFidgetMP1::LoadAnimAsync(CAnimDataMP1&, int, int, int, CStateManager&) {}

bool CGSFidgetMP1::IsAnimLoaded() const { return true; }
