#include "MetroidPrime/Components/CImpulseDriverGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorKeyframeGOC.hpp"
#include "MetroidPrime/Components/CSimpleSoundGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrImpulseDriver.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethodVisitor.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_PositiveImpulse = {0xcf337288};
static const NScriptMsg::EScriptEvent skSE_PositiveImpulseEnded = {0x6f0480e3};
static const NScriptMsg::EScriptEvent skSE_NegativeImpulse = {0x4f9b5797};
static const NScriptMsg::EScriptEvent skSE_NegativeImpulseEnded = {0x9bcf6b08};
static const NScriptMsg::EScriptEvent skSE_ReachedMinCharge = {0xe9eb1fdc};
static const NScriptMsg::EScriptEvent skSE_ReachedMaxCharge = {0x8f71b77a};
static const NScriptMsg::EScriptEvent skSE_ReachedMaxPositiveRate = {0x73549ebf};
static const NScriptMsg::EScriptEvent skSE_ReachedMaxNegativeRate = {0xd3cdb034};
static const NScriptMsg::EScriptEvent skSE_ReachedMinRate = {0xf28bdc5c};
static const NScriptMsg::EScriptEvent skSE_StoppedRising = {0xd239dc31};
static const NScriptMsg::EScriptEvent skSE_StoppedFalling = {0x1f3b89c9};
static const NScriptMsg::EScriptEvent skSE_FellBelow = {0x63827927};
static const NScriptMsg::EScriptEvent skSE_RoseAbove = {0x54ad8e7e};
static const NScriptMsg::EScriptEvent skSE_ReachedTemporaryMax = {0x46ad1bd8};
static const NScriptMsg::EScriptEvent skConditionEvents[] = {{0xd0b89884}, {0xb1fd4a16}, {0x1cda9057}, {0x2bd4d5ee},
                                                             {0x6bf61eb5}, {0xb35191b9}, {0x49fdf73a}, {0xe7b06242},
                                                             {0x023a8c13}, {0xe80c111c}};
static const NScriptMsg::EScriptLink skSL_RateObjects = {0xae9d6965};
static const NScriptMsg::EScriptLink skSL_GridObjects = {0x382d6bb8};
static const NScriptMsg::EScriptLink skSL_SoundPosition = {0xde381c10};
static const NScriptMsg::EScriptLink skSL_Sound = {0x2dcbc623};
static const NScriptMsg::EScriptLink skSL_PositiveSound = {0x9ad23d62};
static const NScriptMsg::EScriptLink skSL_NegativeSound = {0xcb560925};
static const float skMaxCharge = 100.f;

namespace {
class CSetRateVisitor : public IRenderMethodVisitorNc {
public:
  inline explicit CSetRateVisitor(float rate)
  : mRate(rate) {}
  void Visit(CStateManager& mgr, IRenderMethod& method) override {
    if (CChar* const character = method.Character()) {
      character->SetPlaybackRate(mRate);
    }
  }

private:
  float mRate;
};

class CSetGridVisitor : public IRenderMethodVisitorNc {
public:
  inline explicit CSetGridVisitor(const CVector2f& parameters)
  : mParameters(parameters) {}
  void Visit(CStateManager& mgr, IRenderMethod& method) override {
    if (CChar* const character = method.Character()) {
      const rstl::optional_object< int > anim = character->GetRightMostAnimationId();
      if (anim.valid()) {
        character->SetGridParameters(*anim, mParameters);
      }
    }
  }

private:
  CVector2f mParameters;
};
} // namespace

static inline CSimpleSoundGOC* LinkedSound(CStateManager& mgr, const CGameObjectComponent& owner,
                                           NScriptMsg::EScriptLink link) {
  return static_cast< CSimpleSoundGOC* >(
      mgr.ObjectManager().ComponentById(owner.FindLinkedObject(mgr.GetObjectManager(), link)));
}

COMPONENT_CASTS_SOURCE(CImpulseDriverGOC, 0xc0281ae7)

COMPONENT_TYPE_SOURCE(CImpulseDriverGOC, 0xc0281ae7)

COMPONENT_INTERFACE_SOURCE(CImpulseDriverGOC, 0xc0281ae7)

void CImpulseDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x9934d1d:
    OnAction_ForceCharge(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x113a92bb:
    OnAction_PositiveImpulseWithDuration(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x1fd2670c:
    OnAction_PositiveImpulse(mgr, msg);
    break;
  case 0x20b5e122:
    OnAction_DisablePassive(mgr, msg);
    break;
  case 0x3c3cb12f:
    OnAction_QueryReachedMinCharge(mgr, msg);
    break;
  case 0x41065149:
    OnAction_ClearTemporaryMaxCapValue(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x9b6ba04e:
    OnAction_UnstickFromMax(mgr, msg);
    break;
  case 0xc2dfe23c:
    OnAction_ForceMinCharge(mgr, msg);
    break;
  case 0xc467b035:
    OnAction_KillNegativeImpulse(mgr, msg);
    break;
  case 0xc955e3fd:
    OnAction_SetTemporaryMaxCapValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xcb5f1c9a:
    OnAction_NegativeImpulseWithDuration(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xcdc9ea3c:
    OnAction_QueryReachedMaxCharge(mgr, msg);
    break;
  case 0xd7520d00:
    OnAction_EnablePassive(mgr, msg);
    break;
  case 0xdf27c4e3:
    OnAction_KillPositiveImpulse(mgr, msg);
    break;
  case 0xe2c91150:
    OnAction_NegativeImpulse(mgr, msg);
    break;
  case 0xe4a55b15:
    OnAction_ForceMaxCharge(mgr, msg);
    break;
  case 0xff5b5eaf:
    OnAction_KillAllImpulses(mgr, msg);
    break;
  }
}

void CImpulseDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CImpulseDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CImpulseDriverGOC::CImpulseDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CImpulseDriverGOC::Think)
, mCharge(CMath::FastMin(CMath::FastMax(0.f, Properties< SLdrImpulseDriver >().x78_), skMaxCharge))
, mChargeRate(0.f)
, mPhase(0.f)
, mSoundPosition(kInvalidUniqueId)
, mPositivePassive(false)
, mNegativePassive(false)
, mWasActive(false)
, mStuckAtMax(Properties< SLdrImpulseDriver >().x94_ && mCharge >= skMaxCharge)
, mDrivingPhases(false)
, mPassiveEnabled(true)
, mPositivePassiveDeceleration(Properties< SLdrImpulseDriver >().x8_.mPassiveDeceleration)
, mNegativePassiveDeceleration(Properties< SLdrImpulseDriver >().x20_.mPassiveDeceleration)
, mSoundTime(0.f)
, mPositiveSoundTime(0.f)
, mNegativeSoundTime(0.f)
, mLastSoundPosition(0.f, 0.f, 0.f) {}

CImpulseDriverGOC::~CImpulseDriverGOC() {}

NScriptMsg::EScriptAction CImpulseDriverGOC::GetPositiveImpulseWithDurationAction() {
  return {0x113a92bb};
}

NScriptMsg::EScriptAction CImpulseDriverGOC::GetNegativeImpulseWithDurationAction() {
  return {0xcb5f1c9a};
}

void CImpulseDriverGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mWasActive = IsReallyActive();
  mThinkSlot.SetActive(mWasActive);
  RebuildScriptDataCache(mgr);
  if (mWasActive) {
    ActivatePhaseDrivenObjects(mgr);
    PlaySound(mgr);
  }
}

void CImpulseDriverGOC::ActivatePhaseDrivenObjects(CStateManager& mgr) {
  mPhaseDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
  mPhaseDriver.ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
  mDrivingPhases = true;
}

void CImpulseDriverGOC::RebuildScriptDataCache(CStateManager& mgr) {
  if (mDrivingPhases) {
    mPhaseDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mPhaseDriver.ClearCachedEntries();
  }
  mPhaseDriver.AddCacheEntriesByLink(mgr, *this, {0xdb8bb4df});
  mPhaseDriver.AddCacheEntriesByLink(mgr, *this, {0x096acade});
  mPhaseDriver.AddCacheEntriesByLink(mgr, *this, {0xb080dec0});
  mPhaseDriver.AddCacheEntriesByLink(mgr, *this, {0x53ef1ee9});
  mPhaseDriver.AddCacheEntriesByLink(mgr, *this, {0xb4e9df0f});
  FindLinkedObjects(mgr.GetObjectManager(), skSL_RateObjects, mRateObjects);
  FindLinkedObjects(mgr.GetObjectManager(), skSL_GridObjects, mGridObjects);
  FindLinkedComponents(mgr.GetObjectManager(), skSL_GridObjects, EComponentInterfaceType(0x1fb9af22), mGridKeyframes);
  mSoundPosition = FindLinkedObject(mgr.GetObjectManager(), skSL_SoundPosition);
  if (mDrivingPhases) {
    ActivatePhaseDrivenObjects(mgr);
  }
}

void CImpulseDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (!mWasActive && active) {
    if (!mDrivingPhases) {
      ActivatePhaseDrivenObjects(mgr);
    } else {
      mPhaseDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
    }
    PlaySound(mgr);
  } else if (mWasActive && !active) {
    mPhaseDriver.SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
  mWasActive = active;
  mThinkSlot.SetActive(active);
}

void CImpulseDriverGOC::Think(CStateManager& mgr, float dt) {
  if (!mStuckAtMax) {
    UpdateChargeRate(mgr, dt);
    UpdateChargeValue(mgr, dt);
  }
  const SLdrImpulseDriver& properties = Properties< SLdrImpulseDriver >();
  mPhase = mCharge * 0.01f;
  if (properties.x95_ || properties.x96_) {
    mPhase -= __builtin_floorf(mPhase);
  }
  ApplyPhase(mgr, mPhase);
  ApplyAnimationRate(mgr, properties.x7c_ + (properties.x80_ - properties.x7c_) * mPhase);
  ApplyAnimationGrid(mgr, properties.x84_ + (properties.x88_ - properties.x84_) * mPhase);
  UpdateSound(mgr, dt);
}

void CImpulseDriverGOC::ApplyPhase(CStateManager& mgr, float phase) {
  mPhaseDriver.SetPhaseOnCachedEntries(mgr, *this, phase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
}

void CImpulseDriverGOC::ApplyAnimationRate(CStateManager& mgr, float rate) {
  for (const TUniqueId& id : mRateObjects) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      CSetRateVisitor visitor(rate);
      component->EntityGOC()->VisitRenderMethodsNc(mgr, visitor);
    }
  }
}

void CImpulseDriverGOC::ApplyAnimationGrid(CStateManager& mgr, float value) {
  const CVector2f parameters(value, 0.f);
  for (const TUniqueId& id : mGridObjects) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      CSetGridVisitor visitor(parameters);
      component->EntityGOC()->VisitRenderMethodsNc(mgr, visitor);
    }
  }
  for (const TUniqueId& id : mGridKeyframes) {
    if (CActorKeyframeGOC* const keyframe = CActorKeyframeGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      keyframe->SetGridParametersForCurrentAnimation(mgr, parameters);
    }
  }
}

