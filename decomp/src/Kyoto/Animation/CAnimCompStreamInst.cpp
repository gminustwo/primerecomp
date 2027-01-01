#include "Kyoto/Animation/CAnimCompStreamInst.hpp"

#include "Kyoto/Animation/CAnimCompStream.hpp"
#include "Kyoto/Animation/CAnimCompStreamObj.hpp"
#include "Kyoto/Animation/CAnimFragMove.hpp"
#include "Kyoto/Animation/CAnimFragNode.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CEventData.hpp"
#include "Kyoto/Animation/CEventStream.hpp"
#include "Kyoto/Animation/CGraphNodePath.hpp"
#include "Kyoto/Math/CMath.hpp"

CGraphNode* CAnimCompStreamParms::CreateInstance(CChar& chr, const CAnimParms& parms, const CAnimCompStream* anim) {
  CAnimCompStreamParms own;
  own.mAnim = anim;
  own.mParms = &parms;
  own.mObject = CAnimCompStreamObj::New(chr, anim, false);
  size_t size = sizeof(CAnimCompStreamInst);
  if (anim->GetEventStream() != nullptr) {
    size += sizeof(CEventStreamInst);
  }
  return ::new (CMemoryPooled::AllocPooled(size, true, (IAllocator::ECategory)8, nullptr)) CAnimCompStreamInst(own);
}

CAnimCompStreamInst::CAnimCompStreamInst(CAnimCompStreamParms& parms)
: CGraphAnim(parms.mAnim, *parms.mParms, NAnim::kGNT_Stream, kGNS_Anim)
, mTime(parms.mAnim->GetRate(), static_cast< float >(parms.mAnim->GetFrameCount() - 1), parms.mParms->mLoop)
, mLoopFlags(parms.mParms->mLoop)
, mObject(parms.mObject)
, mEvents(nullptr) {
  if (const CEventStream* const events = mObject->GetAnim()->GetEventStream()) {
    mEvents = ::new (this + 1) CEventStreamInst(events);
  }
  if (parms.mParms->mHasRate) {
    *mTime.Rate() = parms.mParms->mRate * mTime.GetRate();
  }
  const float offset = parms.mParms->mTimeOffset;
  if (offset != 0.f) {
    mTime.Advance(CMath::Clamp(0.f, offset, mTime.GetDuration() / mTime.GetRate()));
    SkipTo();
  }
}

inline void CAnimCompStreamInst::SkipTo() {
  mObject->SkipMovement(mTime.GetTime(), mTime.GetLoopCount());
  if (mEvents != nullptr) {
    mEvents->SkipTo(mTime.GetTime(), mTime.GetLoopCount());
  }
}

CAnimCompStreamInst::~CAnimCompStreamInst() {
  if (mEvents != nullptr) {
    mEvents = nullptr;
  }
  if (CAnimCompStreamObj* const object = mObject) {
    mObject = nullptr;
    delete object;
  }
}

CTime32 CAnimCompStreamInst::GetAdvanceTime(const CChar& chr, const CTime32& time) const {
  if (!mTime.GetLooping()) {
    const float left = mTime.GetDuration() - mTime.GetTime();
    const float remaining = left / mTime.GetRate();
    if (CTimeMath::Round(remaining) <= 0.f) {
      return CTime32::Shorter(time, CTime32::sInfinite);
    }
    if (!time.IsInfinite() && mTime.GetRate() * time.GetTime() < left) {
      return time;
    }
    return CTime32(remaining);
  }
  return CTime32::Shorter(time, CTime32::sInfinite);
}

bool CAnimCompStreamInst::Advance(CChar& chr, float dt, CGraphNodePath& path) {
  mTime.Advance(dt);
  if (mLoopFlags == 0 && !HasFlag(kF_FadeOutAtEnd) && mTime.GetTime() == mTime.GetDuration()) {
    SetFlag(kF_FadeOutAtEnd);
    CGraphNode* const parent = path.GetDepth() != 0 ? path.GetNode(path.GetDepth() - 1) : nullptr;
    path.Push(this);
    parent->ReachedAnimEnd(chr, path);
    chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
    path.Pop();
  }
  mObject->Advance(chr, mTime.GetTime(), mTime.GetLoopCount());
  if (path.IsSkipping()) {
    mObject->SkipMovement(mTime.GetTime(), mTime.GetLoopCount());
  }
  if (mEvents != nullptr) {
    mEvents->Update(mTime.GetTime(), mTime.GetLoopCount(), chr, this, path);
  }
  return true;
}

