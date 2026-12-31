#include "Kyoto/Animation/CAnimGraph.hpp"

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimChannel.hpp"
#include "Kyoto/Animation/CAnimFragMove.hpp"
#include "Kyoto/Animation/CAnimFragNode.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CEventData.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Animation/CTimeMath.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CMath.hpp"

CAnimGraph::CAnimGraph(const CCharConstruct& construct, int channelCount)
: mActive(nullptr)
, mMove(nullptr)
, mSolve(nullptr)
, mRate(1.f)
, mFragCount(0)
, mPaused(false)
, mFirstMaskedFrag(0)
, mFragInfos(nullptr)
, mChannelCount(static_cast< short >(channelCount))
, mChannels(nullptr)
, mParamDatabase(nullptr) {
  const CCharInfo& info = *construct.mInfo->operator->();
  mFragCount = info.GetAnimContext().mFragCount;
  mChannels = reinterpret_cast< CAnimChannel** >(this + 1);
  mFragInfos = info.GetAnimContext().mFrags;
  ConstructChannels(info);
}

void CAnimGraph::ConstructChannels(const CCharInfo& info) {
  const int count = info.GetChannelCount();
  for (int i = 0; i < count; ++i) {
    const CCharInfo::SChannel& channel = info.GetChannel(i);
    const CAnimChannel::EAllowFade fade = CAnimChannel::EAllowFade(channel.mAllowFade);
    if (channel.mChain) {
      mChannels[i] = new CAnimChannelChain(i, fade);
    } else {
      mChannels[i] = new CAnimChannelTree(i, fade);
    }
    CGraphNode::intrusive_add_ref(mChannels[i]);
  }
}

CAnimGraph::~CAnimGraph() {
  if (CAnimFragNode* const solve = mSolve) {
    mSolve = nullptr;
    solve->~CAnimFragNode();
  }
  mMove = nullptr;
  for (int i = 0; i < mChannelCount; ++i) {
    if (CAnimChannel* const channel = mChannels[i]) {
      mChannels[i] = nullptr;
      CGraphNode::intrusive_dec_ref(channel);
    }
  }
}

bool CAnimGraph::InitConstruct(CCharConstruct& construct) {
  construct.mAnimGraphSize = (*construct.mInfo)->GetChannelCount() * sizeof(CAnimChannel*) + sizeof(CAnimGraph);
  return true;
}

CAnimGraph* CAnimGraph::New(CCharConstruct& construct) {
  return new (construct.mAnimGraph) CAnimGraph(construct, (*construct.mInfo)->GetChannelCount());
}

void CAnimGraph::InitCharacter(CChar&) {}

void CAnimGraph::Reset(CChar& chr) { ClearAllChannels(chr); }

void CAnimGraph::SetActiveAnchor(CChar& chr, uint anchor) {
  for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
    channel->SetActiveAnchor(chr, anchor);
  }
}

void CAnimGraph::SetupSolve(CChar& chr) {
  mSolveMem.Swap();
  CAnimFragNode* const old = mSolve;
  mSolve = nullptr;
  CAnimFragNode* solve = nullptr;
  for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
    solve = channel->SetupSolve(*this, solve, nullptr);
  }
  mSolve = solve;
  CCharPose& pose = *chr.Pose();
  uint frags = 0;
  if (solve != nullptr) {
    frags = solve->Setup(*this, mSolveMem, ~pose.GetRestorableFrags(), pose.GetSpace(CCharPose::kS_Anim));
  }
  pose.SetupFragBits(frags, pose.GetRestorableFrags());
  if (old != nullptr) {
    old->~CAnimFragNode();
  }
}

void CAnimGraph::SetupMove() {
  mMoveMem.Clear();
  mMove = nullptr;
  if (mActive != nullptr) {
    mMove = mActive->SetupMove(*this, CAnimFragMove::kP_Rotation | CAnimFragMove::kP_Translation, nullptr);
  }
}

void CAnimGraph::UpdateParams(const CChar& chr) {
  for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
    channel->UpdateParams(chr);
  }
}

CTime32 CAnimGraph::CalculateAdvanceTime(const CChar& chr, const CTime32& time) const {
  CTime32 shortest = time;
  for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
    const CTime32 own = channel->GetAdvanceTime(chr, shortest);
    if (!own.IsValid()) {
      return CTime32(kTT_Invalid, 0.f);
    }
    shortest = shortest.IsNotLonger(own) ? shortest : own;
  }
  return shortest;
}

void CAnimGraph::Simplify(CChar& chr) {
  CAnimChannel* previous = nullptr;
  for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
    bool remove = false;
    channel->Simplify(chr, previous, remove);
    previous = channel;
  }
}

