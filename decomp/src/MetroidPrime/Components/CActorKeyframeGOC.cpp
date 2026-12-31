#include "MetroidPrime/Components/CActorKeyframeGOC.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimSecondaryPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorKeyframe.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimOverIndexEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimStartedIndexEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skActivateGameObject = {'ACTV'};
static const NScriptMsg::EScriptEvent skStarted = {0xfd843a9};
static const NScriptMsg::EScriptEvent skStartedByIndex = {0x4821ac65};
static const NScriptMsg::EScriptEvent skEnded = {0x5d3dd46a};
static const NScriptMsg::EScriptEvent skEndedByIndex = {0x6844559d};
static const NScriptMsg::EScriptEvent skDurationOver = {0xe40c7d0c};
static const NScriptMsg::EScriptEvent skSequenceEnded = {0xb154ed9c};
static const NScriptMsg::EScriptEvent skPaused = {0x8f43e353};
static const NScriptMsg::EScriptEvent skResumed = {0xfea67410};
static const NScriptMsg::EScriptEvent skScriptEvent0 = {0x1f200792};
static const NScriptMsg::EScriptEvent skScriptEvent1 = {0x111ac8d1};
static const NScriptMsg::EScriptEvent skScriptEvent2 = {0x23a63003};
static const NScriptMsg::EScriptLink skTargets = {0xf51f84fc};
static const NScriptMsg::EScriptEvent skEndedOne[20] = { // one for each of the first animations
    {0xefb0ac9}, {0xa9baae7d}, {0x553e8204}, {0x2cfe70af}, {0x563e00aa},
    {0xfdb3911b}, {0x8740e533}, {0x9655c7ec}, {0xe35241d8}, {0x9ec2cf8c},
    {0x847c42f8}, {0xb7e578e4}, {0x1e2b0e10}, {0xc1d44c55}, {0x1e241bb},
    {0xa99058ea}, {0x2d8c76c4}, {0x41c29db7}, {0xd973a53b}, {0x2b25c244},
};

COMPONENT_CASTS_SOURCE(CActorKeyframeGOC, 0x1fb9af22)

COMPONENT_TYPE_SOURCE(CActorKeyframeGOC, 0x1fb9af22)

COMPONENT_INTERFACE_SOURCE(CActorKeyframeGOC, 0x1fb9af22)

void CActorKeyframeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x6fe33492:
    OnAction_StartAnim00(mgr, msg);
    break;
  case 0xbe7b02cd:
    OnAction_StartAnim01(mgr, msg);
    break;
  case 0xc3534d7:
    OnAction_StartAnim02(mgr, msg);
    break;
  case 0xf349af98:
    OnAction_StartAnim03(mgr, msg);
    break;
  case 0xcae91e4d:
    OnAction_StartAnim04(mgr, msg);
    break;
  case 0xde89a2e9:
    OnAction_StartAnim05(mgr, msg);
    break;
  case 0xddebe36b:
    OnAction_StartAnim06(mgr, msg);
    break;
  case 0x3e381be4:
    OnAction_StartAnim07(mgr, msg);
    break;
  case 0x9453a619:
    OnAction_StartAnim08(mgr, msg);
    break;
  case 0xc3e2d011:
    OnAction_StartAnim09(mgr, msg);
    break;
  case 0xcccf2422:
    OnAction_StartAnim10(mgr, msg);
    break;
  case 0x135ab94c:
    OnAction_StartAnim11(mgr, msg);
    break;
  case 0xce61a061:
    OnAction_StartAnim12(mgr, msg);
    break;
  case 0x9d0c23f6:
    OnAction_StartAnim13(mgr, msg);
    break;
  case 0x51352f37:
    OnAction_StartAnim14(mgr, msg);
    break;
  case 0xb937989:
    OnAction_StartAnim15(mgr, msg);
    break;
  case 0x262ce8e6:
    OnAction_StartAnim16(mgr, msg);
    break;
  case 0xc136f157:
    OnAction_StartAnim17(mgr, msg);
    break;
  case 0xb2989156:
    OnAction_StartAnim18(mgr, msg);
    break;
  case 0x7e29f9ef:
    OnAction_StartAnim19(mgr, msg);
    break;
  case 0xd86c1c6:
    OnAction_Pause(mgr, msg);
    break;
  case 0xee1a3dc:
    OnAction_SetMirrored(mgr, msg);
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
  case 0x5f6410ef:
    OnAction_Resume(mgr, msg);
    break;
  case 0x5fcccf64:
    OnAction_ToggleMirrored(mgr, msg);
    break;
  case 0x6ffa354a:
    OnAction_SetNotMirrored(mgr, msg);
    break;
  case 0x70f9fa94:
    OnAction_StopSecondary(mgr, msg);
    break;
  case 0xb7de77d7:
    OnAction_StartAnimByIndex(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  }
}

void CActorKeyframeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}
CActorKeyframeGOC::CActorKeyframeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CActorKeyframeGOC::Think)
, mCurrentIndex(-1)
, mTimeLeft(0.f)
, mPlaying(false)
, mStarted(false)
, mMirrored(false)
, mPhaseDriven(kPD_No) {}

CActorKeyframeGOC::~CActorKeyframeGOC() {}

void CActorKeyframeGOC::Think(CStateManager& mgr, float dt) {
  if (!Properties< SLdrActorKeyframe >().x46_ && mPlaying) {
    if (const SLdrActorKeyframeAnimationInfo* const info = GetAnimInfoFromArrayIndex(mCurrentIndex)) {
      if (!info->x98_) {
        ThinkOneShot(mgr, *info);
      } else if (info->x99_ && mTimeLeft > 0.f) {
        ThinkLoopingWithDuration(mgr, dt, *info);
      }
    }
  }
  for (rstl::vector< TUniqueId >::iterator it = mTargets.begin(); it != mTargets.end();) {
    const TUniqueId id = *it;
    const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      ++it;
    } else {
      it = mTargets.erase(it);
      const rstl::vector< TUniqueId >::iterator listened = rstl::find(mListenedIds.begin(), mListenedIds.end(), id);
      if (listened != mListenedIds.end()) {
        mListenedIds.erase(listened);
      }
    }
  }
  UpdateThinkHandle();
}

void CActorKeyframeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandle();
}

void CActorKeyframeGOC::UpdateThinkHandle() {
  mThinkSlot.SetActive((mPlaying || !mTargets.empty()) && IsReallyActive());
}

void CActorKeyframeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  TryAutoStartLogic(mgr);
  UpdateThinkHandle();
}

void CActorKeyframeGOC::TryAutoStartLogic(CStateManager& mgr) {
  if (!mStarted && IsReallyActive()) {
    const int index = Properties< SLdrActorKeyframe >().x40_;
    if (index >= 0) {
      StartAnimation(mgr, index, OriginatorOf(*this), kPD_No);
    }
  }
}

void CActorKeyframeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  TryAutoStartLogic(mgr);
}

void CActorKeyframeGOC::StartAnimation(CStateManager& mgr, int index, const NScriptMsg::SOriginator& originator,
                                       const EPhaseDriven& phaseDriven) {
  if (!IsReallyActive()) {
    return;
  }
  mStarted = true;
  const SLdrActorKeyframeAnimationInfo* const info = GetAnimInfoFromArrayIndex(index);
  if (info == nullptr) {
    return;
  }
  mPhaseDriven = phaseDriven;
  float duration = 0.f;
  bool played = false;
  if (Properties< SLdrActorKeyframe >().x45_ && originator.mId != kInvalidUniqueId) {
    played = PlayKeyframedAnimation(originator.mId, mgr, *info, duration, index);
  } else if (!Properties< SLdrActorKeyframe >().x46_) {
    const SScriptLinkList& links = GetLinks();
    for (SScriptLinkList::const_iterator it = links.begin(); it != links.end(); ++it) {
      if (it->mLink == skTargets) {
        CUniqueIdEnumerator ids = mgr.ObjectManager().GetUniqueIdListForConnection(it->mTarget);
        while (ids.HasNext()) {
          played |= PlayKeyframedAnimation(ids.GetNext(), mgr, *info, duration, index);
        }
      }
    }
  }
  if (!played) {
    return;
  }
  mCurrentIndex = index;
  mPlaying = true;
  mTimeLeft = AsReal(info->x88_);
  if (info->x9a_) {
    mTimeLeft *= duration;
  }
  QueueScriptMsgs(skStarted, mgr, originator);
  const SConnectionRange connections = GetConnectionRange(skStartedByIndex, ETypedefInterfaceType(0xfc308e0));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (int(static_cast< const SLdrAnimStartedIndexEventCriteria& >(*it->mCriteria).x8_) == mCurrentIndex) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
  if (Properties< SLdrActorKeyframe >().x47_ || Properties< SLdrActorKeyframe >().x18_[mCurrentIndex].xa0_) {
    mOriginator = originator;
  }
  UpdateThinkHandle();
}

