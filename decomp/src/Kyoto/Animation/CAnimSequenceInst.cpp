#include "Kyoto/Animation/CAnimSequenceInst.hpp"

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimFragNode.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CAnimSequence.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CGraphNodePath.hpp"
#include "Kyoto/Math/CMath.hpp"

static const float kTimeEpsilon = 0.00001f;

const CAnimSequenceInst::FAnimId CAnimSequenceInst::sAnimIdFuncSet[2] = {SetupAnimId_Fixed, SetupAnimId_Random};
const CAnimSequenceInst::FInitMoment CAnimSequenceInst::sInitMomentFuncSet[3] = {nullptr, InitMoment_TransEnd,
                                                                                InitMoment_SeqEnd};
const CAnimSequenceInst::FSimplify CAnimSequenceInst::sSimplifyFuncSet[3] = {nullptr, TransEnd_Simplify,
                                                                            SeqEnd_Simplify};
const CAnimSequenceInst::FGetAdvanceTime CAnimSequenceInst::sGetAdvanceTimeFuncSet[3] = {
    nullptr, TransEnd_GetAdvanceTime, SeqEnd_GetAdvanceTime};
const CAnimSequenceInst::FAdvanceTime CAnimSequenceInst::sAdvanceTimeFuncSet[3] = {nullptr, TransEnd_AdvanceTime,
                                                                                  SeqEnd_AdvanceTime};

int CSeqRandomNode::GetAnimId(const CRandom16& random) const {
  float sum = 0.f;
  for (int i = 0; i < mCount - 1; ++i) {
    sum += GetWeight(i);
    if (random.GetFloat() < sum) {
      return GetAnim(i);
    }
  }
  return GetAnim(mCount - 1);
}

int CAnimSequenceInst::SetupAnimId_Fixed(const CRandom16& random, const CSeqMoment& moment) { return moment.GetAnim(); }

int CAnimSequenceInst::SetupAnimId_Random(const CRandom16& random, const CSeqMoment& moment) {
  return moment.GetData< CSeqRandomNode >()->GetAnimId(random);
}

inline const CAnimSequence* CAnimSequenceInst::GetSequence() const {
  return static_cast< const CAnimSequence* >(mAnim);
}

inline void CAnimSequenceInst::SetupNext(const CSeqMoment& moment) {
  mNextAnim = mInfo->GetAnimByIdx(GetAnimId(mRandom, moment));
  mNoTransition = moment.HasNoTransition();
  if (!mNoTransition) {
    mNextTransition =
        mInfo->GetTransition(mNextAnim->GetTransition()->FindTransLinkFrom(GetLastAnim())->GetTransition());
  } else {
    mNextTransition = nullptr;
  }
}

// How long before its end the one that plays makes room for the next one.
inline float CAnimSequenceInst::GetLeadTime() const {
  return mNextTransition != nullptr ? mNextTransition->GetTransitionLeadTime(GetLastAnim(), this) : 0.f;
}

inline bool CAnimSequenceInst::IsLastOver(const CChar& chr) const {
  const CGraphAnim* const last = GetLastAnim();
  return last->IsAnimOver(chr, -1, GetLeadTime());
}

void CAnimSequenceInst::InitMoment_TransEnd(CAnimSequenceInst& inst, const CSeqMoment& moment) {
  inst.SetupNext(moment);
}

void CAnimSequenceInst::InitMoment_SeqEnd(CAnimSequenceInst& inst, const CSeqMoment& moment) {
  if (inst.mLoopFlags != 0) {
    inst.SetupNext(*moment.GetFirst());
  } else {
    inst.mNextAnim = nullptr;
    inst.mNextTransition = nullptr;
  }
}

CGraphNode* CAnimSequenceInst::TransEnd_Simplify(CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment) {
  if (inst.IsLastOver(chr)) {
    const CSeqMoment* const next = inst.mMoment + 1;
    const bool replace = next->GetType() == kSMT_SeqEnd ? inst.GetSequence()->EndsWithLast() : false;
    inst.PlayAnim(chr, &inst);
    inst.mRandom.Next();
    inst.mMoment = next;
    sInitMomentFuncSet[next->GetType()](inst, *next);
    if (replace) {
      if (inst.mLoopFlags != 0) {
        inst.mCurrent->SetLooping(CAnimValues::ELoopFlags(inst.mLoopFlags), CAnimValues::ELoopFlags(inst.mLoopFlags));
      }
      return inst.mCurrent.get();
    }
  }
  return nullptr;
}

