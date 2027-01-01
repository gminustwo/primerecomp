#include "Kyoto/Animation/CGraphBlendTransition.hpp"

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimFragMove.hpp"
#include "Kyoto/Animation/CAnimFragNode.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Animation/CGraphFade.hpp"
#include "Kyoto/Math/CMath.hpp"

CGraphBlendTransition::CGraphBlendTransition(const CAnimTransBlend* transition, CGraphNode* from, CGraphNode* to)
: CGraphNode(NAnim::kGNT_BlendTransition, kGNS_Pair)
, mFrom(from)
, mTo(to)
, mTransition(transition)
, mBlend(0.f)
, mTime(0.f)
, mRate(1.f)
, mTransitionFlags(0) {}

CGraphBlendTransition::~CGraphBlendTransition() {}

CGraphNode* CGraphBlendTransition::New(CChar& chr, const CAnimTransBlend* transition, const CAnimParms& parms,
                                       CGraphNode* to) {
  if (parms.mPrevious->GetType() == NAnim::kGNT_BlendTransition) {
    int depth = 0;
    static_cast< CGraphBlendTransition* >(parms.mPrevious)->NestedTransition(chr, 1, depth);
    if (depth > 7) {
      return parms.mResult;
    }
  }
  CGraphBlendTransition* const node = new CGraphBlendTransition(transition, parms.mPrevious, to);
  node->mTransitionFlags = parms.mTransitionFlags;
  return node;
}

int CGraphBlendTransition::NestedTransition(CChar& chr, int depth, int& count) {
  mRate = 1.5f;
  if (depth > 1) {
    float rate = 1.5f;
    for (int i = 1; i < depth; ++i) {
      rate *= 1.5f;
    }
    mRate = rate;
    if (rate > 16.f) {
      mRate = 16.f;
    }
  }
  if (count < depth) {
    count = depth;
  }
  if (mFrom->GetType() == NAnim::kGNT_BlendTransition) {
    return static_cast< CGraphBlendTransition* >(mFrom.get())->NestedTransition(chr, depth + 1, count);
  }
  return 1;
}

void CGraphBlendTransition::GetTransitionLoopState(int& from, int& to) const {
  from = mTransition->HasFlag(CAnimTransBlend::kF_LoopFrom) ? CAnimValues::kLF_Forever : 0;
  to = mTransition->HasFlag(CAnimTransBlend::kF_LoopTo) ? CAnimValues::kLF_Forever : 0;
}

bool CGraphBlendTransition::SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) {
  if ((mask & CAnimValues::kLF_Forever) != 0) {
    int from;
    int to;
    GetTransitionLoopState(from, to);
    flags = CAnimValues::ELoopFlags(flags | to);
  }
  return mTo->SetLooping(flags, mask);
}

CTime32 CGraphBlendTransition::GetAdvanceTime(const CChar& chr, const CTime32& time) const {
  float left = CTimeMath::Round(mTransition->GetDuration() - mTime);
  if (left == 0.f) {
    return CTime32::sInvalid;
  }
  left /= mRate;
  if (!time.IsInfinite()) {
    left = CMath::FastMin(left, time.GetTime());
  }
  CTime32 from(left);
  if (mTransition->HasFlag(CAnimTransBlend::kF_AdvanceFrom)) {
    from = mFrom->GetAdvanceTime(chr, from);
    if (!from.IsValid()) {
      return CTime32::sInvalid;
    }
  }
  CTime32 to(left);
  if (mTransition->HasFlag(CAnimTransBlend::kF_AdvanceTo)) {
    to = mTo->GetAdvanceTime(chr, to);
    if (!to.IsValid()) {
      return CTime32::sInvalid;
    }
  }
  return CTime32(CMath::FastMin(from.GetTime(), to.GetTime()));
}

CAnimFragMove* CGraphBlendTransition::SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) {
  uint both = 0;
  if (mTransition->HasFlag(CAnimTransBlend::kF_BlendTranslation)) {
    both |= CAnimFragMove::kP_Translation;
  }
  if (mTransition->HasFlag(CAnimTransBlend::kF_BlendRotation)) {
    both |= CAnimFragMove::kP_Rotation;
  }
  both &= parts;
  if (both == 0) {
    return mTo->SetupMove(graph, parts, nullptr);
  }
  CAnimFragMove* from = mFrom->SetupMove(graph, both, nullptr);
  CAnimFragMove* to = mTo->SetupMove(graph, parts, nullptr);
  if (to == nullptr) {
    if (from == nullptr) {
      return nullptr;
    }
    to = CAnimFragMoveData::New(graph, &CCoordsNoScale::sIdentity, from->GetParts());
  } else if (from == nullptr) {
    from = CAnimFragMoveData::New(graph, &CCoordsNoScale::sIdentity, to->GetParts());
  }
  return CAnimFragMoveBlend::New(graph, from, to, this, GetBlendFactor,
                                 mTransition->HasFlag(CAnimTransBlend::kF_BlendTranslation),
                                 mTransition->HasFlag(CAnimTransBlend::kF_BlendRotation));
}

const float CGraphBlendTransition::GetBlendFactor(const CGraphNode* node) {
  return static_cast< const CGraphBlendTransition* >(node)->mBlend;
}

