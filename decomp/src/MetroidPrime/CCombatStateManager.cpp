#include "MetroidPrime/CCombatStateManager.hpp"

#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NActorUtils.hpp"

CCombatStateManager::CCombatStateManager()
: mInCombatArea(false), x1_(false), mTimeSinceCombat(3.4028235e+38f), mTimeInCombat(0.f) {}

void CCombatStateManager::Update(const CStateManager& mgr, float dt) {
  NActorUtils::find_active_ai_in_area(mgr, mgr.AreaManager()->GetCurrentAreaId(),
                                      NActorUtils::CEnemyTargetingPlayerPredicate(), mEnemies);
  x1_ = false;
  if (mInCombatArea || !mEnemies.empty()) {
    mTimeSinceCombat = 0.f;
    mTimeInCombat += dt;
  } else {
    mTimeSinceCombat += dt;
    mTimeInCombat = 0.f;
  }
}
