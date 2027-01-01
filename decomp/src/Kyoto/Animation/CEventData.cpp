#include "Kyoto/Animation/CEventData.hpp"

#include "Kyoto/Animation/CActionData.hpp"
#include "Kyoto/Animation/CActionStream.hpp"
#include "Kyoto/Animation/CAnimFragData.hpp"
#include "Kyoto/Animation/CAnimFragNode.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CGraphNode.hpp"
#include "Kyoto/Animation/NAnimOp.hpp"
#include "Kyoto/Basics/CBasics.hpp"

CEventData::CEventData(CCharConstruct& construct, const rstl::optional_object< CObjectId >& area)
: mActions(nullptr)
, mEffects(nullptr)
, mStateNode(nullptr)
, mStateOps(nullptr)
, mStates(nullptr)
, mPreviousStates(nullptr)
, mStateFragCount(0)
, mFirstStateFrag(0)
, xa8_(nullptr)
, mAnimStateFrags(0)
, mStateFrags(0)
, mAreaAssetId(area) {
  const CCharInfo& info = ***construct.mInfo;
  mActions = info.GetEvents();
  mEffects = info.GetEffects();
}

bool CEventData::InitConstruct(CCharConstruct& construct, bool& has) {
  const CCharInfo& info = ***construct.mInfo;
  if (info.GetEffects() != nullptr || info.GetEvents() != nullptr) {
    construct.mEventDataSize = sizeof(CEventData);
    has = true;
  } else {
    has = false;
  }
  return true;
}

CEventData* CEventData::New(CCharConstruct& construct, const rstl::optional_object< CObjectId >& area) {
  return construct.mEventData != nullptr ? ::new (construct.mEventData) CEventData(construct, area) : nullptr;
}

void CEventData::InitCharacter(CChar& chr) {
  if (mEffects != nullptr) {
    const CCharInfo& info = *chr.GetInfo();
    if (mActions->HasParticles() && chr.Render()->GetScene()) {
      mParticleFx.reset(NEW CParticleFxManager(info, chr));
    }
    if (mActions->HasSounds()) {
      mAudioFx.reset(NEW CAudioFxManager(info));
    }
  }
  const CCharInfo::SAbsContext& context = chr.GetInfo()->GetAbsContext();
  mStateOps = context.mOps2;
  mStateFragCount = context.mStateFragCount;
  mFirstStateFrag = context.mFirstStateFrag;
  const SAnimFragInfo* const frags = context.mFrags;
  for (int i = 0; i < context.mFragCount; ++i) {
    const SAnimFragInfo& frag = frags[i]; // the game doesn't go on to the next one below, so all of the rest count
    while (frag.mKind == 5 && i < context.mFragCount) {
      mStateFrags |= 1 << i;
      ++i;
    }
  }
  if (mStateFragCount != 0) {
    CAnimFragData::AllocStateContextData(mStateFragCount, frags + mFirstStateFrag, mStates, mPreviousStates);
  }
  mAnimStateFrags = chr.GetInfo()->GetAnimContext().GetStateAnimFragBits();
}

CEventData::~CEventData() {
  if (CAnimFragNode* const node = mStateNode) {
    mStateNode = nullptr;
    node->~CAnimFragNode(); // its memory is mFragMem's
  }
  if (CAnimFragData** const states = mStates) {
    mStates = nullptr;
    ::operator delete(states);
  }
}

void CEventData::Reset(CChar& chr) {
  for (TQueue& queue : mQueues) {
    queue.clear();
  }
  for (int i = 0; i < mStateFragCount; ++i) {
    CBasics::FastZeroMemory(mStates[i]->GetData(), mStates[i]->GetSize());
    CBasics::FastZeroMemory(mPreviousStates[i]->GetData(), mPreviousStates[i]->GetSize());
  }
  if (mParticleFx.get() != nullptr) {
    mParticleFx->DestroyEffects();
  }
  if (mAudioFx.get() != nullptr) {
    mAudioFx->DestroyEffects();
  }
}

inline void CEventData::RunQueue(CChar& chr, TQueue& queue) {
  int count = queue.size();
  for (const SQueuedEvent* event = queue.data(); count > 0; --count, ++event) {
    mActions->GetAction(event->mId)->Run(chr, *event);
  }
  queue.clear();
}

