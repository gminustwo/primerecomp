#include "MetroidPrime/BodyState/CBSDieMP1.hpp"

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"

CBSDieMP1::CBSDieMP1()
: mRemTime(0.0f)
, mIsDead(false) {}

void CBSDieMP1::Start(CBodyControllerMP1& bc, CStateManager& mgr) {
  const CAnimDataMP1* const animData = bc.GetAnimData();
  const int fallState = bc.GetFallState();

  bool shouldReset = true;

  if (bc.ShouldPlayDeathAnims()) {
    const CPASAnimParmData parms(pas::kAS_Death, CPASAnimParm::FromEnum(fallState));
    const CPASSearchResult best =
        animData->FindBestPASAnimation(parms, bc.GetOwner().Area()->Random(), -1);
    if (best.first > 0.f) {
      bc.SetCurrentAnimation(
          CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_No, false));
      mRemTime = bc.GetAnimTimeRemaining();
      shouldReset = false;
    }
  }

  if (shouldReset) {
    bc.EnableAnimation(false);
    mRemTime = bc.ShouldPlayDeathAnims() ? 3.f : 4.f;
  }

  mIsDead = false;
}

pas::EAnimationState CBSDieMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  mRemTime -= dt;
  if (mRemTime <= 0.f) {
    bc.EnableAnimation(false);
    mIsDead = true;
  }
  return pas::kAS_Invalid;
}

void CBSDieMP1::Shutdown(CBodyControllerMP1& p1) {}