void CImpulseDriverGOC::UpdateChargeRate(CStateManager& mgr, float dt) {
  const SLdrImpulseDriver& properties = Properties< SLdrImpulseDriver >();
  const SLdrImpulseDriverImpulseData& up = properties.x8_;
  const SLdrImpulseDriverImpulseData& down = properties.x20_;
  const float old = mChargeRate;
  float least = up.mMinVelocity;
  bool falling = false;
  mPositivePassive = false;
  mNegativePassive = false;
  if (mNegativeImpulse.mTime > 0.f) {
    mNegativeImpulse.mVelocity =
        CMath::FastMin(CMath::FastMax(0.f, mNegativeImpulse.mVelocity + down.mAcceleration * dt), down.mMaxVelocity);
    mNegativeImpulse.mTime = CMath::FastMax(0.f, mNegativeImpulse.mTime - dt);
    if (mNegativeImpulse.mTime == 0.f) {
      QueueScriptMsgs(skSE_NegativeImpulseEnded, mgr);
    }
    least = -down.mMaxVelocity;
    falling = true;
  } else if (mNegativeImpulse.mVelocity > 0.f) {
    const float velocity =
        CMath::FastMin(CMath::FastMax(0.f, mNegativeImpulse.mVelocity + down.mDeceleration * dt), down.mMaxVelocity);
    mNegativeImpulse.mVelocity = velocity;
    least = CMath::FastMin(-velocity, least);
    falling = true;
  } else {
    mNegativePassive = true;
    if (mCharge < 0.f) {
      if (mPassiveEnabled && !(__builtin_fabsf(mNegativePassiveDeceleration) < 1e-5f)) {
        mNegativeImpulse.mVelocity = CMath::FastMin(
            CMath::FastMax(down.mMinVelocity, mNegativeImpulse.mVelocity + mNegativePassiveDeceleration * dt),
            down.mMaxVelocity);
      } else {
        mNegativeImpulse.mVelocity = CMath::FastMin(
            CMath::FastMax(down.mMinVelocity, mNegativeImpulse.mVelocity - down.mDeceleration * dt), 0.f);
      }
    } else {
      mNegativeImpulse.mVelocity = 0.f;
    }
  }
  if (mPositiveImpulse.mTime > 0.f) {
    mPositiveImpulse.mVelocity =
        CMath::FastMin(CMath::FastMax(0.f, mPositiveImpulse.mVelocity + up.mAcceleration * dt), up.mMaxVelocity);
    mPositiveImpulse.mTime = CMath::FastMax(0.f, mPositiveImpulse.mTime - dt);
    if (mPositiveImpulse.mTime == 0.f) {
      QueueScriptMsgs(skSE_PositiveImpulseEnded, mgr);
    }
  } else if (mPositiveImpulse.mVelocity > 0.f) {
    mPositiveImpulse.mVelocity =
        CMath::FastMin(CMath::FastMax(0.f, mPositiveImpulse.mVelocity + up.mDeceleration * dt), up.mMaxVelocity);
  } else {
    mPositivePassive = true;
    if (mCharge > 0.f) {
      if (mPassiveEnabled && !(__builtin_fabsf(mPositivePassiveDeceleration) < 1e-5f)) {
        mPositiveImpulse.mVelocity = CMath::FastMin(
            CMath::FastMax(up.mMinVelocity, mPositiveImpulse.mVelocity + mPositivePassiveDeceleration * dt),
            up.mMaxVelocity);
      } else {
        mPositiveImpulse.mVelocity =
            CMath::FastMin(CMath::FastMax(up.mMinVelocity, mPositiveImpulse.mVelocity - up.mDeceleration * dt), 0.f);
      }
    } else {
      mPositiveImpulse.mVelocity = 0.f;
    }
  }
  if (mCharge == skMaxCharge && !Properties< SLdrImpulseDriver >().x95_ && mPositiveImpulse.mVelocity > 0.f) {
    mPositiveImpulse.mVelocity = 0.f;
  }
  if (mCharge == 0.f && !Properties< SLdrImpulseDriver >().x96_ && mNegativeImpulse.mVelocity > 0.f) {
    mNegativeImpulse.mVelocity = 0.f;
  }
  mChargeRate =
      CMath::FastMin(CMath::FastMax(least, mPositiveImpulse.mVelocity - mNegativeImpulse.mVelocity), up.mMaxVelocity);
  if (old != -down.mMaxVelocity && mChargeRate == -down.mMaxVelocity) {
    QueueScriptMsgs(skSE_ReachedMaxNegativeRate, mgr);
  }
  if (mChargeRate == up.mMaxVelocity && old != up.mMaxVelocity) {
    QueueScriptMsgs(skSE_ReachedMaxPositiveRate, mgr);
  }
  if (!falling && old != up.mMinVelocity && mChargeRate == up.mMinVelocity) {
    QueueScriptMsgs(skSE_ReachedMinRate, mgr);
  }
  if (old > 0.f && mChargeRate <= 0.f) {
    QueueScriptMsgs(skSE_StoppedRising, mgr);
  } else if (old < 0.f && mChargeRate >= 0.f) {
    QueueScriptMsgs(skSE_StoppedFalling, mgr);
  }
}

void CImpulseDriverGOC::UpdateChargeValue(CStateManager& mgr, float dt) {
  const SLdrImpulseDriver& properties = Properties< SLdrImpulseDriver >();
  float charge = mCharge + mChargeRate * dt;
  if (!properties.x96_) {
    charge = CMath::FastMax(0.f, charge);
  }
  if (!properties.x95_) {
    if (mTemporaryMax.valid()) {
      charge = CMath::FastMin(charge, CMath::FastMax(mCharge, *mTemporaryMax));
    }
    charge = CMath::FastMin(charge, skMaxCharge);
  }
  // It stops at 0 unless an impulse drives it across.
  if (mCharge * charge < 0.f && ((charge < 0.f && mNegativePassive) || (charge > 0.f && mPositivePassive))) {
    charge = 0.f;
  }
  SetChargeValueAndNotify(mgr, charge);
}

void CImpulseDriverGOC::SetChargeValueAndNotify(CStateManager& mgr, float charge) {
  CheckConditionThresholds(mgr, charge);
  SetChargeValue(charge);
}

