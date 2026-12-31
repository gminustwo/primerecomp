#include "Kyoto/Animation/CAnimGridInst.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimCompStream.hpp"
#include "Kyoto/Animation/CAnimCompStreamObj.hpp"
#include "Kyoto/Animation/CAnimFragMove.hpp"
#include "Kyoto/Animation/CAnimFragNode.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimGrid.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CEventData.hpp"
#include "Kyoto/Animation/CEventStream.hpp"
#include "Kyoto/Animation/CGraphNodePath.hpp"
#include "Kyoto/Math/CMath.hpp"

CAnimGridInst::CAnimGridInst(CAnimGridParms& parms)
: CGraphAnim(parms.mGrid, *parms.mParms, NAnim::kGNT_Grid, kGNS_Anim)
, mGeoInfo(parms.mGrid->GetGeoInfo())
, mBlend(parms.mGrid->GetPointData().GetMerge())
, mParamCount(0)
, mAnimCount(0)
, mParams{}
, mParamValues{}
, mLoopFlags(parms.mParms->mLoop)
, mMainDuration(parms.mMainDuration)
, mDurations(parms.mDurations)
, mObjects(parms.mObjects)
, mEvents(parms.mEvents) {
  const CAnimGrid* const grid = parms.mGrid;
  mParamCount = grid->GetParamCount();
  mAnimCount = grid->GetAnimCount();
  for (int i = 0; i < mParamCount; ++i) {
    mParams[i] = grid->GetParam(i);
  }
}

CAnimGridInst::~CAnimGridInst() {
  for (int i = 0; i < mAnimCount; ++i) {
    if (CAnimStreamObj* const object = mObjects[i]) {
      mObjects[i] = nullptr;
      delete object;
    }
  }
}

// All of a grid's animations are of this kind.
static inline const CAnimCompStream* AnimOf(const CAnimStreamObj* object) {
  return static_cast< const CAnimCompStreamObj* >(object)->GetAnim();
}

inline float CAnimGridInst::GetTimeScale(const CAnimStreamObj* object) const {
  const CAnimCompStream* const anim = AnimOf(object);
  return mDurations != nullptr ? static_cast< float >(anim->GetFrameCount() - 1) : anim->GetRate();
}

inline float CAnimGridInst::GetMainTime() const { return CTimeMath::Round(mTime.GetTime() * mMainDuration); }

inline void CAnimGridInst::AdvanceTime(float dt) {
  if (mDurations != nullptr) {
    mTime.AdvancePhase(dt);
  } else {
    mTime.Advance(dt);
  }
}

bool CAnimGridInst::SetAnimRate(float rate) {
  *mTime.Rate() = rate;
  return true;
}

bool CAnimGridInst::Init(CAnimGridParms& parms) {
  const CGridPointData& points = mGeoInfo->GetPointData();
  ::new (&mTime) CTimeState(1.f, points.HasSameDuration() ? points.GetDurations()[0] : 1.f, parms.mParms->mLoop);
  if (parms.mParms->mHasRate) {
    *mTime.Rate() = parms.mParms->mRate * mTime.GetRate();
  }
  UpdateParams(*parms.mChar);
  const float offset = parms.mParms->mTimeOffset;
  if (offset != 0.f) {
    SkipTime(offset);
  }
  return true;
}

void CAnimGridInst::SkipTime(float time) {
  AdvanceTime(CMath::Clamp(0.f, time, mTime.GetDuration() / mTime.GetRate()));
  SkipAnimTime();
}

void CAnimGridInst::SkipAnimTime() {
  for (uint i = 0; i < mBlend.mAnims.mCount; ++i) {
    CAnimStreamObj* const object = GetActiveObject(i);
    const float time = CTimeMath::Round(mTime.GetTime() * GetTimeScale(object));
    mBlend.mTimes[i] = time;
    object->SkipMovement(time, mTime.GetLoopCount());
  }
  if (mEvents != nullptr) {
    mEvents->Skip(GetMainTime(), mTime.GetLoopCount());
  }
}

bool CAnimGridInst::SkipAnimMovement() {
  for (uint i = 0; i < mBlend.mAnims.mCount; ++i) {
    CAnimStreamObj* const object = GetActiveObject(i);
    object->SkipMovement(CTimeMath::Round(mTime.GetTime() * GetTimeScale(object)), mTime.GetLoopCount());
  }
  return true;
}

