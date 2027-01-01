#include "MetroidPrime/ScriptObjects/CSustainedPlayerDamageMP1.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

CSustainedPlayerDamageMP1::CSustainedPlayerDamageMP1(const CEntityInfoMP1& info, const CDamageInfoMP1& damage,
                                                     float duration)
: CEntityMP1(info), mDamage(damage), mDuration(duration), mTime(0.f), mDamaging(false) {}

void CSustainedPlayerDamageMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (mTime > mDuration) {
    StopDamaging(mgr);
    GameLogicMP1(mgr).DeleteObjectRequest(*this);
  } else {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    logic.ApplyDamage(mgr, GetUniqueId(), logic.GetPlayer()->GetUniqueId(), GetUniqueId(),
                      mDamage.MakeScaledForTime(dt), NStateManagerLogicDefaults::default_damage_filter(),
                      NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(), true);
  }
  mTime += dt;
}

void CSustainedPlayerDamageMP1::StopDamaging(CStateManager& mgr) {
  if (!mDamaging) {
    return;
  }
  if (CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer()) {
    player->PopSustainedDamage(mgr);
  }
  mDamaging = false;
}

void CSustainedPlayerDamageMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    if (CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer()) {
      player->PushSustainedDamage(mgr);
      mDamaging = true;
    }
    break;
  case kSM_Deleted:
    StopDamaging(mgr);
    break;
  default:
    break;
  }
}