void CImpulseDriverGOC::SetChargeValue(float charge) {
  if (charge == skMaxCharge && Properties< SLdrImpulseDriver >().x94_) {
    if (mCharge != skMaxCharge) {
      mStuckAtMax = true;
    }
  } else {
    mStuckAtMax = false;
  }
  mCharge = charge;
}

void CImpulseDriverGOC::CheckConditionThresholds(CStateManager& mgr, float charge) {
  const SLdrImpulseDriver& properties = Properties< SLdrImpulseDriver >();
  if (!properties.x96_ && properties.x90_ >= charge && mCharge > properties.x90_) {
    QueueScriptMsgs(skSE_FellBelow, mgr);
  } else if (!properties.x95_ && properties.x8c_ <= charge && mCharge < properties.x8c_) {
    QueueScriptMsgs(skSE_RoseAbove, mgr);
  }
  if (charge == 0.f && !properties.x96_ && mCharge != 0.f) {
    QueueScriptMsgs(skSE_ReachedMinCharge, mgr);
  } else if (!properties.x95_) {
    if (mTemporaryMax.valid() && *mTemporaryMax == charge && mCharge != *mTemporaryMax) {
      QueueScriptMsgs(skSE_ReachedTemporaryMax, mgr);
    }
    if (charge == skMaxCharge && mCharge != skMaxCharge) {
      QueueScriptMsgs(skSE_ReachedMaxCharge, mgr);
    }
  }
  for (int i = 0; i < Properties< SLdrImpulseDriver >().x50_.size() && i < 10; ++i) {
    const SLdrImpulseDriverCondition& condition = Properties< SLdrImpulseDriver >().x50_[i];
    const float threshold = condition.mThreshold;
    const int direction = int(condition.mImpulseDriverConditionThresholdDirection);
    const bool rose = mCharge < threshold && threshold <= charge;
    const bool fell = threshold < mCharge && threshold >= charge;
    if (direction == 2 ? fell : direction == 1 ? rose : direction == 0 && (rose || fell)) {
      QueueScriptMsgs(skConditionEvents[i], mgr);
    }
  }
}

void CImpulseDriverGOC::PlaySound(CStateManager& mgr) {
  CVector3f position = EntityGOC()->Placement().mTranslation;
  const CGameObjectComponent* const at = mgr.GetObjectManager().GetComponentById(mSoundPosition);
  if (at != nullptr && at->EntityGOC() != nullptr) {
    position = at->EntityGOC()->Placement().mTranslation;
  }
  mLastSoundPosition = position;
  CSimpleSoundGOC* sound = LinkedSound(mgr, *this, skSL_Sound);
  if (sound != nullptr && sound->IsValid()) {
    sound->Play(position);
    sound->SetSplineTime(mSoundTime);
  }
  sound = LinkedSound(mgr, *this, skSL_PositiveSound);
  if (sound != nullptr && sound->IsValid()) {
    sound->Play(position);
    sound->SetSplineTime(mSoundTime);
  }
  sound = LinkedSound(mgr, *this, skSL_NegativeSound);
  if (sound != nullptr && sound->IsValid()) {
    sound->Play(position);
    sound->SetSplineTime(mSoundTime);
  }
}

void CImpulseDriverGOC::StopSound(CStateManager& mgr) {
  mSoundTime = 0.f;
  mPositiveSoundTime = 0.f;
  mNegativeSoundTime = 0.f;
  if (CSimpleSoundGOC* const sound = LinkedSound(mgr, *this, skSL_Sound)) {
    sound->Stop();
  }
  if (CSimpleSoundGOC* const sound = LinkedSound(mgr, *this, skSL_PositiveSound)) {
    sound->Stop();
  }
  if (CSimpleSoundGOC* const sound = LinkedSound(mgr, *this, skSL_NegativeSound)) {
    sound->Stop();
  }
}

void CImpulseDriverGOC::Reset(CStateManager& mgr) {
  mCharge = 0.f;
  mChargeRate = 0.f;
  mPhase = 0.f;
  mPositiveImpulse = SImpulse();
  mNegativeImpulse = SImpulse();
  StopSound(mgr);
}

