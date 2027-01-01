#include "Kyoto/Animation/CAnimChannel.hpp"

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CGraphFade.hpp"

CAnimChannel::CAnimChannel(int idx, NAnim::EGraphNodeType type, EAllowFade fade)
: CGraphNode(type, kGNS_Child), mIdx(idx), mActive(false), mAllowFade(fade == kAF_Yes), mRate(1.f) {}

CAnimChannel::~CAnimChannel() {}

CGraphNode* CAnimChannel::PrevActive(CAnimGraph& graph) { return FindPrev(graph.GetFirst()); }

void CAnimChannel::CollapseChannel(CChar& chr, CAnimChannel* previous) {
  if (previous == nullptr) {
    chr.Graph()->SetFirstChannel(GetNextChannel());
  } else {
    previous->mNext = mNext;
  }
  mActive = false;
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
}

void CAnimChannel::RemoveNode(CChar& chr, CGraphNode* previous, CGraphNode* node) {
  TRef next = node->Next();
  if (previous == nullptr) {
    SetRoot(chr, next.get());
  } else {
    previous->Next() = next;
  }
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
}

void CAnimChannel::SetRoot(CChar& chr, CGraphNode* root) {
  mRoot.assign(root);
  if (root == nullptr) {
    CollapseChannel(chr, static_cast< CAnimChannel* >(chr.Graph()->FindPriorActive(this)));
  }
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
}

void CAnimChannel::InsertNode(CChar& chr, CGraphNode* previous, CGraphNode* node) {
  TRef hold(node);
  if (previous == nullptr) {
    SetRoot(chr, node);
  } else {
    CGraphNode* const next = previous->GetNext();
    previous->Next().assign(node);
    node->Next().assign(next);
  }
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
}

// Weak: the compiler must not see here that it gives back its last argument.
[[gnu::weak]] CGraphNode* CAnimChannel::ReplaceNode(CChar& chr, CGraphNode* previous, CGraphNode* node, CGraphNode* with) {
  TRef hold(with);
  with->Next().assign(node->GetNext());
  if (previous == nullptr) {
    SetRoot(chr, with);
  } else {
    previous->Next().assign(with);
  }
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
  return with;
}

CGraphNode* CAnimChannel::ChannelFadeOut(CChar& chr, CGraphNode* previous, CGraphNode* node) {
  CGraphNode* const faded = node->FadeOut(chr);
  if (faded == node) {
    return node->GetNext();
  }
  if (faded == nullptr) {
    CGraphNode* const next = node->GetNext();
    RemoveNode(chr, previous, node);
    return next;
  }
  return ReplaceNode(chr, previous, node, faded);
}

CAnimChannelTree::CAnimChannelTree(int idx, EAllowFade fade) : CAnimChannel(idx, NAnim::kGNT_ChannelTree, fade) {}

CAnimChannelTree::~CAnimChannelTree() {}

bool CAnimChannelTree::AddNode(CChar& chr, CGraphNode* node) {
  SetRoot(chr, node);
  if (!mActive) {
    chr.Graph()->ActivateChannel(this);
    mActive = true;
  }
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
  return true;
}

bool CAnimChannelTree::PlayAnim(CChar& chr, const CAnimParms& parms) {
  // The new one takes the place of what fades.
  rstl::intrusive_ptr< CGraphFade > fade;
  if (mRoot.get() != nullptr && mRoot->GetType() == NAnim::kGNT_Fade) {
    fade.assign(static_cast< CGraphFade* >(mRoot.get()));
    SetRoot(chr, fade->Pop().get());
  }
  parms.mRoot = this;
  parms.mPrevious = mRoot.get();
  CGraphNode* node = parms.mAnimToPlay->Transition(chr, parms);
  if (node != nullptr) {
    if (mAllowFade && (fade.get() != nullptr || mRoot.get() == nullptr)) {
      node = node->FadeIn(chr, fade.get());
    }
    if (node != nullptr) {
      AddNode(chr, node);
    }
  }
  return true;
}