void CGraphBlendTransition::Solve() {
  mFrom->Solve();
  mTo->Solve();
}

CAnimFragNode* CGraphBlendTransition::SetupSolve(CAnimGraph& graph, CAnimFragNode* below,
                                                 CAnimFragBlendInfluence* influence) {
  CAnimFragNode* const from = mFrom->SetupSolve(graph, nullptr, nullptr);
  CAnimFragNode* const to = mTo->SetupSolve(graph, nullptr, nullptr);
  CAnimFragNode* const blend = CAnimFragNodeBlend::New(graph.SolveMem(), from, to, this, GetBlendFactor);
  if (below == nullptr) {
    return blend;
  }
  if (CGraphNodeStructure::Of(this).IsAdditive(this)) {
    return CAnimFragNodeAdd::New(graph.SolveMem(), below, blend, influence);
  }
  return CAnimFragNodeReplace::New(graph.SolveMem(), below, blend, influence);
}

CAnimFragNode* CGraphBlendTransition::SetupEvent(CEventData& events, CAnimFragNode* node) {
  return mTo->SetupEvent(events, node);
}

bool CGraphBlendTransition::Advance(CChar& chr, float dt, CGraphNodePath& path) {
  path.Push(this);
  if (mTransition->HasFlag(CAnimTransBlend::kF_AdvanceFrom)) {
    path.EnterFading();
    mFrom->Advance(chr, dt, path);
    path.LeaveFading();
  }
  if (mTransition->HasFlag(CAnimTransBlend::kF_AdvanceTo)) {
    mTo->Advance(chr, dt, path);
  }
  mTime = CTimeMath::Round(CMath::FastMin(mTime + mRate * dt, mTransition->GetDuration()));
  if (mTime >= mTransition->GetDuration() - CTimeMath::skNativePrecisionIntInv32) {
    mTime = mTransition->GetDuration();
    chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
  }
  mBlend = mTime / mTransition->GetDuration();
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_Apply);
  path.Pop();
  return true;
}

CGraphNode* CGraphBlendTransition::Simplify(CChar& chr, CGraphNode* previous, bool& remove) {
  bool removeTo = false;
  {
    const TRef node = mTo->Simplify(chr, nullptr, removeTo);
    if (node.get() != nullptr) {
      mTo = node;
      chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
    }
  }
  bool done = __builtin_fabsf(mTime - mTransition->GetDuration()) < 2.f * CTimeMath::skNativePrecisionIntInv32;
  if (!done) {
    bool removeFrom = false;
    const TRef node = mFrom->Simplify(chr, nullptr, removeFrom);
    if (node.get() != nullptr) {
      mFrom = node;
      chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
    } else {
      done = removeFrom;
    }
  }
  if (done) {
    remove = true;
    return mTo.get();
  }
  return nullptr;
}

bool CGraphBlendTransition::ReachedAnimEnd(CChar& chr, CGraphNodePath& path) {
  const int idx = path.Find(this);
  if (path.GetNode(idx + 1) == mFrom.get()) {
    return false;
  }
  return path.GetNode(idx - 1)->ReachedAnimEnd(chr, path);
}

bool CGraphBlendTransition::IsAnimOver(const CChar& chr, int animId, float time) const {
  return mTo->IsAnimOver(chr, animId, time);
}

CGraphNode* CGraphBlendTransition::FadeIn(CChar& chr, CGraphFade* fade) {
  if (const CGraphAnim* anim = mTo->FindRightMostAnim(true)) {
    const CAnimTransFade* const parms = anim->GetAnim()->GetFade();
    if (parms != nullptr && !(parms->GetFadeIn() <= 0.f)) {
      if (fade == nullptr) {
        return CGraphFade::New(CGraphFade::kFM_In, parms->GetFadeIn(), this);
      }
      fade->AttachFade(CGraphFade::kFM_In, parms->GetFadeIn(), this);
      return fade;
    }
  }
  return this;
}

CGraphNode* CGraphBlendTransition::FadeOut(CChar& chr) {
  if (const CGraphAnim* anim = mTo->FindRightMostAnim(true)) {
    const CAnimTransFade* const parms = anim->GetAnim()->GetFade();
    if (parms != nullptr && !(parms->GetFadeOut() <= 0.f)) {
      return CGraphFade::New(CGraphFade::kFM_Out, parms->GetFadeOut(), this);
    }
  }
  return this;
}

bool CGraphBlendTransition::IsAtEnd() const { return mTo->IsAtEnd(); }

bool CGraphBlendTransition::UpdateParams(const CChar& chr) {
  const bool from = mFrom->UpdateParams(chr);
  const bool to = mTo->UpdateParams(chr);
  return from && to;
}

CGraphNodePath* CGraphBlendTransition::GetAnimPath(int animId, CGraphNodePath& path) const {
  if (CGraphNodePath* found = mFrom->GetAnimPath(animId, path)) {
    return found;
  }
  return mTo->GetAnimPath(animId, path);
}

void CGraphBlendTransition::SetActiveAnchor(CChar& chr, uint anchor) {
  mFrom->SetActiveAnchor(chr, anchor);
  mTo->SetActiveAnchor(chr, anchor);
}