void CImpulseDriverGOC::KillImpulse(CStateManager& mgr, SImpulse& impulse, NScriptMsg::EScriptEvent event) {
  if (impulse.mTime > 0.f) {
    impulse.mTime = 0.f;
    QueueScriptMsgs(event, mgr);
  }
  if (impulse.mVelocity > 0.f) {
    impulse.mVelocity = 0.f;
  }
}

void CImpulseDriverGOC::KillPositiveImpulse(CStateManager& mgr) {
  KillImpulse(mgr, mPositiveImpulse, skSE_PositiveImpulseEnded);
}

void CImpulseDriverGOC::KillNegativeImpulse(CStateManager& mgr) {
  KillImpulse(mgr, mNegativeImpulse, skSE_NegativeImpulseEnded);
}

void CImpulseDriverGOC::SetPositiveImpulseVelocity(float velocity) {
  mPositiveImpulse.mVelocity = velocity;
}

void CImpulseDriverGOC::SetNegativeImpulseVelocity(float velocity) {
  mNegativeImpulse.mVelocity = velocity;
}

void CImpulseDriverGOC::SetPositivePassiveDeceleration(float deceleration) {
  mPositivePassiveDeceleration = deceleration;
}

void CImpulseDriverGOC::SetNegativePassiveDeceleration(float deceleration) {
  mNegativePassiveDeceleration = deceleration;
}

void CImpulseDriverGOC::OnAction_PositiveImpulse(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mPositiveImpulse.mTime = Properties< SLdrImpulseDriver >().x8_.mDuration;
    QueueScriptMsgs(skSE_PositiveImpulse, mgr);
  }
}

void CImpulseDriverGOC::OnAction_NegativeImpulse(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mNegativeImpulse.mTime = Properties< SLdrImpulseDriver >().x20_.mDuration;
    QueueScriptMsgs(skSE_NegativeImpulse, mgr);
  }
}

void CImpulseDriverGOC::OnAction_PositiveImpulseWithDuration(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mPositiveImpulse.mTime = payload.mValue;
    QueueScriptMsgs(skSE_PositiveImpulse, mgr);
  }
}

void CImpulseDriverGOC::OnAction_NegativeImpulseWithDuration(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mNegativeImpulse.mTime = payload.mValue;
    QueueScriptMsgs(skSE_NegativeImpulse, mgr);
  }
}

void CImpulseDriverGOC::OnAction_EnablePassive(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mPassiveEnabled = true;
  }
}

void CImpulseDriverGOC::OnAction_DisablePassive(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mPassiveEnabled = false;
  }
}

void CImpulseDriverGOC::OnAction_ForceMaxCharge(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCharge < skMaxCharge) {
    SetChargeValue(skMaxCharge);
    QueueScriptMsgs(skSE_ReachedMaxCharge, mgr);
  }
}

void CImpulseDriverGOC::OnAction_ForceMinCharge(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCharge > 0.f) {
    SetChargeValue(0.f);
    QueueScriptMsgs(skSE_ReachedMinCharge, mgr);
  }
}

void CImpulseDriverGOC::OnAction_ForceCharge(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    const float charge = CMath::FastMin(CMath::FastMax(0.f, payload.mValue), skMaxCharge);
    if (mCharge != charge) {
      SetChargeValue(charge);
    }
  }
}

void CImpulseDriverGOC::OnAction_QueryReachedMinCharge(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCharge <= 0.f) {
    QueueScriptMsgs(skSE_ReachedMinCharge, mgr);
  }
}

void CImpulseDriverGOC::OnAction_QueryReachedMaxCharge(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCharge >= skMaxCharge) {
    QueueScriptMsgs(skSE_ReachedMaxCharge, mgr);
  }
}

void CImpulseDriverGOC::OnAction_KillAllImpulses(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    KillPositiveImpulse(mgr);
    KillNegativeImpulse(mgr);
  }
}

void CImpulseDriverGOC::OnAction_KillPositiveImpulse(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    KillPositiveImpulse(mgr);
  }
}

void CImpulseDriverGOC::OnAction_KillNegativeImpulse(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    KillNegativeImpulse(mgr);
  }
}

void CImpulseDriverGOC::OnAction_UnstickFromMax(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mStuckAtMax) {
    mStuckAtMax = false;
    mChargeRate = 0.f;
    mPositiveImpulse = SImpulse();
    mNegativeImpulse = SImpulse();
  }
}

void CImpulseDriverGOC::OnAction_SetTemporaryMaxCapValue(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mTemporaryMax = CMath::FastMin(CMath::FastMax(0.f, payload.mValue), skMaxCharge);
  }
}

