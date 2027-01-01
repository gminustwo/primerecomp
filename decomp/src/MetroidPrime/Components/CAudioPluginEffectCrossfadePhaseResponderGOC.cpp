#include "MetroidPrime/Components/CAudioPluginEffectCrossfadePhaseResponderGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioPluginEffectGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectCrossfadePhaseResponder.hpp"

static NScriptMsg::EScriptLink skEffectsTo = {0xd2c25789};
static NScriptMsg::EScriptLink skEffectsFrom = {0x50e3151a};

static const EComponentInterfaceType kEffectType = EComponentInterfaceType(0x57312ed0);
static const uint kPriority = 50;

COMPONENT_CASTS_SOURCE(CAudioPluginEffectCrossfadePhaseResponderGOC, 0x8e881c85)

COMPONENT_TYPE_SOURCE(CAudioPluginEffectCrossfadePhaseResponderGOC, 0x8e881c85)

CAudioPluginEffectCrossfadePhaseResponderGOC::CAudioPluginEffectCrossfadePhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mThinkSlot(*this, &CAudioPluginEffectCrossfadePhaseResponderGOC::Think)
, mHasOverrides(false)
, mExternallyDriven(false) {}

CAudioPluginEffectCrossfadePhaseResponderGOC::~CAudioPluginEffectCrossfadePhaseResponderGOC() {}

void CAudioPluginEffectCrossfadePhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  RemoveOverrides(mgr);
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::Think(CStateManager& mgr, float dt) {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const CVector3f axis = xf.GetColumn(2);
  const float start = CVector3f::Dot(xf.GetTranslation(), axis);
  const CVector3f listener = CAudioManager::GetListenerTransform().GetTranslation();
  const float distance = CVector3f::Dot(axis, listener) - start;
  const float phase = (distance / EntityGOC()->Placement().mScale.GetZ() + 1.f) * 0.5f;
  SetPhaseInternal(mgr, CMath::FastMin(CMath::FastMax(0.f, phase), 1.f));
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindLinkedEffects(mgr);
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::FindLinkedEffects(CStateManager& mgr) {
  FindLinkedComponents(mgr.GetObjectManager(), skEffectsTo, kEffectType, mEffectsTo);
  FindLinkedComponents(mgr.GetObjectManager(), skEffectsFrom, kEffectType, mEffectsFrom);
  if (HasLinkedEffects()) {
    InstallOverrides(mgr);
  }
  mThinkSlot.SetActive(ShouldThink());
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (HasLinkedEffects()) {
      InstallOverrides(mgr);
    }
  } else {
    RemoveOverrides(mgr);
  }
  mThinkSlot.SetActive(ShouldThink());
}

