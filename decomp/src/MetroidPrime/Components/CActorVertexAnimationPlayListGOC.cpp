#include "MetroidPrime/Components/CActorVertexAnimationPlayListGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorVertexAnimationPlayList.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderVertexAnimatedModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skAnimStarted = {0x56cab3c7};
static const NScriptMsg::EScriptEvent skAnimEnded = {0x7b0b2099};
static const NScriptMsg::EScriptEvent skAnimEndedByIndex = {0x64fcb7e};
static const NScriptMsg::EScriptLink skModels = {0xb7834d03};
static const NScriptMsg::EScriptAction skActivateGameObject = {'ACTV'};

struct SIdLess {
  inline bool operator()(TUniqueId a, TUniqueId b) const { return a.GetRaw() < b.GetRaw(); }
};

COMPONENT_CASTS_SOURCE(CActorVertexAnimationPlayListGOC, 0x75560ce3)

COMPONENT_TYPE_SOURCE(CActorVertexAnimationPlayListGOC, 0x75560ce3)

COMPONENT_INTERFACE_SOURCE(CActorVertexAnimationPlayListGOC, 0x75560ce3)

void CActorVertexAnimationPlayListGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xcc953a1f:
    OnAction_QueueAnimByIndex(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xeada60aa:
    OnAction_StartAnimByIndex(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  }
}

void CActorVertexAnimationPlayListGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CActorVertexAnimationPlayListGOC::OnAction_ResumeAnim(CStateManager& mgr, const CScriptMsg& msg) {}

void CActorVertexAnimationPlayListGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CActorVertexAnimationPlayListGOC::OnAction_PauseAnim(CStateManager& mgr, const CScriptMsg& msg) {}

CActorVertexAnimationPlayListGOC::CActorVertexAnimationPlayListGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CActorVertexAnimationPlayListGOC::Think)
, mOriginatorId(kInvalidUniqueId)
, mTargetsOwnObject(false)
, mTempo(0.f)
, mHasFollowUps(false) {}

CActorVertexAnimationPlayListGOC::~CActorVertexAnimationPlayListGOC() {}

void CActorVertexAnimationPlayListGOC::OnAction_StartAnimByIndex(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    TPlayAnimHints hints;
    hints.Set(kPAH_StopCurrent, true);
    if (QueueAnimByIndex(mgr, msg.GetOriginator().mId, payload, hints)) {
      const rstl::ncrc_ptr< SLdrIntActionPayload > index = rstl::make_ncrc_ptr< SLdrIntActionPayload >();
      index->x8_ = payload.x8_;
      QueueScriptMsgs(skAnimStarted, mgr, msg.GetOriginator(), AsPayload(index));
    }
  }
}

void CActorVertexAnimationPlayListGOC::OnAction_QueueAnimByIndex(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    QueueAnimByIndex(mgr, msg.GetOriginator().mId, payload, TPlayAnimHints());
  }
}

void CActorVertexAnimationPlayListGOC::Think(CStateManager& mgr, float dt) {
  const rstl::vector< TUniqueId >& targets = UpdateActiveTargets(mgr);
  for (rstl::vector< TUniqueId >::const_iterator it = targets.begin(); it != targets.end(); ++it) {
    if (CRenderVertexAnimatedModel* const model = RenderVertexAnimatedModelForComponent(mgr, *it)) {
      model->SetDynamicPlayRate(mTempo / float(Properties< SLdrActorVertexAnimationPlayList >().x40_));
    }
  }
  mThinkSlot.SetActive(false);
}

void CActorVertexAnimationPlayListGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const TUniqueId renderId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xdf31ec16));
  if (const CGameObjectComponent* const render = mgr.ObjectManager().GetComponentById(renderId)) {
    mTargetsOwnObject =
        static_cast< const CRenderGOC* >(render)->GetRenderMethod()->GetAsRenderVertexAnimatedModel() != nullptr;
  }
  const SLdrActorVertexAnimationPlayList& properties = Properties< SLdrActorVertexAnimationPlayList >();
  for (TSLdrVector< SLdrActorVertexAnimationPlayListEntry >::const_iterator it = properties.x18_.begin();
       it != properties.x18_.end(); ++it) {
    if (it->x2d_) {
      mHasFollowUps = true;
      break;
    }
  }
  if (properties.x4b_) {
    mTempo = float(properties.x40_);
    mRetronomeSlot = mgr.GameData()->ConnectToMusicChannelRetronomeSignal(
        FRetronomeCallback(this, &CActorVertexAnimationPlayListGOC::RetronomeEventCallback),
        NMusicManager::ERetronomeTrack(properties.x44_ + 1), 0.f, 1 << NAxal::kET_TempoStart | 1 << NAxal::kET_TempoChange);
  }
}