void CImpulseDriverGOC::OnAction_ClearTemporaryMaxCapValue(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTemporaryMax.clear();
  }
}

void CImpulseDriverGOC::UpdateSound(CStateManager& mgr, float dt) {
  const SLdrImpulseDriver& properties = Properties< SLdrImpulseDriver >();
  const SLdrImpulseDriverImpulseData& up = properties.x8_;
  const SLdrImpulseDriverImpulseData& down = properties.x20_;
  CVector3f position(0.f, 0.f, 0.f);
  const CGameObjectComponent* const at = mgr.GetObjectManager().GetComponentById(mSoundPosition);
  if (at != nullptr && at->EntityGOC() != nullptr) {
    position = at->EntityGOC()->Placement().mTranslation;
  }
  const CVector3f delta = position - mLastSoundPosition;
  mLastSoundPosition = position;
  if (CSimpleSoundGOC* const sound = LinkedSound(mgr, *this, skSL_Sound)) {
    float time = 0.f;
    switch (int(properties.x38_.x0_)) {
    case 0:
      time = mPhase;
      break;
    case 1:
      if (mChargeRate < 0.f) {
        time =
            mChargeRate * FastReciprocalF(up.mMinVelocity > -down.mMaxVelocity ? -down.mMaxVelocity : up.mMinVelocity);
      } else {
        time =
            mChargeRate * FastReciprocalF(up.mMaxVelocity > -down.mMinVelocity ? up.mMaxVelocity : -down.mMinVelocity);
      }
      break;
    case 2:
      time = mChargeRate * FastReciprocalF(mChargeRate >= 0.f ? up.mMaxVelocity : -down.mMaxVelocity);
      break;
    case 3:
      time = mChargeRate * FastReciprocalF(mChargeRate >= 0.f ? -down.mMinVelocity : up.mMinVelocity);
      break;
    }
    mSoundTime += (time - mSoundTime) * properties.x38_.x4_;
    sound->SetSplineTime(mSoundTime);
    sound->SetTranslationAndFrameDelta(position, delta, dt);
  }
  if (CSimpleSoundGOC* const sound = LinkedSound(mgr, *this, skSL_PositiveSound)) {
    float time = 0.f;
    switch (int(properties.x40_.x0_)) {
    case 0:
      time = mPhase;
      break;
    case 1:
      if (mChargeRate > 0.f) {
        time =
            mChargeRate * FastReciprocalF(up.mMaxVelocity > -down.mMinVelocity ? up.mMaxVelocity : -down.mMinVelocity);
      }
      break;
    case 2:
      if (mChargeRate > 0.f) {
        time = mChargeRate * FastReciprocalF(up.mMaxVelocity);
      }
      break;
    case 3:
      if (mChargeRate < 0.f) {
        time = mChargeRate * FastReciprocalF(-down.mMinVelocity);
      }
      break;
    }
    mPositiveSoundTime += (time - mPositiveSoundTime) * properties.x40_.x4_;
    sound->SetSplineTime(mPositiveSoundTime);
    sound->SetTranslationAndFrameDelta(position, delta, dt);
  }
  if (CSimpleSoundGOC* const sound = LinkedSound(mgr, *this, skSL_NegativeSound)) {
    float time = 0.f;
    switch (int(properties.x48_.x0_)) {
    case 0:
      time = mPhase;
      break;
    case 1:
      if (mChargeRate < 0.f) {
        time =
            mChargeRate * FastReciprocalF(up.mMinVelocity > -down.mMaxVelocity ? -down.mMaxVelocity : up.mMinVelocity);
      }
      break;
    case 2:
      if (mChargeRate < 0.f) {
        time = mChargeRate * FastReciprocalF(-down.mMaxVelocity);
      }
      break;
    case 3:
      if (mChargeRate < 0.f) {
        time = mChargeRate * FastReciprocalF(up.mMinVelocity);
      }
      break;
    }
    mNegativeSoundTime += (time - mNegativeSoundTime) * properties.x48_.x4_;
    sound->SetSplineTime(mNegativeSoundTime);
    sound->SetTranslationAndFrameDelta(position, delta, dt);
  }
}

COMPONENT_CONSTRUCT(CImpulseDriverGOC)
COMPONENT_SIZE(CImpulseDriverGOC)
