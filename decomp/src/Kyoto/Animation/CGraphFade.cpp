#include "Kyoto/Animation/CGraphFade.hpp"

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimFragNode.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Math/CMath.hpp"

CGraphFade::CGraphFade(EFadeMode mode, float duration, CGraphNode* child)
: CGraphNode(NAnim::kGNT_Fade, kGNS_Child)
, mChild(child)
, mBlend(0.f)
, mTime(0.f)
, mDuration(CTimeMath::Round(duration))
, mMode(mode) {
  if (mode == kFM_Out) {
    mBlend = 1.f;
  }
}

CGraphFade::~CGraphFade() {}

CGraphFade* CGraphFade::New(EFadeMode mode, float duration, CGraphNode* child) {
  return new CGraphFade(mode, duration, child);
}

CGraphFade* CGraphFade::NewFadeOut(float duration, CGraphNode* child) {
  return new CGraphFade(kFM_Out, duration, child);
}

CTime32 CGraphFade::GetAdvanceTime(const CChar& chr, const CTime32& time) const {
  const float left = GetTimeLeft();
  CTime32 result(time.IsInfinite() ? left : CMath::FastMin(left, time.GetTime()));
  result = mChild->GetAdvanceTime(chr, result);
  if (!result.IsValid()) {
    return CTime32::sInvalid;
  }
  result.SetTime(CTimeMath::Round(result.GetTime()));
  if (result.GetTime() <= 0.f) {
    return CTime32::sInvalid;
  }
  return result;
}

bool CGraphFade::Advance(CChar& chr, float dt, CGraphNodePath& path) {
  path.Push(this);
  mChild->Advance(chr, dt, path);
  mTime = CTimeMath::Round(CMath::FastMin(mTime + dt, mDuration));
  const float done = mTime / mDuration;
  mBlend = CMath::Clamp(0.f, mMode == kFM_Out ? 1.f - done : done, 1.f);
  if (mTime >= mDuration) {
    chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
  }
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_Apply);
  path.Pop();
  return true;
}

bool CGraphFade::ReachedAnimEnd(CChar& chr, CGraphNodePath& path) { return false; }

bool CGraphFade::IsAnimOver(const CChar& chr, int animId, float time) const {
  return mChild->IsAnimOver(chr, animId, time);
}

bool CGraphFade::IsAtEnd() const { return mChild->IsAtEnd(); }

bool CGraphFade::SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) {
  return mChild->SetLooping(flags, mask);
}

inline void CGraphFade::TurnAround(EFadeMode mode) {
  mTime = CMath::Clamp(0.f, GetTimeLeft(), mDuration);
  mMode = mode;
}

bool CGraphFade::ReverseFadeOut() {
  if (mMode == kFM_Out) {
    TurnAround(kFM_In);
  }
  return true;
}

CGraphNode::TRef CGraphFade::Pop() {
  TRef child = mChild;
  mChild = nullptr;
  return child;
}

void CGraphFade::AttachFade(EFadeMode mode, float duration, CGraphNode* child) {
  mChild.assign(child);
  const float done = mode == kFM_Out ? 1.f - mBlend : mBlend;
  mTime = CMath::Clamp(0.f, done * duration, duration);
  mMode = mode;
  mDuration = duration;
}

void CGraphFade::Solve() { mChild->Solve(); }

bool CGraphFade::UpdateParams(const CChar& chr) { return mChild->UpdateParams(chr); }

CGraphNodePath* CGraphFade::GetAnimPath(int animId, CGraphNodePath& path) const {
  CGraphNodePath* const found = mChild->GetAnimPath(animId, path);
  if (found != nullptr) {
    path.Push(this);
  }
  return found;
}

CGraphNode* CGraphFade::Simplify(CChar& chr, CGraphNode* previous, bool& remove) {
  {
    bool removeChild = false;
    const TRef node = mChild->Simplify(chr, nullptr, removeChild);
    if (node.get() != nullptr) {
      mChild = node;
      chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
    }
  }
  if (__builtin_fabsf(mTime - mDuration) < 0.001f) {
    if (mMode == kFM_Out) {
      remove = true;
      return nullptr;
    }
    const CGraphAnim* const anim = mChild->FindRightMostAnim(true);
    if (anim->HasFlag(kF_FadeOutAtEnd)) {
      const CAnimTransFade* const fade = anim->GetAnim()->GetFade();
      if (fade != nullptr && fade->GetFadeOut() >= 0.f) {
        mMode = kFM_Out;
        mTime = 0.f;
        mDuration = fade->GetFadeOut();
        return nullptr;
      }
    }
    mChild->FindRightMostAnim(true)->ClearFlag(kF_FadeOutAtEnd);
    return mChild.get();
  }
  return nullptr;
}

CAnimFragNode* CGraphFade::SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) {
  return mChild->SetupSolve(graph, below,
                            CAnimFragBlendInfluence::New(graph.SolveMem(), this, GetBlendFactor, influence));
}

const float CGraphFade::GetBlendFactor(const CGraphNode* node) { return static_cast< const CGraphFade* >(node)->mBlend; }

CAnimFragNode* CGraphFade::SetupEvent(CEventData& events, CAnimFragNode* node) {
  return mChild->SetupEvent(events, node);
}

CAnimFragMove* CGraphFade::SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) { return nullptr; }

void CGraphFade::SetActiveAnchor(CChar& chr, uint anchor) { mChild->SetActiveAnchor(chr, anchor); }

CGraphNode* CGraphFade::FadeOut(CChar& chr) {
  if (mMode == kFM_In) {
    TurnAround(kFM_Out);
  }
  return this;
}