void CActorKeyframeGOC::SetGridParametersForCurrentAnimation(CStateManager& mgr, const CVector2f& parameters) {
  if (IsReallyActive() && mPlaying) {
    if (const SLdrActorKeyframeAnimationInfo* const info = GetAnimInfoFromArrayIndex(mCurrentIndex)) {
      for (rstl::vector< TUniqueId >::const_iterator it = mTargets.begin(); it != mTargets.end(); ++it) {
        SetGridParametersForComponent(*it, mgr, *info, parameters);
      }
    }
  }
}

const SLdrActorKeyframeAnimationInfo* CActorKeyframeGOC::GetAnimInfoFromArrayIndex(int index) const {
  const TSLdrVector< SLdrActorKeyframeAnimationInfo >& infos = Properties< SLdrActorKeyframe >().x18_;
  return index >= 0 && index < infos.size() ? infos.data() + index : nullptr;
}

bool CActorKeyframeGOC::SetGridParametersForComponent(TUniqueId id, CStateManager& mgr,
                                                      const SLdrActorKeyframeAnimationInfo& info,
                                                      const CVector2f& parameters) {
  if (CChar* const character = CharacterForComponent(id, mgr)) {
    const int anim = GetAnimIdFromArrayInfo(*character, info);
    if (anim != -1) {
      return info.x9c_ ? character->SetSecondaryGridParameters(anim, parameters)
                       : character->SetGridParameters(anim, parameters);
    }
  }
  return false;
}

void CActorKeyframeGOC::SetPhaseForCurrentAnimation(CStateManager& mgr, float phase) {
  if (IsReallyActive() && mPlaying) {
    if (const SLdrActorKeyframeAnimationInfo* const info = GetAnimInfoFromArrayIndex(mCurrentIndex)) {
      if (info->xa1_) {
        const float x = info->x18_.EvaluateAt(phase, nullptr);
        const float y = info->x50_.EvaluateAt(phase, nullptr);
        SetGridParametersForCurrentAnimation(mgr, CVector2f(x, y));
      } else {
        for (rstl::vector< TUniqueId >::const_iterator it = mTargets.begin(); it != mTargets.end(); ++it) {
          SetPhaseForComponent(*it, mgr, phase);
        }
      }
    }
  }
}

bool CActorKeyframeGOC::SetPhaseForComponent(TUniqueId id, CStateManager& mgr, float phase) {
  if (CChar* const character = CharacterForComponent(id, mgr)) {
    character->SetPhase(phase);
    return true;
  }
  return false;
}

void CActorKeyframeGOC::StartAnimation(CStateManager& mgr, const CScriptMsg& msg) {
  StartAnimation(mgr, GetArrayIndexFromStartAnimScriptAction(msg.GetAction()), msg.GetOriginator(), kPD_No);
}

CChar* CActorKeyframeGOC::CharacterForComponent(TUniqueId id, CStateManager& mgr) const {
  if (CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
    return render->Character();
  }
  if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id)) {
    if (CEntityGOC* const entity = component->EntityGOC()) {
      if (IRenderMethod* const method = entity->FirstRenderMethod(mgr)) {
        return method->Character();
      }
    }
  }
  return nullptr;
}

int CActorKeyframeGOC::GetAnimIdFromArrayInfo(const CChar& character,
                                              const SLdrActorKeyframeAnimationInfo& info) const {
  const rstl::optional_object< int > anim =
      character.GetInfo()->GetAnimIdByNameHash(CStringHashedCase(info.x0_).GetHash());
  return anim.valid() ? *anim : -1;
}