bool CAnimGraph::Advance(CChar& chr, float dt) {
  float left = CTimeMath::Round(mRate * dt);
  if (mPaused) {
    left = 0.f;
  }
  UpdateParams(chr);
  CCharPose& pose = *chr.Pose();
  if (CCoordsNoScale* const movement = pose.Movement()) {
    *movement = CCoordsNoScale::sIdentity;
    pose.SetMovementParts(0);
  }
  if (left == 0.f && pose.HasUpdateFlags(CCharPose::kUF_Simplify)) {
    pose.ClearUpdateFlags(CCharPose::kUF_Simplify);
    Simplify(chr);
    return true;
  }

  CGraphNodePath path(
      static_cast< const CGraphNode** >(__builtin_alloca(CGraphNodePath::sPathAllocDepth * sizeof(const CGraphNode*))),
      CGraphNodePath::sPathAllocDepth);
  while (left > 0.f) {
    if (pose.HasUpdateFlags(CCharPose::kUF_Simplify)) {
      pose.ClearUpdateFlags(CCharPose::kUF_Simplify);
      Simplify(chr);
    }
    CTime32 step = CalculateAdvanceTime(chr, CTime32(left));
    if (!step.IsValid()) {
      Simplify(chr);
      step = CalculateAdvanceTime(chr, step);
      if (!step.IsValid()) {
        return false;
      }
    }
    for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
      channel->Advance(chr, step.GetTime(), path);
    }
    left -= step.GetTime();
    if (__builtin_fabsf(left) < 1e-5f) {
      left = 0.f;
    }

    if (pose.HasUpdateFlags(CCharPose::kUF_SetupMove)) {
      pose.ClearUpdateFlags(CCharPose::kUF_SetupMove);
      SetupMove();
    }
    if (mMove != nullptr) {
      CCoordsNoScale* const movement = pose.Movement();
      CCoordsNoScale more;
      uint parts = mMove->SolveMove(&more);
      if ((parts & CAnimFragMove::kP_Translation) != 0 && more.Translation() == CVector3f::skZeroVector) {
        parts &= ~CAnimFragMove::kP_Translation;
      }
      if ((parts & CAnimFragMove::kP_Rotation) != 0 && more.Rotation() == CQuaternion::sNoRotation) {
        parts &= ~CAnimFragMove::kP_Rotation;
      }
      if ((parts & CAnimFragMove::kP_Translation) != 0) {
        if ((pose.GetMovementParts() & CAnimFragMove::kP_Rotation) != 0) {
          more.Translation() = movement->Rotation().Transform(more.Translation());
        }
        movement->Translation() += more.Translation();
      }
      if ((parts & CAnimFragMove::kP_Rotation) != 0) {
        movement->Rotation() = CQuaternion::Multiply(movement->Rotation(), more.Rotation());
      }
      pose.SetMovementParts(pose.GetMovementParts() | parts);
    }

    if (pose.HasUpdateFlags(CCharPose::kUF_Simplify)) {
      pose.ClearUpdateFlags(CCharPose::kUF_Simplify);
      Simplify(chr);
    }
  }

  CCoordsNoScale* const movement = pose.Movement();
  if (movement != nullptr && pose.HasCharToLocal() && pose.GetX27()) {
    const CCoords& charToLocal = pose.CharToLocal();
    if ((pose.GetMovementParts() & CAnimFragMove::kP_Translation) != 0) {
      movement->Translation() = charToLocal.TransformVelocity(movement->Translation());
    }
    if ((pose.GetMovementParts() & CAnimFragMove::kP_Rotation) != 0) {
      const CQuaternion& rotation = charToLocal.GetRotation();
      movement->Rotation() = CQuaternion::Multiply(CQuaternion::Multiply(rotation, movement->Rotation()),
                                                  CQuaternion(rotation.GetScalar(), -rotation.GetVector()))
                                .BuildNormalized();
    }
  }
  if (CEventData* const events = chr.EventData()) {
    events->Update(chr);
  }
  return true;
}

void CAnimGraph::ApplyResults(CChar& chr) {
  CCharPose& pose = *chr.Pose();
  if (pose.HasUpdateFlags(CCharPose::kUF_SetupSolve)) {
    pose.ClearUpdateFlags(CCharPose::kUF_SetupSolve);
    SetupSolve(chr);
  }
  for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
    channel->Solve();
  }
  if (mSolve != nullptr) {
    mSolve->Solve(0, mFirstMaskedFrag != 0 ? -1 << (mFirstMaskedFrag & 0x1f) : 0);
  }
  pose.ClearUpdateFlags(CCharPose::kUF_Apply);
  pose.SetUpdateFlags(CCharPose::kUF_Relative | CCharPose::kUF_Absolute | CCharPose::kUF_Done);
}

bool CAnimGraph::PlayAnim(CChar& chr, const CAnimParms& parms) {
  const CAnim* const anim = chr.GetInfo()->GetAnimByIdx(parms.mAnim);
  if (anim == nullptr) {
    return false;
  }
  parms.mAnimToPlay = anim;
  uchar channel = parms.mChannel;
  if (parms.mChannel <= 0) {
    channel = anim->GetChannel();
  } else if (channel >= mChannelCount) {
    return false;
  }
  const bool plays = mChannels[channel]->PlayAnim(chr, parms);
  CCharPose& pose = *chr.Pose();
  if (pose.HasUpdateFlags(CCharPose::kUF_SetupMove)) {
    pose.ClearUpdateFlags(CCharPose::kUF_SetupMove);
    SetupMove();
  }
  return plays;
}