bool CAnimGridInst::UpdateParams(const CChar& chr) {
  if (!chr.GetPose().GetDwordValueSet(mParamCount, mParams, mParamValues)) {
    return false;
  }
  mGeoInfo->SetupActiveBlend(mBlend, reinterpret_cast< const float* >(mParamValues));
  if (mDurations != nullptr) {
    *mTime.Rate() = static_cast< float >(1.0 / mBlend.mPoints.Blend(mDurations));
  }
  UpdateActiveTimes();
  return true;
}

void CAnimGridInst::UpdateActiveTimes() {
  for (uint i = 0; i < mBlend.mAnims.mCount; ++i) {
    mBlend.mTimes[i] = CTimeMath::Round(mTime.GetTime() * GetTimeScale(GetActiveObject(i)));
  }
}

CTime32 CAnimGridInst::GetAdvanceTime(const CChar& chr, const CTime32& time) const {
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

bool CAnimGridInst::Advance(CChar& chr, float dt, CGraphNodePath& path) {
  const float from = mTime.GetTime();
  const int fromLoops = mTime.GetLoopCount();
  AdvanceTime(dt);
  if (mLoopFlags == 0 && !HasFlag(kF_FadeOutAtEnd) && mTime.GetTime() == mTime.GetDuration()) {
    SetFlag(kF_FadeOutAtEnd);
    CGraphNode* const parent = path.GetDepth() != 0 ? path.GetNode(path.GetDepth() - 1) : nullptr;
    path.Push(this);
    parent->ReachedAnimEnd(chr, path);
    chr.Pose()->ForceUpdateFlags(CCharPose::kUF_Simplify);
    path.Pop();
  }
  for (uint i = 0; i < mBlend.mAnims.mCount; ++i) {
    CAnimStreamObj* const object = GetActiveObject(i);
    const float scale = GetTimeScale(object);
    const float time = CTimeMath::Round(mTime.GetTime() * scale);
    mBlend.mTimes[i] = time;
    object->SolveMovement(time, from * scale, mTime.GetLoopCount(), fromLoops);
  }
  const float mainTime = GetMainTime();
  const int main = mGeoInfo->GetPointData().GetMainAnim();
  if (main >= 0) {
    mObjects[main]->SolveState(mainTime, mTime.GetLoopCount());
  }
  if (mEvents != nullptr) {
    mEvents->Update(mainTime, mTime.GetLoopCount(), chr, this, path);
  }
  chr.Pose()->SetUpdateFlags(CCharPose::kUF_Apply);
  return true;
}

bool CAnimGridInst::SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) {
  const bool previous = mTime.GetLooping();
  mLoopFlags = (mLoopFlags & ~mask) | (flags & mask & 3);
  *mTime.Looping() = mLoopFlags != 0;
  return previous;
}

bool CAnimGridInst::IsAtEnd() const { return !mTime.GetLooping() && mTime.GetTime() == mTime.GetDuration(); }

void CAnimGridInst::Solve() {
  for (uint i = 0; i < mBlend.mAnims.mCount; ++i) {
    GetActiveObject(i)->Solve(mBlend.mTimes[i], mTime.GetLoopCount());
  }
}

CAnimFragMove* CAnimGridInst::SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) {
  return (mGeoInfo->GetPointData().GetMovementParts() & parts) != 0 ? CAnimFragMoveGrid::New(graph, this) : nullptr;
}

CAnimFragNode* CAnimGridInst::SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) {
  CAnimFragNodeGrid* const node = CAnimFragNodeGrid::New(graph.SolveMem(), this);
  if (below == nullptr) {
    return node;
  }
  if (GetAnimBlend() != 1.f) {
    influence = CAnimFragBlendInfluence::New(graph.SolveMem(), this, GetAnimBlendFactor, influence);
  }
  if (mAnim->IsAdditive()) {
    return CAnimFragNodeAdd::New(graph.SolveMem(), below, node, influence);
  }
  return CAnimFragNodeReplace::New(graph.SolveMem(), below, node, influence);
}

CAnimFragNode* CAnimGridInst::SetupEvent(CEventData& events, CAnimFragNode* node) {
  const int main = mGeoInfo->GetPointData().GetMainAnim();
  if (main < 0) {
    return node;
  }
  CAnimStreamObj* const object = mObjects[main];
  const uint frags = events.GetAnimStateFrags() & object->GetFragBits();
  if (frags == 0) {
    return node;
  }
  object->SolveState(GetMainTime(), mTime.GetLoopCount());
  CAnimFragNodeData* const own = CAnimFragNodeData::New(events.FragMem(), this, frags, object->ResultData());
  return node != nullptr ? static_cast< CAnimFragNode* >(CAnimFragNodeReplace::New(events.FragMem(), node, own, nullptr))
                         : own;
}