CGraphNode* CAnimSequenceInst::SeqEnd_Simplify(CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment) {
  if (inst.mLoopFlags != 0 && inst.IsLastOver(chr)) {
    inst.mFirstRandom = inst.mRandom;
    inst.mPhaseTime = 0.f;
    inst.mHasDuration = false;
    inst.PlayAnim(chr, &inst);
    ++inst.mLoopCount;
    inst.mRandom.Next();
    inst.mMoment = inst.mMoment->GetFirst() + 1;
    sInitMomentFuncSet[inst.mMoment->GetType()](inst, *inst.mMoment);
  }
  return nullptr;
}

CTime32 CAnimSequenceInst::TransEnd_GetAdvanceTime(const CAnimSequenceInst& inst, const CChar& chr,
                                                   const CSeqMoment& moment, const CTime32& time) {
  CTime32 result = inst.mCurrent->GetAdvanceTime(chr, time);
  if (result.IsValid()) {
    const CGraphAnim* const last = inst.GetLastAnim();
    const float lead = inst.GetLeadTime();
    if (time.GetType() == kTT_Time) {
      result.Limit(time.GetTime());
    }
    last->GetAdvanceTimeRemaining(chr, result, lead);
    if (last->IsAnimOver(chr, -1, lead)) {
      result.Limit(0.f);
    }
  }
  return result;
}

CTime32 CAnimSequenceInst::SeqEnd_GetAdvanceTime(const CAnimSequenceInst& inst, const CChar& chr,
                                                 const CSeqMoment& moment, const CTime32& time) {
  CTime32 result = inst.mCurrent->GetAdvanceTime(chr, time);
  if (result.IsValid() && inst.mLoopFlags != 0) {
    const CGraphAnim* const last = inst.GetLastAnim();
    const float lead = inst.GetLeadTime();
    last->GetAdvanceTimeRemaining(chr, result, lead);
    if (last->IsAnimOver(chr, -1, lead)) {
      result.Limit(0.f);
    }
  }
  return result;
}

bool CAnimSequenceInst::TransEnd_AdvanceTime(const CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment,
                                             float dt, CGraphNodePath& path) {
  inst.mCurrent->Advance(chr, dt, path);
  if (inst.IsLastOver(chr)) {
    chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
  }
  return true;
}

bool CAnimSequenceInst::SeqEnd_AdvanceTime(const CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment,
                                           float dt, CGraphNodePath& path) {
  inst.mCurrent->Advance(chr, dt, path);
  if (inst.mLoopFlags != 0 && inst.IsLastOver(chr)) {
    chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
  }
  return true;
}

CAnimSeqParms::CAnimSeqParms(CChar& chr, const CAnimSequence* sequence, const CAnimParms* parms)
: mChar(chr), mSequence(sequence), mInfo(chr.GetInfo()), mParms(parms) {}

CAnimSequenceInst* CAnimSeqParms::Init() {
  CAnimSequenceInst* const inst = new CAnimSequenceInst(*this);
  inst->Init(mChar);
  if (mParms->mTimeOffset != 0.f) {
    inst->SkipAdvanceTime(mChar, mParms->mTimeOffset);
  }
  return inst;
}

void CAnimSequenceInst::Init(CChar& chr) {
  mRandom = mFirstRandom;
  mPhaseTime = 0.f;
  mMoment = mFirstMoment;
  mCurrent = nullptr;
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
  mNextAnim = mInfo->GetAnim(GetAnimId(mRandom, *mMoment));
  mNoTransition = false;
  PlayAnim(chr, this);
  mRandom.Next();
  ++mMoment;
  sInitMomentFuncSet[mMoment->GetType()](*this, *mMoment);
}