bool CAnimCompStreamInst::SkipAnimMovement() { return mObject->SkipMovement(mTime.GetTime(), mTime.GetLoopCount()); }

void CAnimCompStreamInst::Solve() { mObject->SolveAll(mTime.GetTime(), mTime.GetLoopCount()); }

CGraphNode* CAnimCompStreamInst::Simplify(CChar& chr, CGraphNode* previous, bool& remove) {
  Solve();
  return nullptr;
}

rstl::optional_object< float > CAnimCompStreamInst::GetTimeRemaining(const CChar& chr, bool cycles) const {
  float left = mTime.GetDuration();
  if (!mTime.GetLooping() || cycles) {
    left -= mTime.GetTime();
  }
  return left / mTime.GetRate();
}

bool CAnimCompStreamInst::SetAnimRate(float rate) {
  *mTime.Rate() = static_cast< const CAnimCompStream* >(mAnim)->GetRate() * rate;
  return true;
}

void CAnimCompStreamInst::SetPhase(CChar& chr, double phase) {
  *mTime.Time() = static_cast< float >(mTime.GetDuration() * phase);
  SkipTo();
}

float CAnimCompStreamInst::GetPhase(const CChar& chr, bool cycles) const {
  float phase = mTime.GetTime() / mTime.GetDuration();
  if (cycles) {
    phase += static_cast< float >(static_cast< uint >(mTime.GetLoopCount()));
  }
  return phase;
}

bool CAnimCompStreamInst::IsAtEnd() const { return !mTime.GetLooping() && mTime.GetTime() == mTime.GetDuration(); }

bool CAnimCompStreamInst::SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) {
  const bool previous = mTime.GetLooping();
  mLoopFlags = (mLoopFlags & ~mask) | (flags & mask & 3);
  *mTime.Looping() = mLoopFlags != 0;
  return previous;
}

static const float GetBlendFactor(const CGraphNode* node) {
  return static_cast< const CGraphAnim* >(node)->GetAnimBlend();
}

CAnimFragNode* CAnimCompStreamInst::SetupSolve(CAnimGraph& graph, CAnimFragNode* below,
                                               CAnimFragBlendInfluence* influence) {
  const uint frags = mObject->GetAnim()->GetFragBits();
  CAnimFragNodeData* const node = CAnimFragNodeData::New(graph.SolveMem(), this, frags, mObject->ResultData());
  if (below == nullptr) {
    return node;
  }
  influence = CAnimFragBlendInfluence::New(graph.SolveMem(), this, GetBlendFactor, influence);
  if (mAnim->IsAdditive()) {
    return CAnimFragNodeAdd::New(graph.SolveMem(), below, node, influence);
  }
  return CAnimFragNodeReplace::New(graph.SolveMem(), below, node, influence);
}

CAnimFragNode* CAnimCompStreamInst::SetupEvent(CEventData& events, CAnimFragNode* node) {
  const uint frags = events.GetAnimStateFrags() & mObject->GetAnim()->GetFragBits();
  if (frags == 0) {
    return node;
  }
  CAnimFragNodeData* const own = CAnimFragNodeData::New(events.FragMem(), this, frags, mObject->ResultData());
  return node != nullptr ? static_cast< CAnimFragNode* >(CAnimFragNodeReplace::New(events.FragMem(), node, own, nullptr))
                         : own;
}

CAnimFragMove* CAnimCompStreamInst::SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) {
  if (CAnimMovementInst* const movement = mObject->GetMovementInst()) {
    const uchar has = movement->GetParts() & parts;
    if (has != 0) {
      return CAnimFragMoveData::New(graph, &movement->mMovement, has);
    }
  }
  return nullptr;
}

void CAnimCompStreamInst::SetActiveAnchor(CChar& chr, uint anchor) {
  mObject->SetActiveAnchor(chr, anchor, mTime.GetTime(), mTime.GetLoopCount());
}

CTime32 CAnimCompStreamInst::FindTimeOfUserEvent_Deprecated(const CChar& chr, uint event) const {
  if (mEvents != nullptr) {
    const float time = mEvents->FindUserEvent_Deprecate(chr, event);
    if (!(time < 0.f)) {
      return CTime32((time - mTime.GetTime()) / mTime.GetRate());
    }
  }
  return CTime32::sInvalid;
}

int CAnimCompStreamInst::GetLoopCount() const { return mTime.GetLoopCount(); }

int CAnimCompStreamInst::GetLooping() const { return mLoopFlags; }
