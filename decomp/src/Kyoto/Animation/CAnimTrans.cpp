#include "Kyoto/Animation/CAnimTrans.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CAnimSequenceInst.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CGraphBlendTransition.hpp"
#include "Kyoto/Animation/CGraphFade.hpp"
#include "Kyoto/Animation/CGraphMetaTransition.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/new.hpp"

CAnimTrans::CAnimTrans(NAnim::ETransitionType type) : mType(type) {}

CAnimTrans::~CAnimTrans() {}

CAnimTrans* CAnimTrans::Load(CDataStream& in) {
  switch (in.ReadUInt8()) {
  case NAnim::kTT_Snap:
    return CAnimTransSnap::Load(in);
  case NAnim::kTT_Blend:
    return CAnimTransBlend::Load(in);
  case NAnim::kTT_Tween:
    return CAnimTransTween::Load(in);
  case NAnim::kTT_MetaSequence:
    return CAnimTransMetaSeq::Load(in);
  }
  return nullptr;
}

CAnimTransSnap* CAnimTransSnap::Load(CDataStream& in) { return NEW CAnimTransSnap(); }

CAnimTransTween* CAnimTransTween::Load(CDataStream& in) {
  const float duration = in.ReadReal32();
  return NEW CAnimTransTween(duration);
}

CAnimTransBlend* CAnimTransBlend::Load(CDataStream& in) {
  const uint flags = in.ReadUint32();
  const float duration = in.ReadReal32();
  return NEW CAnimTransBlend(flags, duration);
}

CAnimTransMetaSeq* CAnimTransMetaSeq::Load(CDataStream& in) {
  CAnimTransMetaSeq* const transition = New(in.ReadInt32());
  transition->ReadIntoMemory(in);
  return transition;
}

CAnimTransSnap::CAnimTransSnap() : CAnimTrans(NAnim::kTT_Snap) {}

// Starts the new animation as far in as the old one was.
static inline void ApplyPhase(const CChar& chr, const CAnimParms& parms) {
  if (parms.mPhase != 0.f) {
    const float duration = parms.mAnimToPlay->GetNativeDuration(chr);
    if (duration > 0.f) {
      parms.mTimeOffset = duration * parms.mPhase;
    }
  }
}

CGraphNode* CAnimTransSnap::Transition(CChar& chr, const CAnimParms& parms) const {
  ApplyPhase(chr, parms);
  parms.mResult = parms.mAnimToPlay->Play(chr, parms);
  return parms.mResult;
}

CGraphNode* CAnimTransBlend::Transition(CChar& chr, const CAnimParms& parms) const {
  ApplyPhase(chr, parms);
  CGraphNode* const result = parms.mAnimToPlay->Play(chr, parms);
  parms.mResult = result;
  if (parms.mPreviousAnim == nullptr) {
    return result;
  }
  return CGraphBlendTransition::New(chr, this, parms, result);
}

float CAnimTransBlend::GetTransitionLeadTime(const CGraphAnim* from, const CAnimSequenceInst* sequence) const {
  if (!sequence->HasNoLeadTime() && HasFlag(kF_AdvanceFrom)) {
    if (from == nullptr || (!HasFlag(kF_LoopFrom) && (from->GetLooping() & 3) == 0)) {
      return mDuration;
    }
  }
  return 0.f;
}

CGraphNode* CAnimTransTween::Transition(CChar& chr, const CAnimParms& parms) const {
  return parms.mAnimToPlay->Play(chr, parms);
}

CAnimTransMetaSeq::CAnimTransMetaSeq(int count) : CAnimTrans(NAnim::kTT_MetaSequence), mCount(count) {}

CAnimTransMetaSeq* CAnimTransMetaSeq::New(int count) {
  return ::new (CMemory::Alloc(int(count * (2 * sizeof(int)) + 0x10), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA",
                               "uint8")) CAnimTransMetaSeq(count);
}

void CAnimTransMetaSeq::ReadIntoMemory(CDataStream& in) {
  in.Read(mAnims, mCount * sizeof(int));
  in.Read(mAnims + mCount, mCount * sizeof(int));
}

CGraphNode* CAnimTransMetaSeq::Transition(CChar& chr, const CAnimParms& parms) const {
  for (int i = 0; i < mCount; ++i) {
    if (parms.mTransition->GetAnim() == mAnims[i]) {
      parms.mAnimToPlay = chr.GetInfo()->GetAnimByIdx(mAnims[mCount + i]);
      return parms.mAnimToPlay->Transition(chr, parms);
    }
  }
  parms.mResult = parms.mAnimToPlay->Play(chr, parms);
  return parms.mResult;
}

CAnimTransMeta::CAnimTransMeta(int anim) : CAnimTrans(NAnim::kTT_Meta), mAnim(anim) {}

CAnimTransMeta* CAnimTransMeta::Load(CDataStream& in) {
  const int anim = in.ReadInt32();
  return NEW CAnimTransMeta(anim);
}

CGraphNode* CAnimTransMeta::Transition(CChar& chr, const CAnimParms& parms) const {
  parms.mResult = CGraphMetaTransition::New(chr, this, parms);
  return parms.mResult;
}

CAnimTransLink::CAnimTransLink(CDataStream& in)
: mFrom(in.ReadInt16()), mTransition(in.ReadInt16()), mFlags(in.ReadInt16()), mPhaseTime(in.ReadInt16()) {
  x6_15_ = in.ReadBool();
}

CAnimTransTarget::CAnimTransTarget(int anim, short linkCount, bool x6_1, CAnimTransLink* links, bool mostSignificant)
: mAnim(anim), mLinkCount(linkCount), mMostSignificant(mostSignificant), x6_1_(x6_1), mLinks(links) {}