bool CAnimSequenceInst::SkipAdvanceTime(CChar& chr, float time) {
  CGraphNodePath path(
      static_cast< const CGraphNode** >(__builtin_alloca(CGraphNodePath::sPathAllocDepth * sizeof(const CGraphNode*))),
      CGraphNodePath::sPathAllocDepth);
  path.SetSkipping(true);
  CCharPose* const pose = chr.Pose();
  const bool simplify = pose->HasUpdateFlags(CCharPose::kUF_Simplify);
  float left = CTimeMath::Round(mRate * time);
  while (left > 0.f) {
    if (pose->HasUpdateFlags(CCharPose::kUF_Simplify)) {
      pose->ClearUpdateFlags(CCharPose::kUF_Simplify);
      bool remove = false;
      Simplify(chr, nullptr, remove);
    }
    CTime32 step(left);
    step = GetAdvanceTime(chr, step);
    if (!step.IsValid()) {
      bool remove = false;
      Simplify(chr, nullptr, remove);
      step = GetAdvanceTime(chr, step);
      if (!step.IsValid()) {
        if (simplify) {
          pose->ForceUpdateFlags(CCharPose::kUF_Simplify);
        }
        return false;
      }
    }
    Advance(chr, step.GetTime(), path);
    left = __builtin_fabsf(left - step.GetTime()) < kTimeEpsilon ? 0.f : left - step.GetTime();
    if (pose->HasUpdateFlags(CCharPose::kUF_Simplify)) {
      pose->ClearUpdateFlags(CCharPose::kUF_Simplify);
      bool remove = false;
      Simplify(chr, nullptr, remove);
    }
  }
  CGraphNodeStructure::Of(mCurrent.get()).SkipMovement(mCurrent.get());
  if (simplify) {
    pose->ForceUpdateFlags(CCharPose::kUF_Simplify);
  }
  return true;
}

CAnimSequenceInst::CAnimSequenceInst(CAnimSeqParms& parms)
: CGraphAnim(parms.mSequence, *parms.mParms, NAnim::kGNT_Sequence, kGNS_Sequence)
, mCurrent(nullptr)
, mMoment(parms.mSequence->GetMoments())
, mLastAnim(nullptr)
, mLoopFlags(parms.mParms->mLoop)
, mLoopCount(0)
, mNextAnim(nullptr)
, mNextTransition(nullptr)
, mRandom(parms.mParms->mRandomSeed)
, mInfo(parms.mInfo)
, mAnimId(mAnim->GetId())
, mRate(1.f)
, mTime(0.f)
, x7c_(parms.mSequence->GetX49())
, mNoTransition(false)
, mFirstMoment(mMoment)
, mFirstRandom(mRandom)
, mPhaseTime(0.f)
, mHasDuration(false) {
  if (parms.mParms->mHasRate) {
    mRate = parms.mParms->mRate;
  }
  if (GetSequence()->EndsWithLast()) {
    const CAnimTransTarget* const target = parms.mParms->mTransition;
    if (target != nullptr && target->GetAnim() != mAnim->GetId()) {
      mAnimId = target->GetAnim();
    }
  }
}

CAnimSequenceInst::~CAnimSequenceInst() {}

void CAnimSequenceInst::PlayAnim(CChar& chr, CGraphNode* node) {
  const CAnimTransTarget* const target = mNextAnim->GetTransition();
  CAnimParms parms(mNextAnim->GetId());
  parms.mAnimToPlay = mNextAnim;
  parms.mRoot = node;
  parms.mPrevious = mCurrent.get();
  parms.mNoTransition = mNoTransition;
  parms.mRandomSeed = mRandom.GetSeed();
  parms.mNoPhase = true;
  if (CGraphNode* const result = target->Transition(chr, parms)) {
    AddNode(chr, result);
  }
  mLastAnim.assign(parms.mResult);
}

bool CAnimSequenceInst::SetAnimRate(float rate) {
  mRate = rate;
  return true;
}

CTime32 CAnimSequenceInst::GetAdvanceTime(const CChar& chr, const CTime32& time) const {
  return sGetAdvanceTimeFuncSet[mMoment->GetType()](*this, chr, *mMoment, time);
}

