#include "MetroidPrime/Components/CRetronomeGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CSoundGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRetronome.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Sound = {0x6119320c};
static const EComponentInterfaceType skSoundInterface = EComponentInterfaceType(0xfdd83489);

static const NScriptMsg::EScriptEvent skSE_Beat = {0x7cd0f7aa};
static const NScriptMsg::EScriptEvent skSE_Measure = {0x5bb39a63};
static const NScriptMsg::EScriptEvent skSE_Phrase = {0x314b68a8};
static const NScriptMsg::EScriptEvent skSE_TempoEnd = {0xd6926f98};
static const NScriptMsg::EScriptEvent skSE_MeasureEnd = {0xb55054e7};
static const NScriptMsg::EScriptEvent skSE_PhraseEnd = {0x4b67bbce};
static const NScriptMsg::EScriptEvent skSE_TempoStart = {0xbf6bbf50};
static const NScriptMsg::EScriptEvent skSE_MeasureStart = {0x481fdfce};
static const NScriptMsg::EScriptEvent skSE_PhraseStart = {0x67b6e1eb};
static const NScriptMsg::EScriptEvent skSE_HalfBeat = {0x64ad388c};
static const NScriptMsg::EScriptEvent skSE_QuarterBeat = {0x0f3b4e2b};
static const NScriptMsg::EScriptEvent skSE_EighthBeat = {0xc91051a9};
static const NScriptMsg::EScriptEvent skSE_Markers[20] = {
    {0xeb99c4e3}, {0x6510e45f}, {0xef2fa564}, {0x7f474251}, {0xdaad1384}, {0xec94ef49}, {0xcdf79519},
    {0x9520ed7d}, {0x35bea833}, {0x60975ddb}, {0x064beb41}, {0xbca98d96}, {0x2eeb476d}, {0xad39564e},
    {0xe724a785}, {0x18ab5a8b}, {0xec1275a9}, {0xbbc520ef}, {0x4cb8cf12}, {0x0d423f8e}};

COMPONENT_CASTS_SOURCE(CRetronomeGOC, 0x845e492a)

CRetronomeGOC::CRetronomeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mMgr(nullptr) {}

CRetronomeGOC::~CRetronomeGOC() {}

COMPONENT_TYPE_SOURCE(CRetronomeGOC, 0x845e492a)

COMPONENT_INTERFACE_SOURCE(CRetronomeGOC, 0x845e492a)

void CRetronomeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CRetronomeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRetronomeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  SetupEventHandle(mgr);
}

void CRetronomeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mEventSlot.reset();
}

void CRetronomeGOC::SetupEventHandle(CStateManager& mgr) {
  mMgr = &mgr;
  const TUniqueId soundId = FindLinkedObject(mgr.GetObjectManager(), skSL_Sound);
  const SLdrRetronome& properties = Properties< SLdrRetronome >();
  ulong events = ulong(properties.x10_) << NAxal::kET_Beat;
  if (properties.x11_) {
    events |= 1ul << NAxal::kET_HalfBeat;
  }
  if (properties.x12_) {
    events |= 1ul << NAxal::kET_QuarterBeat;
  }
  if (properties.x13_) {
    events |= 1ul << NAxal::kET_EighthBeat;
  }
  const float offset = -properties.x8_;
  mEventSlot.reset();
  if (soundId == kInvalidUniqueId) {
    mEventSlot = mgr.GameData()->ConnectToMusicChannelRetronomeSignal(
        FRetronomeCallback(this, &CRetronomeGOC::RetronomeEventCallback),
        NMusicManager::ERetronomeTrack(properties.mMusicDataRetronomeTrack), offset, events);
  } else if (const CGameObjectComponent* const object = mgr.GetObjectManager().GetComponentById(soundId)) {
    if (const CEntityGOC* const entity = object->EntityGOC()) {
      if (CSoundGOC* const sound = CSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(
              entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skSoundInterface)))) {
        mEventSlot = sound->ConnectToRetronomeSignal(FRetronomeCallback(this, &CRetronomeGOC::RetronomeEventCallback),
                                                     offset, events);
      }
    }
  }
}

void CRetronomeGOC::RetronomeEventCallback(NAxal::EEventType type, uint marker,
                                           const NAxal::SRetronomeBeatSettings& settings) {
  if (!IsReallyActive()) {
    return;
  }
  NScriptMsg::EScriptEvent event = NScriptMsg::skNoEvent;
  switch (type) {
  case NAxal::kET_Marker:
    event = skSE_Markers[marker - 1];
    break;
  case NAxal::kET_Beat:
    event = skSE_Beat;
    break;
  case NAxal::kET_Measure:
    event = skSE_Measure;
    break;
  case NAxal::kET_Phrase:
    event = skSE_Phrase;
    break;
  case NAxal::kET_TempoEnd:
    event = skSE_TempoEnd;
    break;
  case NAxal::kET_MeasureEnd:
    event = skSE_MeasureEnd;
    break;
  case NAxal::kET_PhraseEnd:
    event = skSE_PhraseEnd;
    break;
  case NAxal::kET_TempoStart:
    event = skSE_TempoStart;
    break;
  case NAxal::kET_MeasureStart:
    event = skSE_MeasureStart;
    break;
  case NAxal::kET_PhraseStart:
    event = skSE_PhraseStart;
    break;
  case NAxal::kET_HalfBeat:
    event = skSE_HalfBeat;
    break;
  case NAxal::kET_QuarterBeat:
    event = skSE_QuarterBeat;
    break;
  case NAxal::kET_EighthBeat:
    event = skSE_EighthBeat;
    break;
  default:
    break;
  }
  if (event.mValue != NScriptMsg::skNoEvent.mValue) {
    QueueScriptMsgs(event, *mMgr);
  }
}

COMPONENT_CONSTRUCT(CRetronomeGOC)
COMPONENT_SIZE(CRetronomeGOC)