void CAnimGraph::ActivateChannel(CAnimChannel* channel) {
  CAnimChannel* previous = nullptr;
  CAnimChannel* next = mActive;
  while (next != nullptr && next->GetIdx() <= channel->GetIdx()) {
    previous = next;
    next = next->GetNextChannel();
  }
  if (previous != nullptr) {
    previous->Next().assign(channel);
  } else {
    mActive = channel;
  }
  channel->Next().assign(next);
}

CGraphNode* CAnimGraph::FindPriorActive(const CAnimChannel* channel) {
  if (mActive == channel) {
    return nullptr;
  }
  for (CAnimChannel* prior = mActive; prior != nullptr; prior = prior->GetNextChannel()) {
    if (prior->GetNextChannel() == channel) {
      return channel != nullptr ? prior : nullptr;
    }
  }
  return nullptr;
}

bool CAnimGraph::StopAnim(CChar& chr, const CAnimStopParms& parms) {
  bool stopped = false;
  CAnimChannel* previous = nullptr;
  for (CAnimChannel* channel = mActive; channel != nullptr;) {
    if (!channel->AllowsFade()) {
      previous = channel;
      channel = channel->GetNextChannel();
      continue;
    }
    for (CGraphNode* node = channel->GetRoot(); node != nullptr;) {
      CGraphNode* next = node->GetNext();
      const CGraphAnim* const anim = node->FindRightMostAnim(true);
      if (anim != nullptr && parms.GetAnim() == anim->GetAnim()->GetId()) {
        if (parms.IsNow()) {
          channel->RemoveNode(chr, nullptr, node);
          stopped = true;
        } else {
          next = channel->ChannelFadeOut(chr, nullptr, node); // This doesn't count as stopped.
        }
      }
      node = next;
    }
    CAnimChannel* const next = channel->GetNextChannel();
    if (channel->GetRoot() == nullptr) {
      channel->CollapseChannel(chr, previous);
    } else {
      previous = channel;
    }
    if (stopped && !parms.IsForAll()) {
      return true;
    }
    channel = next;
  }
  return stopped;
}

void CAnimGraph::ClearAllChannels(CChar& chr) {
  for (CAnimChannel* channel = mActive; channel != nullptr;) {
    CAnimChannel* const next = channel->GetNextChannel();
    channel->CollapseChannel(chr, nullptr);
    channel = next;
  }
}

void CAnimGraph::ClearSecondaryChannels(CChar& chr) {
  CAnimChannel* previous = nullptr;
  for (CAnimChannel* channel = mActive; channel != nullptr;) {
    CAnimChannel* const next = channel->GetNextChannel();
    if (channel->AllowsFade()) {
      channel->CollapseChannel(chr, previous);
    } else {
      previous = channel;
    }
    channel = next;
  }
}

CGraphAnim* CAnimGraph::GetFirstAnimInst(int animId) const {
  for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
    for (CGraphNode* node = channel->GetRoot(); node != nullptr; node = node->GetNext()) {
      // The channel each time, not the node.
      if (CGraphAnim* const anim = CGraphNodeStructure::Of(channel).FindRightMostWithAnimId(channel, animId)) {
        return anim;
      }
    }
  }
  return nullptr;
}

void CAnimGraph::GenerateNodeIdList() const {
  mNodeIds.clear();
  for (CAnimChannel* channel = mActive; channel != nullptr; channel = channel->GetNextChannel()) {
    CGraphNodeStructure::Of(channel).BuildAnimNodeIds(channel, mNodeIds);
  }
}

int CAnimGraph::UpdateAnimRefs(const CChar& chr, int count, const int* ids, uchar* states) const {
  CCharPose& pose = const_cast< CCharPose& >(chr.GetPose());
  if (pose.HasUpdateFlags(CCharPose::kUF_NodeIds)) {
    pose.ClearUpdateFlags(CCharPose::kUF_NodeIds);
    GenerateNodeIdList();
  }
  int left = 0;
  if (mNodeIds.data() != nullptr) {
    const int nodeCount = mNodeIds.size();
    for (int i = 0; i < count; ++i) {
      if (ids[i] == -1) {
        ++left;
      } else if (states[i] != 0) {
        states[i] = 0;
        for (int j = 0; j < nodeCount; ++j) {
          if (mNodeIds.data()[j] == ids[i]) {
            states[i] = 1;
            ++left;
            break;
          }
        }
      }
    }
  }
  return left;
}

CGraphNode* CAnimGraph::FindNodeById(int id) const {
  return mActive != nullptr ? CGraphNodeStructure::Of(mActive).FindNodeById(mActive, id) : nullptr;
}