bool CAnimSequenceInst::Advance(CChar& chr, float dt, CGraphNodePath& path) {
  path.Push(this);
  const float step = mRate * dt;
  mTime = CTimeMath::Round(mTime + step);
  mPhaseTime = CTimeMath::Round(step + mPhaseTime);
  const bool result = sAdvanceTimeFuncSet[mMoment->GetType()](*this, chr, *mMoment, step, path);
  path.Pop();
  return result;
}

bool CAnimSequenceInst::AddNode(CChar& chr, CGraphNode* node) {
  mCurrent.assign(node);
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
  return true;
}

bool CAnimSequenceInst::SkipAnimMovement() {
  return CGraphNodeStructure::Of(mCurrent.get()).SkipMovement(mCurrent.get());
}

bool CAnimSequenceInst::SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) {
  const uint previous = mLoopFlags;
  mLoopFlags = (previous & ~mask) | (flags & mask & 3);
  if (mMoment->GetType() == kSMT_SeqEnd && (previous != 0) != (mLoopFlags != 0)) {
    if (mLoopFlags != 0) {
      SetupNext(*mMoment->GetFirst());
    } else {
      mNextTransition = nullptr;
    }
  }
  return previous != 0;
}

bool CAnimSequenceInst::IsAnimOver(const CChar& chr, int animId, float time) const {
  if (animId != -1 && mAnimId != animId) {
    return true;
  }
  if (mMoment->GetType() == kSMT_SeqEnd && mLoopFlags == 0) {
    return mLastAnim->IsAnimOver(chr, GetLastAnim()->GetAnim()->GetId(), time);
  }
  return false;
}

bool CAnimSequenceInst::IsAtEnd() const {
  if (mMoment->GetType() == kSMT_SeqEnd && mLoopFlags == 0) {
    return mLastAnim->IsAtEnd();
  }
  return false;
}

// The animation that one of the moments plays, null if there is none.
static inline const CAnim* FindAnim(const CCharInfo& info, const CSeqMoment& moment, const CRandom16& random) {
  switch (moment.GetAnimIdType()) {
  case CSeqMoment::kAI_Fixed:
    return info.GetAnimByIdx(moment.GetAnim());
  case CSeqMoment::kAI_Random:
    return info.GetAnimByIdx(moment.GetData< CSeqRandomNode >()->GetAnimId(random));
  }
  return nullptr;
}

rstl::optional_object< float > CAnimSequenceInst::AccumulateSegmentTimeRemaining(const CChar& chr,
                                                                                 const CSeqMoment* moment,
                                                                                 const CRandom16& random) const {
  CRandom16 next = random;
  float result = 0.f;
  for (; moment->GetType() != kSMT_SeqEnd; ++moment) {
    const CAnim* const anim = FindAnim(*mInfo, *moment, next);
    if (anim == nullptr) {
      return rstl::optional_object< float >();
    }
    result += anim->GetNativeDuration(chr);
    next.Next();
  }
  return result;
}

rstl::optional_object< float > CAnimSequenceInst::GetTimeRemaining(const CChar& chr, bool cycles) const {
  const rstl::optional_object< float > last = GetLastAnim()->GetTimeRemaining(chr, cycles);
  if (last.valid()) {
    const rstl::optional_object< float > rest = AccumulateSegmentTimeRemaining(chr, mMoment, mRandom);
    if (rest.valid()) {
      return (*last + *rest) / mRate;
    }
  }
  return rstl::optional_object< float >();
}

bool CAnimSequenceInst::GetAdvanceTimeRemaining(const CChar& chr, CTime32& time, float lead) const {
  const CTime32 step = mCurrent->GetAdvanceTime(chr, time);
  if (step.GetType() == kTT_Time) {
    time.Limit(step.GetTime());
  }
  time.SetTime(time.GetTime() / mRate);
  return false;
}

// How long the sequence takes with what comes up this time.
inline bool CAnimSequenceInst::FindDuration(const CChar& chr) const {
  if (!mHasDuration) {
    const rstl::optional_object< float > duration =
        AccumulateSegmentTimeRemaining(chr, mFirstMoment, mFirstRandom);
    mHasDuration = duration.valid();
    mDuration = *duration; // copied even if there is none
    return mHasDuration;
  }
  return true;
}