rstl::optional_object< float > CAnimGridInst::GetTimeRemaining(const CChar& chr, bool cycles) const {
  float left = mTime.GetDuration();
  if (!mTime.GetLooping() || cycles) {
    left -= mTime.GetTime();
  }
  return left / mTime.GetRate();
}

void CAnimGridInst::SetPhase(CChar& chr, double phase) {
  if (mDurations != nullptr) {
    const float duration = mDurations[0];
    if (CTimeMath::Round(mTime.GetTime() * duration) == CTimeMath::Round(static_cast< float >(duration * phase))) {
      return;
    }
  } else if (mTime.GetTime() == CTimeMath::Round(static_cast< float >(mTime.GetDuration() * phase))) {
    return;
  }
  *mTime.Time() = static_cast< float >(mTime.GetDuration() * phase);
  SkipAnimTime();
}

float CAnimGridInst::GetPhase(const CChar& chr, bool cycles) const {
  float phase = mTime.GetTime() / mTime.GetDuration();
  if (cycles) {
    phase += static_cast< float >(static_cast< uint >(mTime.GetLoopCount()));
  }
  return phase;
}

void CAnimGridInst::SetActiveAnchor(CChar& chr, uint anchor) {
  for (uint i = 0; i < mBlend.mAnims.mCount; ++i) {
    GetActiveObject(i)->SetActiveAnchor(chr, anchor, mBlend.mTimes[i], mTime.GetLoopCount());
  }
}

CAnimGridParms::CAnimGridParms(CChar& chr, const CAnimGrid* grid, const CAnimParms* parms)
: mChar(&chr)
, mGrid(grid)
, mInfo(chr.GetInfo())
, mParms(parms)
, mMemory(nullptr)
, mObjects(nullptr)
, mDurations(nullptr)
, mEvents(nullptr)
, mMainDuration(1.f) {}

CAnimGridInst* CAnimGridParms::Init() {
  const CGridPointData& points = mGrid->GetPointData();
  const int count = mGrid->GetAnimCount();
  const int main = points.GetMainAnim();
  const CEventStream* events = nullptr;
  if (main >= 0) {
    events = mInfo->GetAnimByIdx(mGrid->GetAnimId(main))->GetEventStream();
  }
  const int size = int(sizeof(CAnimGridInst)) + (events != nullptr ? int(sizeof(CEventStreamInst)) : 0) +
                   count * int(sizeof(CAnimStreamObj*));
  char* const memory = static_cast< char* >(CMemoryPooled::AllocPooled(size, true, (IAllocator::ECategory)10, nullptr));
  mMemory = memory;
  mObjects = reinterpret_cast< CAnimStreamObj** >(memory + sizeof(CAnimGridInst));
  if (events != nullptr) {
    mEvents = reinterpret_cast< CEventStreamInst* >(mObjects + count);
    ::new (mEvents) CEventStreamInst(events);
  }
  for (int i = 0; i < count; ++i) {
    const CAnim* const anim = mInfo->GetAnimByIdx(mGrid->GetAnimId(i));
    mObjects[i] = static_cast< const CAnimStream* >(anim)->NewObj(*mChar, i != main);
  }
  if (!points.HasSameDuration()) {
    mDurations = points.GetDurations();
  }
  if (main >= 0) {
    const CAnimCompStream* const anim = AnimOf(mObjects[main]);
    mMainDuration = points.HasSameDuration() ? anim->GetRate() : static_cast< float >(anim->GetFrameCount() - 1);
  }
  ::new (mMemory) CAnimGridInst(*this);
  CAnimGridInst* const result = static_cast< CAnimGridInst* >(mMemory);
  result->Init(*this);
  CMemory::Free(nullptr); // it would be the memory if there were no new one
  return static_cast< CAnimGridInst* >(mMemory);
}

CGraphNode* CAnimGridInst::Simplify(CChar& chr, CGraphNode* previous, bool& remove) { return nullptr; }

int CAnimGridInst::GetLoopCount() const { return mTime.GetLoopCount(); }

int CAnimGridInst::GetLooping() const { return mLoopFlags; }