void CEventData::Update(CChar& chr) {
  if (mStateFrags != 0) {
    if (chr.Pose()->HasUpdateFlags(CCharPose::kUF_SetupEvents)) {
      chr.Pose()->ClearUpdateFlags(CCharPose::kUF_SetupEvents);
      SetupState(chr);
    }
    if (mStateNode != nullptr) {
      const uint first = chr.Graph()->GetFirstMaskedFrag();
      mStateNode->Solve(~mAnimStateFrags, first != 0 ? uint(-1) << (first & 0x1f) : 0);
    }
    NAnimOp::solve_op_stream(NAnimOp::sAbsFuncSet, mStateOps, chr.Pose()->GetSpace(CCharPose::kS_Absolute),
                             chr.Pose()->GetSpace(CCharPose::kS_Anim));
    StateTrigger(chr);
  }
  RunQueue(chr, mQueues[kQ_Update]);
}

CAnimFragNode* CEventData::SetupState(CChar& chr) {
  mFragMem.Swap();
  CAnimFragNode* const old = mStateNode;
  mStateNode = nullptr;
  CAnimFragNode* node = nullptr;
  for (CGraphNode* root = chr.Graph()->GetFirst(); root != nullptr; root = root->GetNext()) {
    node = root->SetupEvent(*this, node);
  }
  mStateNode = node;
  CCharPose* const pose = chr.Pose();
  const uint frags = node != nullptr
                         ? node->Setup(*chr.Graph(), mFragMem, ~mAnimStateFrags, pose->GetSpace(CCharPose::kS_Anim))
                         : 0;
  pose->SetupFragBits_NoRestore(chr, frags, mAnimStateFrags);
  if (old != nullptr) {
    old->~CAnimFragNode();
  }
  return node;
}

void CEventData::StateTrigger(CChar& chr) {
  CAnimFragData** const now = chr.Pose()->GetSpace(CCharPose::kS_Absolute);
  uint first = 0;
  for (int i = 0; i < mStateFragCount; ++i) {
    CAnimFragData* const last = mStates[i];
    const uint* const values = static_cast< const uint* >(now[i + mFirstStateFrag]->GetData());
    const uint count = last->GetSize() / sizeof(uint);
    uint* const lastValues = static_cast< uint* >(last->GetData());
    uint* const olderValues = static_cast< uint* >(mPreviousStates[i]->GetData());
    for (uint word = 0; word < count; ++word) {
      const uint previous = lastValues[word];
      const uint value = values[word];
      const uint older = olderValues[word];
      lastValues[word] = value;
      olderValues[word] = previous;
      uint on = value & ~previous & ~older;
      uint off = ~previous & ~value & older;
      while (on != 0) {
        const uint bit = 31 - __builtin_clz(on);
        on &= ~(1 << bit);
        const CEventId& id = mActions->GetStateEvent((bit | first) + word * 32, 0);
        if (id.HasAction()) {
          AddEvent(id, -1);
        }
      }
      while (off != 0) {
        const uint bit = 31 - __builtin_clz(off);
        off &= ~(1 << bit);
        const CEventId& id = mActions->GetStateEvent((bit | first) + word * 32, 1);
        if (id.HasAction()) {
          AddEvent(id, -1);
        }
      }
    }
    first += count * 32;
  }
  if (!mQueues[kQ_State].empty()) {
    RunQueue(chr, mQueues[kQ_State]);
  }
}

void CEventData::AddEvent(const CEventId& id, int anim) {
  const uint number = id.GetQueue();
  TQueue& queue = mQueues[number != 3 ? number : 0];
  if (queue.size() >= queue.capacity()) {
    queue.reserve(queue.size() + 8);
  }
  queue.push_back(SQueuedEvent(id, anim));
}

void CEventData::AdvanceEventQueue(CChar& chr, TQueue& queue) { RunQueue(chr, queue); }

bool CEventData::AddNotifySignal(const FAnimUserNotify& function, void* data) {
  if (mActions != nullptr && mActions->HasUserEvents()) {
    mSignals.AddUserSignal(function, data);
    return true;
  }
  return false;
}

bool CEventData::AddScriptSignal(const FAnimScriptNotify& function, void* data) {
  if (mActions != nullptr && mActions->HasScriptEvents()) {
    mSignals.AddScriptSignal(function, data);
    return true;
  }
  return false;
}
