#include "MetroidPrime/Components/CRetronomeDriverGOC.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRetronomeDriver.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/vector.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_SplineMotion = {0x3f41682d};
static const NScriptMsg::EScriptLink skSL_AnimatedObject = {0x62349b48};
static const NScriptMsg::EScriptLink skSL_Timer = {0x70189a49};
static const EComponentInterfaceType skSplineMotionInterface = EComponentInterfaceType(0x2c4f2d31);
static const EComponentInterfaceType skTimerInterface = EComponentInterfaceType(0x862d63f4);

static NScriptMsg::EScriptEvent skSE_Condition0 = {0x5bf9197e};
static NScriptMsg::EScriptEvent skSE_Condition1 = {0x01d085da};
static NScriptMsg::EScriptEvent skSE_Condition2 = {0x5b0c258b};
static NScriptMsg::EScriptEvent skSE_Condition3 = {0xa041388f};
static NScriptMsg::EScriptEvent skSE_Condition4 = {0xe4cbaf28};
static NScriptMsg::EScriptEvent skSE_Condition5 = {0xbb3ed3aa};
static NScriptMsg::EScriptEvent skSE_Condition6 = {0x42920682};
static NScriptMsg::EScriptEvent skSE_Condition7 = {0x35becebe};

// The table is filled at the first use.
static inline NScriptMsg::EScriptEvent ConditionEvent(int index) {
  static const NScriptMsg::EScriptEvent skEvents[] = {skSE_Condition0, skSE_Condition1, skSE_Condition2, skSE_Condition3,
                                                      skSE_Condition4, skSE_Condition5, skSE_Condition6, skSE_Condition7};
  return skEvents[index];
}

COMPONENT_CASTS_SOURCE(CRetronomeDriverGOC, 0xfa3899c)

CRetronomeDriverGOC::~CRetronomeDriverGOC() {}

COMPONENT_TYPE_SOURCE(CRetronomeDriverGOC, 0xfa3899c)

COMPONENT_INTERFACE_SOURCE(CRetronomeDriverGOC, 0xfa3899c)

void CRetronomeDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xd99b4381:
    OnAction_Pulse(mgr, msg);
    break;
  case 0xe15f7a46:
    OnAction_ForceSync(mgr, msg);
    break;
  }
}

void CRetronomeDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(true);
}

void CRetronomeDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CRetronomeDriverGOC::CRetronomeDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CRetronomeDriverGOC::Think)
, mPulse(int(Properties< SLdrRetronomeDriver >().x34_))
, mCondition(-1)
, mTimeSinceCondition(AsReal(Properties< SLdrRetronomeDriver >().x38_))
, mDelayLeft(0.f)
, mSendOnceLayerIsActive(false)
, mSkipPulse(Properties< SLdrRetronomeDriver >().x40_) {
  // The last one before the first pulse, or that one.
  const SLdrRetronomeDriver& properties = Properties< SLdrRetronomeDriver >();
  const int first = int(properties.x34_);
  int best = -1;
  for (int i = 0; i < properties.x8_.size(); ++i) {
    const int pulse = properties.x8_[i];
    if (best == -1) {
      mCondition = i;
      if (pulse == first) {
        break;
      }
      best = i;
    } else if (pulse == first) {
      mCondition = i;
      break;
    } else if (properties.x8_[best] < first ? properties.x8_[best] < pulse && pulse < first
                                            : first < properties.x8_[best] &&
                                                  (pulse < first || properties.x8_[best] < pulse)) {
      best = i;
      mCondition = i;
    }
  }
}

void CRetronomeDriverGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mSendOnceLayerIsActive = IsReallyActiveButForLayer() && !EntityGOC()->IsLayerActive();
}

void CRetronomeDriverGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    SendPulseConditionAndTeleportObjects(mgr);
  }
}

void CRetronomeDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mSendOnceLayerIsActive) {
      mSendOnceLayerIsActive = false;
      SendPulseConditionAndTeleportObjects(mgr);
    }
  } else {
    mSendOnceLayerIsActive = IsReallyActiveButForLayer();
    if (!IsReallyActiveButForLayer() && mDelayLeft > 0.f) {
      mDelayLeft = 0.f;
      ApplyPulseAction(mgr);
    }
  }
}

void CRetronomeDriverGOC::OnAction_Pulse(CStateManager& mgr, const CScriptMsg& msg) {
  SchedulePulseAction(mgr);
}

void CRetronomeDriverGOC::OnAction_ForceSync(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendPulseConditionAndTeleportObjects(mgr);
  }
}

void CRetronomeDriverGOC::Think(CStateManager& mgr, float dt) {
  if (IsReallyActive()) {
    DoThinkLogic(mgr, dt);
  } else {
    InactiveThink(mgr, dt);
  }
}

void CRetronomeDriverGOC::DoThinkLogic(CStateManager& mgr, float dt) {
  UpdateTimeSinceLastPulseCondition(dt);
  UpdateScheduledPulseAction(mgr, dt);
}