void CActorVertexAnimationPlayListGOC::RetronomeEventCallback(NAxal::EEventType event, uint value,
                                                              const NAxal::SRetronomeBeatSettings& beat) {
  if (event == NAxal::kET_TempoStart || event == NAxal::kET_TempoChange) {
    mTempo = beat.mTempo;
    mThinkSlot.SetActive(true);
  }
}

const rstl::vector< TUniqueId >& CActorVertexAnimationPlayListGOC::UpdateActiveTargets(CStateManager& mgr) {
  mTargets.clear();
  if (!Properties< SLdrActorVertexAnimationPlayList >().x49_) {
    FindLinkedObjects(mgr.ObjectManager(), skModels, mTargets);
  } else if (mOriginatorId != kInvalidUniqueId) {
    mTargets.reserve(1);
    mTargets.push_back(mOriginatorId);
  }
  if (mTargetsOwnObject) {
    mTargets.reserve(mTargets.size() + 1);
    mTargets.push_back(EntityGOC()->GetUniqueId());
  }
  return mTargets;
}

const rstl::vector< TUniqueId >&
CActorVertexAnimationPlayListGOC::UpdateActiveTargets(CStateManager& mgr, const TUniqueId& originator) {
  mOriginatorId = originator;
  return UpdateActiveTargets(mgr);
}

CRenderVertexAnimatedModel* CActorVertexAnimationPlayListGOC::RenderVertexAnimatedModelForComponent(CStateManager& mgr,
                                                                                                   TUniqueId id) {
  IRenderMethod* method = nullptr;
  if (CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
    method = render->RenderMethod();
  } else if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id)) {
    if (CEntityGOC* const entity = component->EntityGOC()) {
      method = entity->FirstRenderMethod(mgr);
    }
  }
  return method != nullptr ? method->AsRenderVertexAnimatedModel() : nullptr;
}

void CActorVertexAnimationPlayListGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && Properties< SLdrActorVertexAnimationPlayList >().x4b_);
}

bool CActorVertexAnimationPlayListGOC::QueueAnimByIndex(CStateManager& mgr, const TUniqueId& originator,
                                                        const SLdrIntActionPayload& payload,
                                                        const TPlayAnimHints& hints) {
  bool result = false;
  const int index = payload.x8_;
  if (CheckPlayIndex(index)) {
    const rstl::vector< TUniqueId >& targets = UpdateActiveTargets(mgr, originator);
    for (rstl::vector< TUniqueId >::const_iterator it = targets.begin(); it != targets.end(); ++it) {
      result |= QueueAnimByIndex(mgr, *it, index, hints);
    }
  }
  return result;
}

bool CActorVertexAnimationPlayListGOC::SetAnimPhaseByIndex(CStateManager& mgr, int index, float phase) {
  if (!CheckPlayIndex(index)) {
    return false;
  }
  const rstl::vector< TUniqueId >& targets = UpdateActiveTargets(mgr);
  for (rstl::vector< TUniqueId >::const_iterator it = targets.begin(); it != targets.end(); ++it) {
    CRenderVertexAnimatedModel* const model = RenderVertexAnimatedModelForComponent(mgr, *it);
    if (model == nullptr) {
      return false;
    }
    const SLdrActorVertexAnimationPlayListEntry& entry =
        Properties< SLdrActorVertexAnimationPlayList >().x18_[index];
    model->SetVertAnimPhaseByName(entry.x0_, false,
                                  NGameVertexAnimation::EPlayDirection(entry.mVertexAnimationPlayDirection),
                                  NGameVertexAnimation::EPlayWrapMode(entry.mVertexAnimationPlayWrapMode), phase);
  }
  return true;
}

bool CActorVertexAnimationPlayListGOC::CheckPlayIndex(int index) const {
  return index >= 0 && index < Properties< SLdrActorVertexAnimationPlayList >().x18_.size();
}

