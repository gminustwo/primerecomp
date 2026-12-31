// Alone in its file: the callers pass a state manager that this function ignores. The game's compiler kept that
// argument, today's drops it wherever it can see the function.
#include "MetroidPrime/ScriptObjects/CScriptGunTurretMP1.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"

void CScriptGunTurretMP1::PlayAdditiveChargingAnimation(CStateManager&) {
  if (mState == kTS_Firing) {
    if (mAdditiveChargeAnim == -1) {
      const CPASAnimParmData parms(pas::kAS_AdditiveReaction, CPASAnimParm::FromEnum(2));
      CAnimDataMP1* const anim = AnimationData();
      const rstl::pair< float, int > best = anim->FindBestPASAnimation(parms, Area()->Random(), -1);
      if (best.first > 0.f) {
        mAdditiveChargeAnim = best.second;
        anim->AddAdditiveAnimation(mAdditiveChargeAnim, 1.f, true, false);
      }
    }
  } else if (mAdditiveChargeAnim != -1) {
    AnimationData()->DelAdditiveAnimation(mAdditiveChargeAnim);
    mAdditiveChargeAnim = -1;
  }
}