// As the game has it: also when there are none at all.
bool CAudioPluginEffectCrossfadePhaseResponderGOC::HasLinkedEffects() const {
  return !mEffectsTo.empty() || mEffectsFrom.empty();
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::InstallOverrides(CStateManager& mgr) {
  if (mHasOverrides) {
    return;
  }
  for (const TUniqueId& id : mEffectsTo) {
    if (CAudioPluginEffectGOC* const effect =
            CAudioPluginEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      effect->RegisterOverride(kPriority, NAxal::EAudioBusDriverPolicy(0));
    }
  }
  for (const TUniqueId& id : mEffectsFrom) {
    if (CAudioPluginEffectGOC* const effect =
            CAudioPluginEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      effect->RegisterOverride(kPriority, NAxal::EAudioBusDriverPolicy(0));
    }
  }
  mHasOverrides = true;
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::RemoveOverrides(CStateManager& mgr) {
  if (!mHasOverrides) {
    return;
  }
  for (const TUniqueId& id : mEffectsTo) {
    if (CAudioPluginEffectGOC* const effect =
            CAudioPluginEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      effect->RemoveOverride();
    }
  }
  for (const TUniqueId& id : mEffectsFrom) {
    if (CAudioPluginEffectGOC* const effect =
            CAudioPluginEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      effect->RemoveOverride();
    }
  }
  mHasOverrides = false;
}

bool CAudioPluginEffectCrossfadePhaseResponderGOC::ShouldThink() const {
  return IsReallyActive() && !mExternallyDriven && mHasOverrides;
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::SetPhase(CStateManager& mgr, float phase,
                                                            const NScriptMsg::SOriginator& originator,
                                                            const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    SetPhaseInternal(mgr, phase);
  }
}

static inline void GainsAt(const SLdrAudioCrossfadeSettings& settings, float phase, float& from, float& to) {
  from = 0.f;
  to = 0.f;
  switch (int(settings.mAudioCrossfadeMode)) {
  case 0:
    NAxal::ComputeLinearCrossfadeGains(settings.mSpline.EvaluateAt(phase, nullptr), from, to);
    break;
  case 1:
    NAxal::ComputeEqualPowerCrossfadeGains(settings.mSpline.EvaluateAt(phase, nullptr), from, to);
    break;
  }
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::SetPhaseInternal(CStateManager& mgr, float phase) {
  if (!IsReallyActive() || !mHasOverrides) {
    return;
  }
  typedef SLdrAudioPluginEffectCrossfadePhaseResponder TProperties;
  if (Properties< TProperties >().xc8_) {
    float fromGain, toGain;
    GainsAt(Properties< TProperties >().x8_, phase, fromGain, toGain);
    const float to = NAxal::ConvertScaleToDb(toGain);
    const float from = NAxal::ConvertScaleToDb(fromGain);
    for (const TUniqueId& id : mEffectsTo) {
      if (const CAudioPluginEffectGOC* const effect =
              CAudioPluginEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id))) {
        effect->UpdateOverrideSendLevel(kPriority, to);
      }
    }
    for (const TUniqueId& id : mEffectsFrom) {
      if (const CAudioPluginEffectGOC* const effect =
              CAudioPluginEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id))) {
        effect->UpdateOverrideSendLevel(kPriority, from);
      }
    }
  }
  if (Properties< TProperties >().xc9_) {
    float fromGain, toGain;
    GainsAt(Properties< TProperties >().x48_, phase, fromGain, toGain);
    const float to = NAxal::ConvertScaleToDb(toGain);
    const float from = NAxal::ConvertScaleToDb(fromGain);
    for (const TUniqueId& id : mEffectsTo) {
      if (const CAudioPluginEffectGOC* const effect =
              CAudioPluginEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id))) {
        effect->UpdateOverrideDryLevel(kPriority, to);
      }
    }
    for (const TUniqueId& id : mEffectsFrom) {
      if (const CAudioPluginEffectGOC* const effect =
              CAudioPluginEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id))) {
        effect->UpdateOverrideDryLevel(kPriority, from);
      }
    }
  }
  if (Properties< TProperties >().xca_) {
    float fromGain, toGain;
    GainsAt(Properties< TProperties >().x88_, phase, fromGain, toGain);
    const float to = NAxal::ConvertScaleToDb(toGain);
    const float from = NAxal::ConvertScaleToDb(fromGain);
    for (const TUniqueId& id : mEffectsTo) {
      if (const CAudioPluginEffectGOC* const effect =
              CAudioPluginEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id))) {
        effect->UpdateReturnLevel(to);
      }
    }
    for (const TUniqueId& id : mEffectsFrom) {
      if (const CAudioPluginEffectGOC* const effect =
              CAudioPluginEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id))) {
        effect->UpdateReturnLevel(from);
      }
    }
  }
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag,
                                                              const TTags& tags) {
  if (IsReallyActive()) {
    SetPhaseInternal(mgr, 0.f);
  }
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                                       const CDataEnumValue& tag, int index,
                                                                       const TTags& tags) {
  mExternallyDriven = driven == kED_Yes && HasLinkedEffects();
  mThinkSlot.SetActive(ShouldThink());
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CAudioPluginEffectCrossfadePhaseResponderGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
}

COMPONENT_CONSTRUCT(CAudioPluginEffectCrossfadePhaseResponderGOC)
COMPONENT_SIZE(CAudioPluginEffectCrossfadePhaseResponderGOC)