const SLdrActorVertexAnimationPlayListEntry*
CActorVertexAnimationPlayListGOC::GetNextAnimEntryPtr(const SLdrActorVertexAnimationPlayListEntry* entry) const {
  const SLdrActorVertexAnimationPlayList& properties = Properties< SLdrActorVertexAnimationPlayList >();
  const TSLdrVector< SLdrActorVertexAnimationPlayListEntry >& entries = properties.x18_;
  if (!entries.empty()) {
    if (properties.x4a_) {
      const ulong next = entry - entries.data() + 1;
      return next < ulong(entries.size()) ? entries.data() + next : nullptr;
    }
    if (entry->x2d_) {
      const int next = entry->x28_;
      return CheckPlayIndex(next) ? entries.data() + next : nullptr;
    }
  }
  return nullptr;
}

bool CActorVertexAnimationPlayListGOC::QueueAnimByIndex(CStateManager& mgr, TUniqueId target, int index,
                                                        const TPlayAnimHints& hints) {
  CRenderVertexAnimatedModel* const model = RenderVertexAnimatedModelForComponent(mgr, target);
  if (model == nullptr || !CheckPlayIndex(index)) {
    return false;
  }
  if (rstl::binary_find(mConnectedIds.begin(), mConnectedIds.end(), target, SIdLess()) ==
      mConnectedIds.end()) {
    mConnectedIds.reserve(mTargets.size());
    mUserEventSlots.reserve(mTargets.size());
    mConnectedIds.insert_into(
        rstl::lower_bound(mConnectedIds.begin(), mConnectedIds.end(), target, SIdLess()), 1,
        rstl::const_counting_iterator< TUniqueId >(&target, 0));
    mUserEventSlots.push_back(model->ConnectVertAnimUserEvent(
        TFunctorR< void, CStateManager&, const NVertAnimUtil::CVertAnimUserNotify&, const TUniqueId >(
            this, &CActorVertexAnimationPlayListGOC::OnVertAnimEvent)));
  }
  if (hints.Has(kPAH_StopCurrent)) {
    model->StopVertAnim();
  }
  const TSLdrVector< SLdrActorVertexAnimationPlayListEntry >& entries =
      Properties< SLdrActorVertexAnimationPlayList >().x18_;
  if (entries.data() != nullptr) {
    for (const SLdrActorVertexAnimationPlayListEntry* entry = entries.data() + index; entry != nullptr;
         entry = GetNextAnimEntryPtr(entry)) {
      const float time = entry->x2c_ ? EntityGOC()->GetArea()->Random().RangeF(0.f, AsReal(entry->x24_))
                                     : AsReal(entry->x24_);
      model->QueueVertAnimByName(entry->x0_, uint(entry - entries.data()), false,
                                 NGameVertexAnimation::EPlayDirection(entry->mVertexAnimationPlayDirection),
                                 NGameVertexAnimation::EPlayWrapMode(entry->mVertexAnimationPlayWrapMode),
                                 entry->x20_, time);
    }
  }
  if (Properties< SLdrActorVertexAnimationPlayList >().x48_) {
    if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(target)) {
      const CEntityGOC* const entity = component->EntityGOC();
      if (entity != nullptr && !entity->IsReallyActive()) {
        QueueScriptMsg(CScriptMsg::Create(skActivateGameObject, GetUniqueId(), entity->GetUniqueId(),
                                          rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
      }
    }
  }
  return true;
}

void CActorVertexAnimationPlayListGOC::OnVertAnimEvent(CStateManager& mgr,
                                                       const NVertAnimUtil::CVertAnimUserNotify& notify,
                                                       TUniqueId id) {
  if (notify.GetNotifyType() == NVertAnimUtil::kVUN_End) {
    const CGameObjectComponent* const component = mgr.ObjectManager().GetComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      const NScriptMsg::SOriginator originator(id, component->EntityGOC()->Placement().mTransform);
      QueueScriptMsgs(skAnimEnded, mgr, originator);
      const SConnectionRange connections = GetConnectionRange(skAnimEndedByIndex, ETypedefInterfaceType(0xceae520));
      SConnectionRange::const_iterator it = connections.begin();
      const SConnectionRange::const_iterator end = connections.end();
      for (; it != end; ++it) {
        if (uint(static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_) == notify.GetPlaylistIndex()) {
          QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
        }
      }
    }
  }
}

COMPONENT_CONSTRUCT(CActorVertexAnimationPlayListGOC)
COMPONENT_SIZE(CActorVertexAnimationPlayListGOC)