void CActorKeyframeGOC::ThinkOneShot(CStateManager& mgr, const SLdrActorKeyframeAnimationInfo& info) {
  for (rstl::vector< TUniqueId >::const_iterator it = mTargets.begin(); it != mTargets.end(); ++it) {
    if (mPhaseDriven == kPD_Yes) {
      mPlaying = true;
      continue;
    }
    if (const CChar* const character = CharacterForComponent(*it, mgr)) {
      const int anim = GetAnimIdFromArrayInfo(*character, info);
      if (anim != -1) {
        mPlaying = info.x9c_ ? character->IsSecondaryAnimationActive(anim) : character->IsAnimTimeRemaining(0.f);
      }
    }
    if (!mPlaying) {
      mTargets.clear();
      QueueScriptMsgs(skEnded, mgr);
      QueueScriptMsgs(skEndedOne[mCurrentIndex], mgr);
      const SConnectionRange connections = GetConnectionRange(skEndedByIndex, ETypedefInterfaceType(0x7c1c5173));
      SConnectionRange::const_iterator connection = connections.begin();
      const SConnectionRange::const_iterator end = connections.end();
      for (; connection != end; ++connection) {
        if (int(static_cast< const SLdrAnimOverIndexEventCriteria& >(*connection->mCriteria).x8_) == mCurrentIndex) {
          QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                           OriginatorOf(*this));
        }
      }
      StartNextAnimation(mgr, info);
      return;
    }
  }
}

void CActorKeyframeGOC::ThinkLoopingWithDuration(CStateManager& mgr, float dt,
                                                 const SLdrActorKeyframeAnimationInfo& info) {
  mTimeLeft -= dt;
  if (!(mTimeLeft <= 0.f)) {
    return;
  }
  mPlaying = false;
  for (rstl::vector< TUniqueId >::const_iterator it = mTargets.begin(); it != mTargets.end(); ++it) {
    if (CChar* const character = CharacterForComponent(*it, mgr)) {
      const int anim = GetAnimIdFromArrayInfo(*character, info);
      if (anim != -1) {
        if (info.x9c_) {
          character->DelSecondaryAnimation(anim, !info.x9d_, true);
        } else {
          const rstl::optional_object< int > current = character->GetRightMostAnimationId();
          if (current.valid() && *current == anim) {
            character->DisableLoopingExt(anim);
          }
        }
      }
    }
  }
  mTargets.clear();
  QueueScriptMsgs(skDurationOver, mgr);
  StartNextAnimation(mgr, info);
}

void CActorKeyframeGOC::StartNextAnimation(CStateManager& mgr, const SLdrActorKeyframeAnimationInfo& info) {
  if (mOriginator.valid()) {
    if (Properties< SLdrActorKeyframe >().x47_) {
      const int next = mCurrentIndex + 1;
      if (next < Properties< SLdrActorKeyframe >().x18_.size()) {
        StartAnimation(mgr, next, *mOriginator, mPhaseDriven);
        return;
      }
      QueueScriptMsgs(skSequenceEnded, mgr, *mOriginator);
    } else if (info.xa0_) {
      StartAnimation(mgr, info.x94_, *mOriginator, mPhaseDriven);
      return;
    }
    mOriginator.clear();
  }
}

int CActorKeyframeGOC::GetArrayIndexFromStartAnimScriptAction(NScriptMsg::EScriptAction action) const {
  switch (action.mValue) {
  case 0x6fe33492:
    return 0;
  case 0xbe7b02cd:
    return 1;
  case 0xc3534d7:
    return 2;
  case 0xf349af98:
    return 3;
  case 0xcae91e4d:
    return 4;
  case 0xde89a2e9:
    return 5;
  case 0xddebe36b:
    return 6;
  case 0x3e381be4:
    return 7;
  case 0x9453a619:
    return 8;
  case 0xc3e2d011:
    return 9;
  case 0xcccf2422:
    return 10;
  case 0x135ab94c:
    return 11;
  case 0xce61a061:
    return 12;
  case 0x9d0c23f6:
    return 13;
  case 0x51352f37:
    return 14;
  case 0xb937989:
    return 15;
  case 0x262ce8e6:
    return 16;
  case 0xc136f157:
    return 17;
  case 0xb2989156:
    return 18;
  case 0x7e29f9ef:
    return 19;
  default:
    return -1;
  }
}