CAnimTransTarget::CAnimTransTarget(CDataStream& in) : mAnim(in.ReadInt32()), mLinkCount(in.ReadInt16()) {
  mMostSignificant = in.ReadBool();
  x6_1_ = in.ReadBool();
  mLinks = nullptr;
  mLinks = static_cast< CAnimTransLink* >(CMemory::Alloc(int(mLinkCount * sizeof(CAnimTransLink)), IAllocator::kHI_None,
                                                        IAllocator::kSC_Default, 8, "NA", "CAnimTransLink"));
  for (int i = 0; i < mLinkCount; ++i) {
    ::new (&mLinks[i]) CAnimTransLink(in);
  }
}

CAnimTransTarget::~CAnimTransTarget() {
  if (CAnimTransLink* links = mLinks) {
    mLinks = nullptr;
    CMemory::Free(links);
  }
}

const CAnimTransLink* CAnimTransTarget::FindTransLinkFrom(const CGraphAnim* from) const {
  if (from != nullptr) {
    for (int i = 0; i < mLinkCount - 1; ++i) {
      if (from->GetAnim()->GetId() == mLinks[i].GetFrom()) {
        return &mLinks[i];
      }
    }
  }
  return GetDefaultLink();
}

bool CAnimParms::SetupPhaseTransition(const CChar& chr, const CAnimTransLink& link) const {
  if (mPreviousAnim == nullptr || mTimeOffset != 0.f || link.GetPhaseTime() < 0) {
    return false;
  }
  const float time = chr.GetInfo()->GetPhaseTime(link.GetPhaseTime());
  const float phase = mPreviousAnim->GetPhase(chr, false);
  if (phase == 0.f || phase == 1.f) {
    return false;
  }
  mPhaseTime = time;
  mPhase = phase;
  return true;
}

CGraphNode* CAnimTransTarget::Transition(CChar& chr, const CAnimParms& parms) const {
  if (parms.mNoTransition) {
    parms.mResult = parms.mAnimToPlay->Play(chr, parms);
    return parms.mResult;
  }
  parms.mTransition = this;
  InitPrevAnim(parms);
  const CAnimTransLink* const link = FindTransLinkFrom(parms.mPreviousAnim);
  parms.mTransitionFlags = link->GetFlags();
  const CAnimTrans* const transition = chr.GetInfo()->GetTransition(link->GetTransition());
  if (link->HasPhaseTime() && !parms.mNoPhase) {
    parms.SetupPhaseTransition(chr, *link);
  }
  return transition->Transition(chr, parms);
}

inline CGraphAnim* CAnimTransTarget::FindPrevAnim(const CGraphNode* root) const {
  const CGraphNodeStructure& structure = CGraphNodeStructure::Of(root);
  CGraphAnim* anim = mMostSignificant ? structure.FindMostSignificantAnim(root, nullptr) : structure.FindRightMostAnim(root, true);
  // A sequence without a link of its own: what it plays now.
  if (anim != nullptr && anim->GetType() == NAnim::kGNT_Sequence && FindTransLinkFrom(anim) == GetDefaultLink()) {
    anim = anim->FindRightMostAnim(false);
  }
  return anim;
}

void CAnimTransTarget::InitPrevAnim(const CAnimParms& parms) const {
  if (parms.mRoot != nullptr) {
    parms.mPreviousAnim = FindPrevAnim(parms.mRoot);
  }
}

CAnimFadeTarget::CAnimFadeTarget(CDataStream& in) : mAnim(in.ReadInt16()), mFade(in.ReadInt16()), x4_(in.ReadInt16()) {}

CAnimTransFade::CAnimTransFade(CDataStream& in)
: mFadeIn(in.ReadReal32()), mFadeOut(in.ReadReal32()), mContinue(in.ReadInt32()) {}

void CAnimTransFade::PutTo(COutputStream& out) const {
  out.WriteReal32(mFadeIn);
  out.WriteReal32(mFadeOut);
  out.WriteInt32(mContinue);
}

bool CAnimTransFade::TransitionPrior(CChar& chr, const CAnimParms& parms) const {
  CGraphNode* const root = parms.mRoot;
  const int count = root->GetStructureCount();
  if (count > 0) {
    CGraphNode** const nodes = static_cast< CGraphNode** >(__builtin_alloca(count * sizeof(CGraphNode*)));
    if (root->ReversedStructure(count, nodes)) {
      const int animId = parms.mAnimToPlay->GetId();
      CGraphNodePath path(static_cast< const CGraphNode** >(
                              __builtin_alloca(CGraphNodePath::sPathAllocDepth * sizeof(const CGraphNode*))),
                          CGraphNodePath::sPathAllocDepth);
      for (int i = 0; i < count; ++i) {
        if (const CGraphNodePath* found = nodes[i]->GetAnimPath(animId, path)) {
          CGraphAnim* const anim = found->GetDepth() != 0 ? static_cast< CGraphAnim* >(found->GetNode(0)) : nullptr;
          return anim->ContinuePlayback(chr, *found, parms);
        }
      }
    }
  }
  return false;
}

CGraphNode* CAnimTransFade::Transition(CChar& chr, const CAnimParms& parms) const {
  if (mContinue != 0 && parms.mRoot != nullptr && TransitionPrior(chr, parms)) {
    return nullptr;
  }
  CGraphNode* const result = parms.mAnimToPlay->Play(chr, parms);
  parms.mResult = result;
  if (!parms.mNoFade && mFadeIn > 0.f) {
    return CGraphFade::New(CGraphFade::kFM_In, mFadeIn, result);
  }
  return result;
}
