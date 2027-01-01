#include "MetroidPrime/HUD/CReticleCombatAiming.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"
#include "rstl/string.hpp"

using namespace NGuiReticlesMP1;

static const int kNumArms = 3;
static const float kMaxScaleStep = 0.2f;

CReticleCombatAiming::CReticleCombatAiming()
: CReticle(TFlags(0), TReticleStates(1 << kRS_Combat | 1 << kRS_XRay | 1 << kRS_Thermal))
, mCenter(gpResourceStore->GetObj("CMDL_CombatAimingCenter"))
, mArm(gpResourceStore->GetObj("CMDL_CombatAimingArm_Top"))
, mScale(1.0f)
, mOnTarget(0.0f) {
  mRotations.reserve(kNumArms);
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(0.0f)));
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(2.0943952f)));
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(4.1887903f)));
  mScale = gpTweakTargeting->mReticule.x0_;
}

void CReticleCombatAiming::Touch(IObjectStore& store, const CObjectId& area,
                                 const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (!mCenter.IsValid()) {
    mCenter.InitializeProxy(store, area, scene,
                            rstl::string_l("ReticleCombatAimingCenter").data());
  }
  if (!mArm.IsValid()) {
    mArm.InitializeProxy(store, area, scene, rstl::string_l("ReticleCombatAimingArm").data());
  }
}

static inline bool is_enemy(TUniqueId id, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
  if (actor == nullptr) {
    return false;
  }
  if (actor->GetX1a8_29()) {
    return true;
  }
  if (const CCollisionActorMP1* part = TCastToConstPtr< CCollisionActorMP1 >(actor)) {
    const CActorMP1* owner =
        TCastToConstPtr< CActorMP1 >(logic.GetObjectById(part->GetOwnerId()));
    return owner != nullptr && owner->GetX1a8_29();
  }
  return false;
}

void CReticleCombatAiming::Update(float dt, const CStateManager& mgr, SUpdateData& data) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1& player = *logic.GetPlayer();
  if (!mCenter.IsValid() || !mArm.IsValid() ||
      player.GetGunHolsterState() == CPlayerMP1::kGH_Holstered ||
      !ValidReticleState(data.mState)) {
    SetShouldRender(false);
    return;
  }
  const bool offScreen = data.IsOffScreen();
  SetShouldRender(!offScreen);
  if (offScreen) {
    return;
  }

  const CAimingCursorMP1& cursor = player.GetAimingCursor();
  mCenter.mPosition = cursor.GetCursorOnPlane();
  mArm.mPosition = gpTweakTargeting->mReticule.x40_;

  const float distance = (cursor.GetCursorInWorld() - player.GetTranslation()).Magnitude();
  const CTweakTargetingMP1::SReticuleTweaks& tweaks = gpTweakTargeting->mReticule;
  const float armStep = tweaks.x50_.EvaluateAt(distance, nullptr) - mArm.mScale;
  const float centerStep = tweaks.x88_.EvaluateAt(distance, nullptr) - mCenter.mScale;
  const float armScale =
      mArm.mScale +
      CMath::FastMin(CMath::FastMax(-kMaxScaleStep, armStep), kMaxScaleStep);
  const float centerScale =
      mCenter.mScale +
      CMath::FastMin(CMath::FastMax(-kMaxScaleStep, centerStep), kMaxScaleStep);
  const float minArmScale = gpTweakTargeting->GetMinCombatArmScale();
  mArm.mScale = CMath::FastMin(CMath::FastMax(minArmScale, armScale),
                               gpTweakTargeting->GetMaxCombatArmScale());
  const float minCenterScale = gpTweakTargeting->GetMinCombatCenterScale();
  mCenter.mScale = CMath::FastMin(CMath::FastMax(minCenterScale, centerScale),
                                  gpTweakTargeting->GetMaxCombatCenterScale());

  CColor4f armColor = gpTweakTargeting->mReticule.x4_.mColor;
  CColor4f armTargetColor = gpTweakTargeting->mReticule.x18_.mColor;
  const float armAlpha = gpTweakTargeting->mReticule.x4_.mAlpha;
  const float armTargetAlpha = gpTweakTargeting->mReticule.x18_.mAlpha;
  if (data.mState == kRS_Thermal) {
    armColor = gpTweakTargeting->mReticule.x238_;
    armTargetColor = gpTweakTargeting->mReticule.x248_;
  } else if (data.mState == kRS_XRay) {
    armColor = gpTweakTargeting->mReticule.x218_;
    armTargetColor = gpTweakTargeting->mReticule.x228_;
  }
  const CColor4f centerColor = armColor;
  const CColor4f centerTargetColor = armTargetColor;

  const TUniqueId id = cursor.GetCursorObjectId();
  const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
  const bool onTarget = actor != nullptr && actor->GetActive() && is_enemy(id, mgr);
  const float step = 1.0f / gpTweakTargeting->mReticule.xc0_ * dt * (onTarget ? 1.0f : -1.0f);
  mOnTarget = CMath::FastMin(CMath::FastMax(0.0f, mOnTarget + step), 1.0f);

  mCenter.mColor = CColor4f::Lerp(centerColor, centerTargetColor, mOnTarget);
  mCenter.mAlpha = data.mAlpha * cursor.GetCursorAlpha();
  mArm.mColor = CColor4f::Lerp(armColor, armTargetColor, mOnTarget);
  const float alpha = CMath::FastMin(
      cursor.GetCursorAlpha(), armTargetAlpha + (armAlpha - armTargetAlpha) * mOnTarget);
  mArm.mAlpha = data.mAlpha * CMath::FastMin(CMath::FastMax(0.0f, alpha), 1.0f);

  if (data.ShowOffScreen()) {
    const CColor4f& color = get_offscreen_color();
    mCenter.mColor = with_alpha(color, cursor.GetCursorAlpha() * color.GetAlpha());
    mCenter.mAlpha *= data.GetOffScreenAlpha();
    mArm.mColor = mCenter.mColor;
    mArm.mAlpha *= data.GetOffScreenAlpha();
  }

  mCenter.mFlags = CModelFlagsMPT::AlphaBlended(with_alpha(mCenter.mColor, mCenter.mAlpha))
                       .DepthCompareUpdate(false, false)
                       .CullModeOff();
  mArm.mFlags = CModelFlagsMPT::AlphaBlended(with_alpha(mArm.mColor, mArm.mAlpha))
                    .DepthCompareUpdate(false, false)
                    .CullModeOff();
}

void CReticleCombatAiming::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                                const SUpdateData& data) const {
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  const CTransform4f xf(rotation, mCenter.mPosition);
  const CTransform4f centerScale(build_scale(mCenter.mScale * mScale), CVector3f::skZeroVector);
  mCenter.RenderPreHUD(state, xf * centerScale);
  const CTransform4f armOffset(build_scale(mArm.mScale * mScale), mArm.mPosition);
  for (int i = 0; i < kNumArms; ++i) {
    mArm.RenderPreHUD(state, xf * mRotations[i] * armOffset);
  }
}
