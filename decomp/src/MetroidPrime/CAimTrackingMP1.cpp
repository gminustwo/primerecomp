#include "MetroidPrime/CAimTrackingMP1.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CSpacePirateHeadAim.hpp"
#include "Kyoto/Animation/CSysAnimResourcesRef.hpp"
#include "Kyoto/Animation/CTimeMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CAimTrackingMP1::CAimTrackingMP1() : mTarget(kInvalidUniqueId), mTime(0.f), mActive(false) {}

CAimTrackingMP1::~CAimTrackingMP1() {}

bool CAimTrackingMP1::Init(CAnimDataMP1& anim, const CStringHashedCase& name) {
  CChar* chr = anim.GetChar();
  rstl::intrusive_ptr< CCharSolver > solver = chr->GetProcedural(name);
  if (solver.get() == nullptr) {
    solver = CSysAnimResourcesRef::CreateProcedural(chr, name);
  }
  mAim.assign(static_cast< CSpacePirateHeadAim* >(solver.get()));
  return mAim.get() != nullptr;
}

void CAimTrackingMP1::SetActive(bool active) { mActive = active; }

void CAimTrackingMP1::SetTarget(TUniqueId target) { mTarget = target; }

void CAimTrackingMP1::Update(float dt) {
  mTime = CTimeMath::skNativePrecisionIntInv32 *
          __builtin_floorf(CTimeMath::skNativePrecisionInt32 * (mTime + CTimeMath::skNativeRate32 * dt) + 0.5f);
}

void CAimTrackingMP1::PreRender(const CStateManager& mgr, CAnimDataMP1& anim, bool canTrack) {
  CSpacePirateHeadAim* aim = mAim.get();
  CChar* chr = anim.GetChar();
  if (aim != nullptr && chr != nullptr) {
    const CActorMP1* target = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mTarget));
    if (target != nullptr && canTrack && mActive) {
      aim->SetAimLocationWorld(*chr, target->GetAimPosition(mgr, 0.f));
      aim->Start();
    } else {
      aim->Stop(false);
    }
    chr->BuildPose();
    aim->Update(*chr, mTime);
    mTime = 0.f;
  }
}