CGraphNode* CAnimChannelTree::Simplify(CChar& chr, CGraphNode* previous, bool& remove) {
  if (mRoot.get() == nullptr) {
    return nullptr;
  }
  const bool atEnd = mRoot->HasFlag(kF_AtEnd) && mAllowFade;
  mRoot->ClearFlag(kF_AtEnd);
  {
    bool removeRoot = false;
    const TRef node = mRoot->Simplify(chr, nullptr, removeRoot);
    if (node.get() != nullptr) {
      SetRoot(chr, node.get());
    } else if (removeRoot) {
      SetRoot(chr, nullptr);
    }
  }
  if (atEnd && mRoot.get() != nullptr) {
    SetRoot(chr, mRoot->FadeOut(chr));
    chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
  }
  if (mRoot.get() == nullptr) {
    remove = true;
  }
  return nullptr;
}

bool CAnimChannelTree::ReachedAnimEnd(CChar& chr, CGraphNodePath& path) {
  if (!mAllowFade) {
    return false;
  }
  mRoot->SetFlag(kF_AtEnd);
  chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
  return true;
}

bool CAnimChannelTree::IsAnimOver(const CChar& chr, int animId, float time) const {
  return mRoot.get() != nullptr ? mRoot->IsAnimOver(chr, animId, time) : true;
}

void CAnimChannelTree::Solve() { mRoot->Solve(); }

bool CAnimChannelTree::UpdateParams(const CChar& chr) { return mRoot.get() != nullptr ? mRoot->UpdateParams(chr) : true; }

void CAnimChannelTree::SetActiveAnchor(CChar& chr, uint anchor) {
  if (mRoot.get() != nullptr) {
    mRoot->SetActiveAnchor(chr, anchor);
  }
}

CTime32 CAnimChannelTree::GetAdvanceTime(const CChar& chr, const CTime32& time) const {
  CTime32 result = mRoot->GetAdvanceTime(chr, time);
  if (result.GetType() == kTT_Time) {
    if (mRate == 0.f) {
      return CTime32::sInfinite;
    }
    result.SetTime(result.GetTime() / mRate);
  }
  return result;
}

bool CAnimChannelTree::Advance(CChar& chr, float dt, CGraphNodePath& path) {
  if (mRoot.get() == nullptr) {
    return false;
  }
  path.Push(this);
  const bool result = mRoot->Advance(chr, mRate * dt, path);
  path.Pop();
  return result;
}

int CAnimChannelTree::GetStructureCount() const { return mRoot.get() != nullptr ? 1 : 0; }

bool CAnimChannelTree::ReversedStructure(int count, CGraphNode** nodes) {
  if (count > 0 && mRoot.get() != nullptr) {
    nodes[0] = mRoot.get();
    return true;
  }
  return false;
}

CAnimChannelChain::CAnimChannelChain(int idx, EAllowFade fade) : CAnimChannel(idx, NAnim::kGNT_ChannelChain, fade) {}

CAnimChannelChain::~CAnimChannelChain() {}

bool CAnimChannelChain::AddNode(CChar& chr, CGraphNode* node) {
  CGraphNode* last = nullptr;
  for (CGraphNode* it = mRoot.get(); it != nullptr; it = it->GetNext()) {
    last = it;
  }
  if (last == nullptr) {
    SetRoot(chr, node);
  } else {
    last->Next().assign(node);
  }
  if (!mActive) {
    chr.Graph()->ActivateChannel(this);
    mActive = true;
  }
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
  return true;
}

bool CAnimChannelChain::PlayAnim(CChar& chr, const CAnimParms& parms) {
  parms.mRoot = this;
  if (CGraphNode* node = parms.mAnimToPlay->Fade(chr, parms)) {
    AddNode(chr, node);
  }
  return true;
}

CGraphNode* CAnimChannelChain::Simplify(CChar& chr, CGraphNode* previous, bool& remove) {
  CGraphNode* last = nullptr;
  CGraphNode* node = mRoot.get();
  while (node != nullptr) {
    bool removeNode = false;
    const bool atEnd = node->HasFlag(kF_AtEnd) && mAllowFade;
    node->ClearFlag(kF_AtEnd);
    CGraphNode* next = node->GetNext();
    if (CGraphNode* simpler = node->Simplify(chr, last, removeNode)) {
      next = ReplaceNode(chr, last, node, simpler);
      chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
      node = simpler;
    } else if (removeNode) {
      RemoveNode(chr, last, node);
      node = nullptr; // what follows then goes to the front
    }
    if (node != nullptr && atEnd) {
      next = ChannelFadeOut(chr, last, node);
    }
    last = node;
    node = next;
  }
  if (mRoot.get() == nullptr) {
    remove = true;
  }
  return nullptr;
}

