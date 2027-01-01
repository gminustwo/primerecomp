#include "MetroidPrime/Components/CAnimatedMeterGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimatedMeter.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skIncreased = {0x92030cde};
static const NScriptMsg::EScriptEvent skIncreasedMuch = {0x1f1d632d};
static const NScriptMsg::EScriptEvent skDecreased = {0xdf4960bb};
static const NScriptMsg::EScriptEvent skFull = {0x9598fe15};
static const NScriptMsg::EScriptEvent skNoLongerFull = {0xa056db08};
static const NScriptMsg::EScriptEvent skEmpty = {0x00853084};
static const NScriptMsg::EScriptEvent skNoLongerEmpty = {0xd0467bc2};
static const NScriptMsg::EScriptLink skSplineMotion = {0x47e34de4};

static constexpr float skEpsilon = 0.00001f;

COMPONENT_CASTS_SOURCE(CAnimatedMeterGOC, 0xad2098fa)

CAnimatedMeterGOC::~CAnimatedMeterGOC() {}

COMPONENT_TYPE_SOURCE(CAnimatedMeterGOC, 0xad2098fa)

COMPONENT_INTERFACE_SOURCE(CAnimatedMeterGOC, 0xad2098fa)

void CAnimatedMeterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 0xd047c502:
    OnAction_Update(mgr, msg);
    break;
  }
}

void CAnimatedMeterGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CAnimatedMeterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CAnimatedMeterGOC::CAnimatedMeterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAnimatedMeterGOC::Think)
, mSplineMotionId(kInvalidUniqueId)
, mUpdateValues(false)
, mCount(0.f)
, mCapacity(1.f)
, mMaxCapacity(1.f)
, mPhase(0.f)
, mTransitionStart(0.f)
, mMeter(0.f)
, mTransitionTime(0.f)
, mTransitionDuration(0.f)
, mDeltaValueState(kDVS_Unchanged) {}

void CAnimatedMeterGOC::OnAction_Update(CStateManager& mgr, const CScriptMsg& msg) { mUpdateValues = true; }

void CAnimatedMeterGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mSplineMotionId = FindLinkedComponent(mgr.ObjectManager(), skSplineMotion, EComponentInterfaceType(0x2c4f2d31));
  mUpdateValues = true;
}

void CAnimatedMeterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mPhase = 0.f;
  mThinkSlot.SetActive(IsReallyActive());
}

inline float CAnimatedMeterGOC::GetPhase() const {
  const float capacity = Properties< SLdrAnimatedMeter >().x55_ ? mMaxCapacity : mCapacity;
  return capacity > 0.f ? mCount * FastReciprocalF(capacity) : 0.f;
}

void CAnimatedMeterGOC::Think(CStateManager& mgr, float dt) {
  if (Properties< SLdrAnimatedMeter >().x56_ || mUpdateValues) {
    if (Properties< SLdrAnimatedMeter >().x54_) {
      if (const CPlayerInstanceStateMPT* const player = mgr.GetGameInstanceState()->GetPlayerState()) {
        const CPlayerState::CInventory& inventory = player->GetInventory();
        const CDataEnumValue item = Properties< SLdrAnimatedMeter >().x8_;
        const float count = inventory.GetCountReal32(item);
        const float capacity = inventory.GetCapacityReal32(item);
        SetValues(count, capacity, inventory.GetMaxCapacityReal32(item));
      }
    }
    mUpdateValues = false;
  }
  const float phase = GetPhase();
  SetDeltaValueState(mgr, phase - mPhase);
  float shown = phase;
  const SLdrAnimatedMeter& properties = Properties< SLdrAnimatedMeter >();
  if (!(__builtin_fabsf(AsReal(properties.x50_)) < skEpsilon)) {
    const float time = mTransitionTime;
    bool moving = time < mTransitionDuration;
    if (mDeltaValueState != kDVS_Unchanged) {
      if (mDeltaValueState == kDVS_Decreased ? properties.x58_ : properties.x59_) {
        mTransitionStart = mPhase;
        mTransitionDuration = CMath::FastMax(__builtin_fabsf(phase - mTransitionStart) * AsReal(properties.x50_),
                                             AsReal(properties.x4c_));
        mTransitionTime = moving && time >= 0.f ? 0.f : -AsReal(properties.x48_);
        moving = true;
      } else {
        mTransitionTime = 0.f;
        mTransitionDuration = 0.f;
      }
    }
    if (moving) {
      mTransitionTime = CMath::FastMin(mTransitionTime + dt, mTransitionDuration);
      shown = mTransitionStart +
              (phase - mTransitionStart) * (CMath::FastMax(mTransitionTime, 0.f) / mTransitionDuration);
    }
  }
  mPhase = phase;
  SetMeterAndCheckForBoundsChanges(mgr, shown);
  if (CSplineMotionGOC* const motion = SplineMotionGOC(mgr, mSplineMotionId)) {
    motion->SetUseExternalTime(mgr, true);
    motion->SetTimePercentage(mgr, mMeter, CSplineMotionGOC::ESetTimeMovingDirection(3), CSplineMotionGOC::kSTFTU_Yes);
    motion->SetUseExternalTime(mgr, false);
  }
}

void CAnimatedMeterGOC::SetValues(float count, float capacity, float maxCapacity) {
  mCount = count;
  mCapacity = capacity;
  mMaxCapacity = maxCapacity;
}

void CAnimatedMeterGOC::SetCountFromPhase(float phase) { SetValues(CMath::Clamp(0.f, phase, 1.f), 1.f, 1.f); }

void CAnimatedMeterGOC::SnapToCount(CStateManager& mgr, float count) {
  mCount = count;
  mPhase = GetPhase();
  SetMeterAndCheckForBoundsChanges(mgr, mPhase);
}

void CAnimatedMeterGOC::SetMeterAndCheckForBoundsChanges(CStateManager& mgr, float phase) {
  const float meter = Properties< SLdrAnimatedMeter >().mSpline.EvaluateAt(CMath::Clamp(0.f, phase, 1.f), nullptr);
  if (meter != mMeter) {
    if (meter == 1.f) {
      QueueScriptMsgs(skFull, mgr);
    } else if (mMeter == 1.f) {
      QueueScriptMsgs(skNoLongerFull, mgr);
    }
    if (meter == 0.f) {
      QueueScriptMsgs(skEmpty, mgr);
    } else if (mMeter == 0.f) {
      QueueScriptMsgs(skNoLongerEmpty, mgr);
    }
    mMeter = meter;
  }
}

void CAnimatedMeterGOC::SetDeltaValueState(CStateManager& mgr, float delta) {
  EDeltaValueState state = kDVS_Unchanged;
  if (!(__builtin_fabsf(delta) < skEpsilon)) {
    state = delta >= 0.f ? delta >= 0.2f ? kDVS_IncreasedMuch : kDVS_Increased : kDVS_Decreased;
  }
  if (mDeltaValueState != state) {
    mDeltaValueState = state;
    if (state != kDVS_Unchanged) {
      static const NScriptMsg::EScriptEvent skEvents[] = {skIncreased, skIncreasedMuch, skDecreased};
      QueueScriptMsgs(skEvents[mDeltaValueState], mgr);
    }
  }
}

CSplineMotionGOC* CAnimatedMeterGOC::SplineMotionGOC(CStateManager& mgr, TUniqueId id) const {
  return CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

COMPONENT_CONSTRUCT(CAnimatedMeterGOC)
COMPONENT_SIZE(CAnimatedMeterGOC)
