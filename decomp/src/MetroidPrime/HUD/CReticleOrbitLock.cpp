#include "MetroidPrime/HUD/CReticleOrbitLock.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"
#include "rstl/string.hpp"

using namespace NGuiReticlesMP1;

static const int kNumArms = 3;
static const float kDegreesPerArm = 120.0f;
static const float kDegToRad = 0.017453292f;

CReticleOrbitLock::CReticleOrbitLock()
: CReticle(TFlags(0), TReticleStates(1 << kRS_Combat))
, mArm(gpResourceStore->GetObj("CMDL_OrbitLockArm"))
, mBase(gpResourceStore->GetObj("CMDL_OrbitLockBase"))
, mBrackets(gpResourceStore->GetObj("CMDL_OrbitLockBrackets"))
, mTech(gpResourceStore->GetObj("CMDL_OrbitLockTech")) {
  mRotations.reserve(kNumArms);
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(0.0f)));
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(2.0943952f)));
  mRotations.push_back(CTransform4f::RotateZ(CRelAngle::FromRadians(4.1887903f)));

  const CTweakTargetingMP1::SReticuleTweaks& tweaks = gpTweakTargeting->mReticule;
  mArm.mScale = tweaks.xc8_;
  mBase.mPosition = tweaks.xf4_;
  mBase.mColor = tweaks.xe0_.mColor;
  mBase.mAlpha = tweaks.xe0_.mAlpha;
  mBrackets.mScale = tweaks.x1b4_;
  mTech.mScale = tweaks.x1c0_;
}

void CReticleOrbitLock::Touch(IObjectStore& store, const CObjectId& area,
                              const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (!mArm.IsValid()) {
    mArm.InitializeProxy(store, area, scene, rstl::string_l("ReticleOrbitLockArm").data());
  }
  if (!mBase.IsValid()) {
    mBase.InitializeProxy(store, area, scene, rstl::string_l("ReticleOrbitBase").data());
  }
  if (!mBrackets.IsValid()) {
    mBrackets.InitializeProxy(store, area, scene,
                              rstl::string_l("ReticleOrbitLockBrackets").data());
  }
  if (!mTech.IsValid()) {
    mTech.InitializeProxy(store, area, scene, rstl::string_l("ReticleOrbitLockTech").data());
  }
}

void CReticleOrbitLock::Update(float dt, const CStateManager& mgr, SUpdateData& data) {
  UpdateOrbitLock(dt, mgr, data);
  SetShouldRender(mTarget.mShouldRender);
}

static inline void set_color(SModelData& model, const CColor4f& color, float alpha,
                             CModelFlagsMPT::TFlags flags) {
  model.mColor = color;
  model.mAlpha = alpha;
  model.mFlags = CModelFlagsMPT::AlphaBlended(with_alpha(color, alpha))
                     .DepthCompareUpdate(true, false)
                     .CullModeOff()
                     .WithOtherFlags(flags);
}

void CReticleOrbitLock::UpdateOrbitLock(float dt, const CStateManager& mgr,
                                        const SUpdateData& data) {
  static const CModelFlagsMPT::TFlags skFlags(1 << 11);
  mTarget.Update(mgr, data, dt);
  if (!mTarget.mShouldRender) {
    return;
  }
  const CVector3f position = get_reticle_position(mgr, mTarget.mPosition);
  const CTweakTargetingMP1::SReticuleTweaks& tweaks = gpTweakTargeting->mReticule;
  const CColor4f startColor = tweaks.xcc_.mColor;
  const float t = mTarget.mTime / tweaks.x150_;
  const float move = CMath::FastMin(
      CMath::FastMax(0.0f, (data.mLockTime - tweaks.x1a8_) / tweaks.x1ac_), 1.0f);
  // The arms go to the nearest third of a turn.
  if (mTarget.mStartAngle < 0.0f) {
    const float end = mTarget.mStartAngle < kDegreesPerArm * -0.5f ? -kDegreesPerArm : 0.0f;
    mTarget.mAngle =
        CRelAngle::FromRadians((mTarget.mStartAngle + (end - mTarget.mStartAngle) * move) * kDegToRad);
  } else {
    mTarget.mAngle = CRelAngle::FromRadians(-kDegreesPerArm * kDegToRad);
  }
  const float startScale = tweaks.x1b0_;
  const float alpha =
      CMath::FastMin(CMath::FastMax(0.0f, t * 2.0f - 1.0f), 1.0f) * data.mAlpha;

  CColor4f armColor(0.0f, 0.0f, 0.0f, 0.0f);
  if (data.mLocking) {
    const CColor4f color = mTarget.x28_3_ ? tweaks.x138_.mColor : tweaks.xe0_.mColor;
    armColor = CColor4f::Lerp(startColor, color, t);
  }
  set_color(mArm, armColor, data.mAlpha, skFlags);
  mArm.mPosition = position;

  const CColor4f baseColor =
      mTarget.x28_3_ ? gpTweakTargeting->mReticule.x138_.mColor : gpTweakTargeting->mReticule.x16c_.mColor;
  set_color(mBase, CColor4f::Lerp(startColor, baseColor, t), alpha, skFlags);
  mBase.mPosition = position;
  mBase.mScale = startScale + move * (gpTweakTargeting->mReticule.xc8_ - startScale);

  const CColor4f bracketsColor =
      mTarget.x28_3_ ? gpTweakTargeting->mReticule.x138_.mColor : gpTweakTargeting->mReticule.x180_.mColor;
  mBrackets.mPosition = position;
  set_color(mBrackets, CColor4f::Lerp(startColor, bracketsColor, t), alpha, skFlags);
  mBrackets.mScale = startScale + move * (gpTweakTargeting->mReticule.x1b4_ - startScale);

  mTech.mPosition = position;
  mTech.mAngle = CRelAngle::FromRadians(
      mTech.mAngle.AsRadians() + gpTweakTargeting->mReticule.x1cc_ * dt * kDegToRad);
  const CColor4f techColor =
      mTarget.x28_3_ ? gpTweakTargeting->mReticule.x138_.mColor : gpTweakTargeting->mReticule.x194_.mColor;
  set_color(mTech, CColor4f::Lerp(startColor, techColor, t), alpha, skFlags);
  mTech.mScale = startScale + move * (gpTweakTargeting->mReticule.x1c0_ - startScale);
}