bool CAnimChannelChain::ReachedAnimEnd(CChar& chr, CGraphNodePath& path) {
  if (!mAllowFade) {
    return false;
  }
  path.GetNode(path.Find(this) + 1)->SetFlag(kF_AtEnd);
  chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
  return true;
}

bool CAnimChannelChain::IsAnimOver(const CChar& chr, int animId, float time) const {
  for (const CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    if (!node->IsAnimOver(chr, animId, time)) {
      return false;
    }
  }
  return true;
}

CTime32 CAnimChannelChain::GetAdvanceTime(const CChar& chr, const CTime32& time) const {
  CTime32 result = time;
  for (const CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    CTime32 one = node->GetAdvanceTime(chr, result);
    if (one.GetType() == kTT_Time) {
      if (mRate == 0.f) {
        one = CTime32::sInfinite;
      } else {
        one.SetTime(one.GetTime() / mRate);
      }
    }
    if (!one.IsValid()) {
      return one;
    }
    if (!result.IsNotLonger(one)) {
      result = one;
    }
  }
  return result;
}

bool CAnimChannelChain::Advance(CChar& chr, float dt, CGraphNodePath& path) {
  if (mRoot.get() == nullptr) {
    return false;
  }
  path.Push(this);
  for (CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    node->Advance(chr, mRate * dt, path);
  }
  path.Pop();
  return true;
}

void CAnimChannelChain::Solve() {
  for (CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    node->Solve();
  }
}

bool CAnimChannelChain::UpdateParams(const CChar& chr) {
  for (CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    node->UpdateParams(chr);
  }
  return true;
}

void CAnimChannelChain::SetActiveAnchor(CChar& chr, uint anchor) {
  for (CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    node->SetActiveAnchor(chr, anchor);
  }
}

bool CAnimChannel::SetRate(float rate) {
  if (rate < 0.f) {
    return false;
  }
  mRate = rate;
  return true;
}

CGraphNodePath* CAnimChannelTree::GetAnimPath(int animId, CGraphNodePath& path) const {
  CGraphNodePath* const found = mRoot->GetAnimPath(animId, path);
  if (found != nullptr) {
    path.Push(this);
  }
  return found;
}

CGraphNodePath* CAnimChannelChain::GetAnimPath(int animId, CGraphNodePath& path) const {
  // The one that was started last comes first.
  const int count = GetStructureCount();
  if (count != 0) {
    CGraphNode** const nodes = static_cast< CGraphNode** >(__builtin_alloca(count * sizeof(CGraphNode*)));
    if (const_cast< CAnimChannelChain* >(this)->ReversedStructure(count, nodes)) {
      for (int i = 0; i < count; ++i) {
        if (CGraphNodePath* found = nodes[i]->GetAnimPath(animId, path)) {
          path.Push(this);
          return found;
        }
      }
    }
  }
  return nullptr;
}

CAnimFragNode* CAnimChannelTree::SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) {
  return mRoot->SetupSolve(graph, below, influence);
}

CAnimFragMove* CAnimChannelTree::SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) {
  return mRoot->SetupMove(graph, parts, below);
}

CAnimFragNode* CAnimChannelTree::SetupEvent(CEventData& events, CAnimFragNode* node) {
  return mRoot->SetupEvent(events, node);
}

CAnimFragNode* CAnimChannelChain::SetupSolve(CAnimGraph& graph, CAnimFragNode* below,
                                             CAnimFragBlendInfluence* influence) {
  for (CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    below = node->SetupSolve(graph, below, influence);
  }
  return below;
}

CAnimFragMove* CAnimChannelChain::SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) {
  for (CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    below = node->SetupMove(graph, parts, below);
  }
  return below;
}

CAnimFragNode* CAnimChannelChain::SetupEvent(CEventData& events, CAnimFragNode* below) {
  for (CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    below = node->SetupEvent(events, below);
  }
  return below;
}

int CAnimChannelChain::GetStructureCount() const {
  int count = 0;
  for (const CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    ++count;
  }
  return count;
}

bool CAnimChannelChain::ReversedStructure(int count, CGraphNode** nodes) {
  int at = count - 1;
  for (CGraphNode* node = mRoot.get(); node != nullptr; node = node->GetNext()) {
    nodes[at--] = node;
  }
  return at == -1;
}

bool CAnimChannel::SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) { return false; }

bool CAnimChannel::IsAtEnd() const { return false; }

CGraphNode* CAnimChannel::RootNode() { return mRoot.get(); }
