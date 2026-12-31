#include "MetroidPrime/Components/CRhythmMatcherGOC.hpp"

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CImpulseDriverGOC.hpp"
#include "MetroidPrime/Components/CSoundGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRhythmMatcher.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_WindowOpened = {0xdc70469c};
static const NScriptMsg::EScriptEvent skSE_WindowClosed = {0xe9d034e4};
static const NScriptMsg::EScriptEvent skSE_Hit = {0xe7a2003b};
static const NScriptMsg::EScriptEvent skSE_Missed = {0x14b524e9};
static const NScriptMsg::EScriptEvent skSE_PressedOutside = {0x50428507};
static const NScriptMsg::EScriptLink skSL_Sound = {0x04240804};
static const NScriptMsg::EScriptLink skSL_ImpulseDriver = {0x6cbfa7c0};
static const EComponentInterfaceType skSoundInterface = EComponentInterfaceType(0xfdd83489);
static const EComponentInterfaceType skImpulseDriverInterface = EComponentInterfaceType(0xc0281ae7);

COMPONENT_CASTS_SOURCE(CRhythmMatcherGOC, 0x3dfd89f7)

COMPONENT_TYPE_SOURCE(CRhythmMatcherGOC, 0x3dfd89f7)

COMPONENT_INTERFACE_SOURCE(CRhythmMatcherGOC, 0x3dfd89f7)

void CRhythmMatcherGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xa48884b0:
    OnAction_Press(mgr, msg);
    break;
  }
}

void CRhythmMatcherGOC::OnAction_Release(CStateManager& mgr, const CScriptMsg& msg) {}

CRhythmMatcherGOC::CRhythmMatcherGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mStateManager(nullptr)
, mSound(kInvalidUniqueId)
, mListening(false) {
  mWindows.reserve(8);
}

CRhythmMatcherGOC::~CRhythmMatcherGOC() {}

void CRhythmMatcherGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mListening = IsReallyActive();
}

void CRhythmMatcherGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mPreEventSlot.reset();
  mPostEventSlot.reset();
}

float CRhythmMatcherGOC::GetMatcherTime(const CStateManager& mgr) const {
  if (const CSoundGOC* const sound = CSoundGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSound))) {
    return sound->GetAudioHandle().GetRetronomeTime();
  }
  return float(mgr.GetGameState().GetTotalPlayTime());
}

bool CRhythmMatcherGOC::IsRelevantEvent(NAxal::EEventType type, uint number) const {
  int pulse;
  switch (type) {
  case NAxal::kET_Marker:
    pulse = int(number) + 3;
    break;
  case NAxal::kET_Beat:
    pulse = 0;
    break;
  case NAxal::kET_HalfBeat:
    pulse = 1;
    break;
  case NAxal::kET_QuarterBeat:
    pulse = 2;
    break;
  case NAxal::kET_EighthBeat:
    pulse = 3;
    break;
  default:
    pulse = -1;
    break;
  }
  return mListening && pulse == int(Properties< SLdrRhythmMatcher >().mRetronomePulseType);
}

void CRhythmMatcherGOC::RetronomePreEventCallback(NAxal::EEventType type, uint number,
                                                  const NAxal::SRetronomeBeatSettings& settings) {
  if (IsRelevantEvent(type, number)) {
    OpenTimeWindow(*mStateManager);
  }
}

void CRhythmMatcherGOC::RetronomePostEventCallback(NAxal::EEventType type, uint number,
                                                   const NAxal::SRetronomeBeatSettings& settings) {
  if (IsRelevantEvent(type, number)) {
    CloseTimeWindow(*mStateManager);
  }
}

void CRhythmMatcherGOC::OpenTimeWindow(CStateManager& mgr) {
  if (mWindows.size() < mWindows.capacity()) {
    mWindows.push_back(STimeWindow(GetMatcherTime(mgr)));
    QueueScriptMsgs(skSE_WindowOpened, mgr);
  }
}

void CRhythmMatcherGOC::CloseTimeWindow(CStateManager& mgr) {
  QueueScriptMsgs(skSE_WindowClosed, mgr);
  if (!mWindows.empty()) {
    if (!mWindows.front().mPressed) {
      QueueScriptMsgs(skSE_Missed, mgr);
    }
    mWindows.pop_front();
  }
}

void CRhythmMatcherGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (mListening != active) {
    if (!active) {
      while (!mWindows.empty()) {
        CloseTimeWindow(mgr);
      }
    }
    mListening = active;
    mWindows.forget_all();
  }
}

void CRhythmMatcherGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mStateManager = &mgr;
  const SLdrRhythmMatcher& properties = Properties< SLdrRhythmMatcher >();
  ulong eventTypes;
  switch (int(properties.mRetronomePulseType)) {
  case 0:
    eventTypes = 1ul << NAxal::kET_Beat;
    break;
  case 1:
    eventTypes = 1ul << NAxal::kET_HalfBeat;
    break;
  case 2:
    eventTypes = 1ul << NAxal::kET_QuarterBeat;
    break;
  case 3:
    eventTypes = 1ul << NAxal::kET_EighthBeat;
    break;
  default:
    eventTypes = 1ul << NAxal::kET_Marker;
    break;
  }
  const TUniqueId object = FindLinkedObject(mgr.GetObjectManager(), skSL_Sound);
  if (object == kInvalidUniqueId) {
    CStateManagerGameData& data = *mgr.GameData();
    const NMusicManager::ERetronomeTrack track = NMusicManager::ERetronomeTrack(properties.mMusicDataRetronomeTrack);
    mPreEventSlot = data.ConnectToMusicChannelRetronomeSignal(
        FRetronomeCallback(this, &CRhythmMatcherGOC::RetronomePreEventCallback), track, -AsReal(properties.x44_),
        eventTypes);
    mPostEventSlot = data.ConnectToMusicChannelRetronomeSignal(
        FRetronomeCallback(this, &CRhythmMatcherGOC::RetronomePostEventCallback), track, -AsReal(properties.x48_),
        eventTypes);
  } else {
    const CGameObjectComponent* const found = mgr.GetObjectManager().GetComponentById(object);
    if (found != nullptr && found->EntityGOC() != nullptr) {
      mSound = found->EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skSoundInterface);
      if (CSoundGOC* const sound = CSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSound))) {
        mPreEventSlot =
            sound->ConnectToRetronomeSignal(FRetronomeCallback(this, &CRhythmMatcherGOC::RetronomePreEventCallback),
                                            -AsReal(properties.x44_), eventTypes);
        mPostEventSlot =
            sound->ConnectToRetronomeSignal(FRetronomeCallback(this, &CRhythmMatcherGOC::RetronomePostEventCallback),
                                            -AsReal(properties.x48_), eventTypes);
      }
    }
  }
}

void CRhythmMatcherGOC::OnAction_Press(CStateManager& mgr, const CScriptMsg& msg) {
  if (!mListening) {
    return;
  }
  ulong index = 0;
  while (index != ulong(long(mWindows.size())) && mWindows[index].mPressed) {
    ++index;
  }
  if (index == ulong(long(mWindows.size()))) {
    QueueScriptMsgs(skSE_PressedOutside, mgr);
    return;
  }
  mWindows[index].mPressed = true;
  QueueScriptMsgs(skSE_Hit, mgr);
  rstl::vector< TUniqueId > drivers;
  FindLinkedComponents(mgr.GetObjectManager(), skSL_ImpulseDriver, skImpulseDriverInterface, drivers);
  if (drivers.empty()) {
    return;
  }
  const SLdrRhythmMatcher& properties = Properties< SLdrRhythmMatcher >();
  const float before = AsReal(properties.x44_);
  const float after = AsReal(properties.x48_);
  const float late = GetMatcherTime(mgr) - mWindows[index].mStart - __builtin_fabsf(before);
  // -1 is as early as can be, 1 as late.
  float offset = 0.f;
  if (late < 0.f) {
    if (__builtin_fabsf(before) > 0.f) {
      offset = late / __builtin_fabsf(before);
    }
  } else if (late > 0.f && after > 0.f) {
    offset = late / after;
  }
  const float impulse = properties.mSpline.EvaluateAt(offset, nullptr);
  SLdrRealActionPayload value;
  value.mValue = __builtin_fabsf(impulse);
  const rstl::ncrc_ptr< SLdrRealActionPayload > payload =
      rstl::make_ncrc_ptr< SLdrRealActionPayload >(rstl::move(value));
  const NScriptMsg::EScriptAction action = impulse < 0.f ? CImpulseDriverGOC::GetNegativeImpulseWithDurationAction()
                                                         : CImpulseDriverGOC::GetPositiveImpulseWithDurationAction();
  for (const TUniqueId& driver : drivers) {
    EntityGOC()->GetArea()->QueueScriptMsg(
        CScriptMsg::Create(action, GetUniqueId(), driver, AsPayload(payload), NScriptMsg::EScriptEvent()));
  }
}

COMPONENT_CONSTRUCT(CRhythmMatcherGOC)
COMPONENT_SIZE(CRhythmMatcherGOC)