void CRetronomeDriverGOC::InactiveThink(CStateManager& mgr, float dt) {
  if (IsReallyActiveButForLayer()) {
    UpdateTimeSinceLastPulseCondition(dt);
    UpdateScheduledPulseAction(mgr, dt);
  }
}

void CRetronomeDriverGOC::UpdateTimeSinceLastPulseCondition(float dt) {
  mTimeSinceCondition += dt;
}

void CRetronomeDriverGOC::UpdateScheduledPulseAction(CStateManager& mgr, float dt) {
  if (mDelayLeft > 0.f) {
    mDelayLeft -= dt;
    if (mDelayLeft <= 0.f) {
      ApplyPulseAction(mgr);
    }
  }
}

void CRetronomeDriverGOC::SchedulePulseAction(CStateManager& mgr) {
  if (mDelayLeft > 0.f) {
    mDelayLeft = 0.f;
    ApplyPulseAction(mgr);
  }
  const float delay = AsReal(Properties< SLdrRetronomeDriver >().x3c_);
  if (delay == 0.f) {
    ApplyPulseAction(mgr);
  } else {
    mDelayLeft = delay;
  }
}

void CRetronomeDriverGOC::ApplyPulseAction(CStateManager& mgr) {
  if (!IsReallyActiveButForLayer()) {
    return;
  }
  if (mSkipPulse) {
    mSkipPulse = false;
    return;
  }
  const int count = Properties< SLdrRetronomeDriver >().x30_;
  ++mPulse;
  if (mPulse > count) {
    mPulse -= count;
  }
  if (UpdatePulseCondition(mPulse)) {
    mTimeSinceCondition = 0.f;
    if (IsReallyActive()) {
      SendPulseCondition(mgr, mCondition);
    }
  }
}

bool CRetronomeDriverGOC::UpdatePulseCondition(int pulse) {
  const SLdrRetronomeDriver& properties = Properties< SLdrRetronomeDriver >();
  for (int i = 0; i < properties.x8_.size(); ++i) {
    if (properties.x8_[i] == pulse) {
      mCondition = i;
      return true;
    }
  }
  return false;
}

void CRetronomeDriverGOC::SendPulseCondition(CStateManager& mgr, int index) {
  QueueScriptMsgs(ConditionEvent(index), mgr);
}

void CRetronomeDriverGOC::SendPulseConditionAndTeleportObjects(CStateManager& mgr) {
  EntityGOC()->GetArea()->ConnectOneTimePumpScriptMsgsCallback(
      CGameArea::TManagerCallback(this, &CRetronomeDriverGOC::TeleportLinkedObjects));
  if (mCondition != -1) {
    SendPulseCondition(mgr, mCondition);
  }
}

void CRetronomeDriverGOC::TeleportLinkedObjects(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  {
    rstl::vector< TUniqueId > ids;
    FindLinkedComponents(objects, skSL_SplineMotion, skSplineMotionInterface, ids);
    for (rstl::vector< TUniqueId >::const_iterator id = ids.begin(); id != ids.end(); ++id) {
      CSplineMotionGOC* const motion = static_cast< CSplineMotionGOC* >(objects.ComponentById(*id));
      if (motion != nullptr && motion->IsReallyActive()) {
        const bool external = motion->GetUseExternalTime();
        motion->SetUseExternalTime(mgr, true);
        motion->SetTime(mgr, mTimeSinceCondition, CSplineMotionGOC::kSTMD_Unchanged, CSplineMotionGOC::kSTFTU_No);
        motion->SetUseExternalTime(mgr, external);
      }
    }
  }
  {
    rstl::vector< TUniqueId > ids;
    FindLinkedObjects(objects, skSL_AnimatedObject, ids);
    for (rstl::vector< TUniqueId >::const_iterator id = ids.begin(); id != ids.end(); ++id) {
      CGameObjectComponent* const object = objects.ComponentById(*id);
      if (object == nullptr) {
        continue;
      }
      CEntityGOC* const entity = object->EntityGOC();
      if (entity == nullptr || !entity->IsReallyActive()) {
        continue;
      }
      if (IRenderMethod* const method = entity->FirstRenderMethod(mgr)) {
        if (CChar* const character = method->Character()) {
          const float time = mTimeSinceCondition;
          const rstl::optional_object< int > anim = character->GetRightMostAnimationId();
          if (anim.valid()) {
            CAnimPlaybackParms parms(*anim, false);
            parms.SetTimeOffset(time);
            parms.SetSnap(true);
            character->PlayAnimation(parms);
          }
        }
      }
    }
  }
  {
    rstl::vector< TUniqueId > ids;
    FindLinkedComponents(objects, skSL_Timer, skTimerInterface, ids);
    for (rstl::vector< TUniqueId >::const_iterator id = ids.begin(); id != ids.end(); ++id) {
      ITimerGOC* const timer = static_cast< ITimerGOC* >(objects.ComponentById(*id));
      if (timer != nullptr && timer->IsReallyActive()) {
        timer->SetTime(mTimeSinceCondition, mgr);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CRetronomeDriverGOC)
COMPONENT_SIZE(CRetronomeDriverGOC)