void CActorKeyframeGOC::StartPhaseDrivenAnimation(CStateManager& mgr, int index,
                                                  const NScriptMsg::SOriginator& originator) {
  StartAnimation(mgr, index, originator, kPD_Yes);
}

bool CActorKeyframeGOC::PlayKeyframedAnimation(TUniqueId id, CStateManager& mgr,
                                               const SLdrActorKeyframeAnimationInfo& info, float& duration, int index) {
  const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity == nullptr) {
    return false;
  }
  if (!entity->IsReallyActive() && Properties< SLdrActorKeyframe >().x44_) {
    QueueScriptMsg(CScriptMsg::Create(skActivateGameObject, GetUniqueId(), entity->GetUniqueId(),
                                      rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
  }
  if (CChar* const character = CharacterForComponent(id, mgr)) {
    const int anim = GetAnimIdFromArrayInfo(*character, info);
    if (anim != -1) {
      if (info.x9c_) {
        const rstl::optional_object< CAnimSecondaryPlaybackParms > parms = BuildSecondaryAnimPlaybackParms(anim, info);
        if (parms.valid()) {
          duration = character->GetAnimationDuration(anim, nullptr);
          character->PlaySecondaryAnimation(*parms);
        }
      } else {
        const rstl::optional_object< CAnimPlaybackParms > parms = BuildAnimPlaybackParms(mgr, *character, anim, info);
        if (parms.valid()) {
          duration = character->GetAnimationDuration(anim, nullptr);
          character->PlayAnimation(*parms);
        }
      }
      AddKeyframeTarget(id, *character);
      return true;
    }
  }
  return false;
}

rstl::optional_object< CAnimSecondaryPlaybackParms >
CActorKeyframeGOC::BuildSecondaryAnimPlaybackParms(int anim, const SLdrActorKeyframeAnimationInfo& info) const {
  return CAnimSecondaryPlaybackParms(anim, info.x98_, mMirrored != info.x9b_);
}

void CActorKeyframeGOC::AddKeyframeTarget(TUniqueId id, CChar& character) {
  if (rstl::find(mListenedIds.begin(), mListenedIds.end(), id) == mListenedIds.end()) {
    mListenedIds.reserve(mListenedIds.size() + 1);
    mListenedIds.push_back(id);
    character.ConnectScriptSignal(&CActorKeyframeGOC::OnScriptEvent, this);
  }
  if (rstl::find(mTargets.begin(), mTargets.end(), id) == mTargets.end()) {
    mTargets.reserve(mTargets.size() + 1);
    mTargets.push_back(id);
  }
  UpdateThinkHandle();
}

rstl::optional_object< CAnimPlaybackParms >
CActorKeyframeGOC::BuildAnimPlaybackParms(CStateManager& mgr, const CChar& character, int anim,
                                          const SLdrActorKeyframeAnimationInfo& info) const {
  CAnimPlaybackParms parms(uint(anim), info.x98_);
  parms.SetRate(info.x8c_ != 1.f && info.x8c_ > 0.f ? info.x8c_ : 1.f);
  parms.SetTimeOffset(info.x9f_ ? EntityGOC()->GetArea()->Random().RangeF(0.f, AsReal(info.x90_))
                                : AsReal(info.x90_));
  parms.SetMirrored(mMirrored != info.x9b_);
  parms.SetSnap(info.x9e_);
  parms.Set1c(!info.x9e_);
  return parms;
}

static inline const NScriptMsg::EScriptEvent& EventOf(uint type) {
  switch (type) {
  case 0:
    return skScriptEvent0;
  case 1:
    return skScriptEvent1;
  case 2:
    return skScriptEvent2;
  default:
    return NScriptMsg::skNoEvent;
  }
}

void CActorKeyframeGOC::OnScriptEvent(void* self, const CAnimScriptNotify& notify) {
  CActorKeyframeGOC& keyframe = *static_cast< CActorKeyframeGOC* >(self);
  if (keyframe.mPlaying) {
    const CStateManager& mgr = *notify.GetStateManager();
    const NScriptMsg::SOriginator originator = OriginatorOf(keyframe);
    const SConnectionRange connections =
        keyframe.GetConnectionRange(EventOf(notify.GetType()), ETypedefInterfaceType(0xa62a133d));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (notify.GetValue() == static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId()) {
        keyframe.QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
  }
}

int CActorKeyframeGOC::GetAnimIdOfRightMostAnim(CStateManager& mgr) {
  if (!mTargets.empty()) {
    if (const CChar* const character = CharacterForComponent(mTargets.front(), mgr)) {
      const rstl::optional_object< int > anim = character->GetRightMostAnimationId();
      if (anim.valid()) {
        return *anim;
      }
    }
  }
  return -1;
}

inline void CActorKeyframeGOC::StopSecondaryAnimation(TUniqueId id, CStateManager& mgr,
                                                      const SLdrActorKeyframeAnimationInfo& info) {
  if (CChar* const character = CharacterForComponent(id, mgr)) {
    const int anim = GetAnimIdFromArrayInfo(*character, info);
    if (anim != -1 && character->IsSecondaryAnimationActive(anim)) {
      character->DelSecondaryAnimation(anim, !info.x9d_, true);
    }
  }
}

void CActorKeyframeGOC::OnAction_StopSecondary(CStateManager& mgr, const CScriptMsg& msg) {
  const SLdrActorKeyframeAnimationInfo* const info = GetAnimInfoFromArrayIndex(mCurrentIndex);
  if (info == nullptr || !mPlaying || !info->x9c_) {
    return;
  }
  if (Properties< SLdrActorKeyframe >().x45_ && msg.GetOriginator().mId != kInvalidUniqueId) {
    StopSecondaryAnimation(msg.GetOriginator().mId, mgr, *info);
  } else {
    for (rstl::vector< TUniqueId >::const_iterator it = mTargets.begin(); it != mTargets.end(); ++it) {
      StopSecondaryAnimation(*it, mgr, *info);
    }
  }
  mPlaying = false;
  mTargets.clear();
  UpdateThinkHandle();
}

void CActorKeyframeGOC::OnAction_StartAnimByIndex(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrIntActionPayload& payload) {
  StartAnimation(mgr, payload.x8_, msg.GetOriginator(), kPD_No);
}

void CActorKeyframeGOC::OnAction_StartAnim00(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim01(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim02(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim03(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim04(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim05(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim06(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim07(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim08(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim09(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim10(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim11(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim12(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim13(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim14(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim15(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim16(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim17(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim18(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_StartAnim19(CStateManager& mgr, const CScriptMsg& msg) { StartAnimation(mgr, msg); }

void CActorKeyframeGOC::OnAction_ToggleMirrored(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = !mMirrored;
  }
}

void CActorKeyframeGOC::OnAction_SetMirrored(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = true;
  }
}

void CActorKeyframeGOC::OnAction_SetNotMirrored(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = false;
  }
}

void CActorKeyframeGOC::OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg) {
  bool paused = false;
  for (rstl::vector< TUniqueId >::const_iterator it = mTargets.begin(); it != mTargets.end(); ++it) {
    if (CChar* const character = CharacterForComponent(*it, mgr)) {
      character->SetPauseAnimation(true);
      paused = true;
    }
  }
  if (paused) {
    QueueScriptMsgs(skPaused, mgr);
  }
}

void CActorKeyframeGOC::OnAction_Resume(CStateManager& mgr, const CScriptMsg& msg) {
  bool resumed = false;
  for (rstl::vector< TUniqueId >::const_iterator it = mTargets.begin(); it != mTargets.end(); ++it) {
    if (CChar* const character = CharacterForComponent(*it, mgr)) {
      character->SetPauseAnimation(false);
      resumed = true;
    }
  }
  if (resumed) {
    QueueScriptMsgs(skResumed, mgr);
  }
}

COMPONENT_CONSTRUCT(CActorKeyframeGOC)

// None without a list of animations.
rstl::memory_description ComputeSizeForActorKeyframeGOC(rstl::memory_description size, const SGOComponentInstanceData&,
                                                        const SGOComponentProperties& properties) {
  if (static_cast< const SLdrActorKeyframe& >(properties).x8_ != CObjectId::Invalid()) {
    size += rstl::memory_description::of< CActorKeyframeGOC >();
  }
  return size;
}