void CReticleOrbitLock::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                             const SUpdateData& data) const {
  if (!mTarget.mShouldRender) {
    return;
  }
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  const CTransform4f armOffset(build_scale(mArm.mScale), gpTweakTargeting->mReticule.x100_);
  const CTransform4f xf(rotation, mArm.mPosition);
  const CTransform4f baseOffset(build_scale(mBase.mScale), gpTweakTargeting->mReticule.xf4_);
  const CTransform4f turn = CTransform4f::RotateZ(mTarget.mAngle);
  for (int i = 0; i < kNumArms; ++i) {
    if (mTarget.mHasTarget) {
      mArm.RenderPreHUD(state, xf * turn * mRotations[i] * armOffset);
    }
    mBase.RenderPreHUD(state, xf * mRotations[i] * baseOffset);
  }

  const CTransform4f bracketsXf(rotation, mBrackets.mPosition);
  mBrackets.RenderPreHUD(state, bracketsXf * CTransform4f::Scale(mBrackets.mScale));

  if (mTech.mAlpha > 0.0f) {
    const CTransform4f spin(CMatrix3f::RotateZ(CRelAngle(mTech.mAngle)) *
                                build_scale(mTech.mScale),
                            CVector3f::skZeroVector);
    mTech.RenderPreHUD(state, CTransform4f(rotation, mTech.mPosition) * turn * spin);
  }
}

void CReticleOrbitLock::SOrbitLockTargetData::Update(const CStateManager& mgr,
                                                     const SUpdateData& data, float dt) {
  const TUniqueId target = data.mOrbitTarget;
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* player = logic.GetPlayer();
  if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(target))) {
    mPosition = actor->GetOrbitPosition(mgr);
  } else {
    mPosition = data.mLockTime > 0.0f ? mPosition : CVector3f::skZeroVector;
  }

  if (target != kInvalidUniqueId && !mHasTarget) {
    mTime = 0.0f;
    x18_ = 0.0f;
    NMP1AudioUtils::CSfxManager::SfxStart(data.mIsGrappleTarget
                                              ? NMP1AudioSounds::SFXui_x_graplock_00_oneshot
                                              : NMP1AudioSounds::SFXui_x_lockon_00_oneshot,
                                          CObjectId::Invalid(), kInvalidUniqueId, 0x7f, 0x40, true, 0x7f, false, 0);
  }

  const CTweakTargetingMP1::SReticuleTweaks& tweaks = gpTweakTargeting->mReticule;
  const float step = target != kInvalidUniqueId ? dt : -dt;
  mTime = CMath::FastMin(CMath::FastMax(0.0f, mTime + step), tweaks.x150_);
  x18_ = CMath::FastMin(CMath::FastMax(0.0f, x18_ + step), tweaks.x154_);
  float down = 1.0f;
  if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed && tweaks.x1d8_ > 0.0f) {
    down = tweaks.x1d4_ / tweaks.x1d8_ * dt;
  }
  x10_ = CMath::FastMin(CMath::FastMax(0.0f, x10_ - down), tweaks.x1d4_);

  mHasTarget = target != kInvalidUniqueId;
  mTarget = target;
  x28_3_ = false;
  mShouldRender = !data.mIsGrappleTarget &&
                  (data.mLockEnded || target != kInvalidUniqueId ||
                   data.mNextOrbitTarget != kInvalidUniqueId) &&
                  (data.mLockTime > 0.0f || data.mLockStarted);
  if (data.mLockStarted) {
    const float angle = data.mIndicatorAngle * 57.295776f;
    mStartAngle = angle - float(uint(angle / kDegreesPerArm) + 1) * kDegreesPerArm;
  }
}

CReticleOrbitLock::SOrbitLockTargetData::SOrbitLockTargetData()
: mTarget(kInvalidUniqueId)
, mPosition(0.0f, 0.0f, 0.0f)
, x10_(1.0f)
, mTime(0.0f)
, x18_(0.0f)
, mStartAngle(0.0f)
, mAngle(CRelAngle::FromRadians(0.0f))
, x24_(0.0f)
, x28_0_(false)
, mHasTarget(false)
, x28_3_(false) {}
