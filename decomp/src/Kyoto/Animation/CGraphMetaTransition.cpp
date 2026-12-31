#include "Kyoto/Animation/CGraphMetaTransition.hpp"

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Math/CMath.hpp"

CGraphMetaTransition::CGraphMetaTransition(const CAnimTransMeta* transition, CGraphNode* child, const CAnim* next)
: CGraphNode(NAnim::kGNT_MetaTransition, kGNS_Child)
, mChild(child)
, mTransition(transition)
, mNext(next)
, mLoopFlags(0)
, x3c_(0)
, mDone(false) {}

CGraphMetaTransition::~CGraphMetaTransition() {}

CGraphMetaTransition* CGraphMetaTransition::New(CChar& chr, const CAnimTransMeta* transition, const CAnimParms& parms) {
  const CAnim* const next = parms.mAnimToPlay;
  parms.mAnimToPlay = chr.GetInfo()->GetAnimByIdx(transition->GetAnim());
  CGraphNode* const child = parms.mAnimToPlay->Transition(chr, parms);
  return new CGraphMetaTransition(transition, child, next);
}

CGraphNode* CGraphMetaTransition::Simplify(CChar& chr, CGraphNode* previous, bool& remove) {
  bool removeChild = false;
  if (CGraphNode* node = mChild->Simplify(chr, nullptr, removeChild)) {
    mChild.assign(node);
    removeChild = true;
    chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
  }
  remove = removeChild;
  if (!mDone) {
    return nullptr;
  }
  CGraphNode* const result = mNext->Transition(chr, CAnimParms(mNext->GetId()));
  remove = true;
  return result;
}

CTime32 CGraphMetaTransition::GetAdvanceTime(const CChar& chr, const CTime32& time) const {
  const CTime32 result = mChild->GetAdvanceTime(chr, time);
  if (result.IsValid()) {
    const CGraphAnim* const anim = mChild->FindRightMostAnim(true);
    if (anim->GetLoopCount() <= 0) {
      float left = CTimeMath::Round(*anim->GetTimeRemaining(chr, true));
      if (result.GetType() == kTT_Time) {
        left = CMath::FastMin(left, result.GetTime());
      }
      if (left != 0.f) {
        return CTime32(result.GetType(), left);
      }
    }
  }
  return CTime32::sInvalid;
}

bool CGraphMetaTransition::Advance(CChar& chr, float dt, CGraphNodePath& path) {
  path.Push(this);
  mChild->Advance(chr, dt, path);
  const CGraphAnim* const anim = mChild->FindRightMostAnim(true);
  bool done = true;
  if (anim->GetLoopCount() <= 0) {
    const rstl::optional_object< float > left = anim->GetTimeRemaining(chr, true);
    done = !left.valid() || CTimeMath::Round(*left) == 0.f;
  }
  if (done) {
    mDone = true;
    chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
  }
  path.Pop();
  return true;
}

bool CGraphMetaTransition::IsAnimOver(const CChar& chr, int animId, float time) const { return mNext->GetId() != animId; }

bool CGraphMetaTransition::IsAtEnd() const { return false; }

bool CGraphMetaTransition::SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) {
  mLoopFlags = (mLoopFlags & ~mask) | (flags & mask & 3);
  return true;
}

CAnimFragNode* CGraphMetaTransition::SetupSolve(CAnimGraph& graph, CAnimFragNode* below,
                                                CAnimFragBlendInfluence* influence) {
  return mChild->SetupSolve(graph, below, influence);
}

CAnimFragMove* CGraphMetaTransition::SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) {
  return mChild->SetupMove(graph, parts, below);
}

CGraphNodePath* CGraphMetaTransition::GetAnimPath(int animId, CGraphNodePath& path) const {
  return mChild->GetAnimPath(animId, path);
}

void CGraphMetaTransition::SetActiveAnchor(CChar& chr, uint anchor) { mChild->SetActiveAnchor(chr, anchor); }