void CAnimSequenceInst::SetPhase(CChar& chr, double phase) {
  if (!FindDuration(chr)) {
    return;
  }
  const float time = CTimeMath::Round(static_cast< float >(mDuration * phase));
  if (__builtin_fabsf(time - mPhaseTime) < kTimeEpsilon) {
    return;
  }
  if (time - mPhaseTime < 0.f) {
    Init(chr);
    SkipAdvanceTime(chr, time);
  } else {
    SkipAdvanceTime(chr, time - mPhaseTime);
  }
}

float CAnimSequenceInst::GetPhase(const CChar& chr, bool cycles) const {
  if (!FindDuration(chr)) {
    return 0.f;
  }
  return CMath::Clamp(0.f, mPhaseTime / mDuration, 1.f);
}

CGraphNode* CAnimSequenceInst::Simplify(CChar& chr, CGraphNode* previous, bool& remove) {
  bool removeChild = false;
  if (CGraphNode* const node = mCurrent->Simplify(chr, nullptr, removeChild)) {
    mCurrent.assign(node);
    chr.Pose()->SetUpdateFlags(CCharPose::kUF_NewNodes);
  }
  return sSimplifyFuncSet[mMoment->GetType()](*this, chr, *mMoment);
}

bool CAnimSequenceInst::ReachedAnimEnd(CChar& chr, CGraphNodePath& path) {
  if (mMoment->GetType() == kSMT_SeqEnd) {
    if (mLoopFlags != 0) {
      chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
    } else if (mLastAnim->IsAnimOver(chr, -1, 0.f)) {
      return path.GetNode(path.Find(this) - 1)->ReachedAnimEnd(chr, path);
    }
  }
  return false;
}

void CAnimSequenceInst::Solve() { mCurrent->Solve(); }

static const float GetBlendFactor(const CGraphNode* node) {
  return static_cast< const CGraphAnim* >(node)->GetAnimBlend();
}

CAnimFragNode* CAnimSequenceInst::SetupSolve(CAnimGraph& graph, CAnimFragNode* below,
                                             CAnimFragBlendInfluence* influence) {
  if (mBlend != 1.f) {
    influence = CAnimFragBlendInfluence::New(graph.SolveMem(), this, GetBlendFactor, influence);
  }
  return mCurrent->SetupSolve(graph, below, influence);
}

CAnimFragNode* CAnimSequenceInst::SetupEvent(CEventData& events, CAnimFragNode* node) {
  return mCurrent->SetupEvent(events, node);
}

CAnimFragMove* CAnimSequenceInst::SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) {
  return mCurrent->SetupMove(graph, parts, below);
}

void CAnimSequenceInst::SetActiveAnchor(CChar& chr, uint anchor) { mCurrent->SetActiveAnchor(chr, anchor); }

CTime32 CAnimSequenceInst::FindTimeOfUserEvent_Deprecated(const CChar& chr, uint event) const {
  const CGraphAnim* const last = GetLastAnim();
  const CTime32 now = CGraphAnim::FindTimeOfUserEvent_Deprecated(chr, last, event);
  if (now.IsValid()) {
    return now;
  }
  const rstl::optional_object< float > remaining = last->GetTimeRemaining(chr, false);
  if (remaining.valid()) {
    float time = *remaining;
    CRandom16 random = mRandom;
    for (const CSeqMoment* moment = mMoment; moment->GetType() != kSMT_SeqEnd; ++moment) {
      const CAnim* const anim = FindAnim(*mInfo, *moment, random);
      if (anim == nullptr) {
        break;
      }
      const CTime32 found = CAnim::FindUserEvent_Deprecated(chr, anim, event);
      if (found.GetType() == kTT_Infinite) {
        return found;
      }
      if (found.GetType() == kTT_Time) {
        return CTime32(time + found.GetTime());
      }
      time += anim->GetNativeDuration(chr);
      random.Next();
    }
  }
  return CTime32::sInvalid;
}

int CAnimSequenceInst::GetLoopCount() const { return mLoopCount; }

int CAnimSequenceInst::GetLooping() const { return mLoopFlags; }
