#include "Kyoto/Animation/CCharConstruct.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CEventData.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"

CCharConstruct::CCharConstruct(const TLockedToken< CCharInfo >& info, uint owner)
: mInfo(&info)
, mActive(true)
, xc_(0x10001359)
, mSubChar(0)
, mStoreId(-1)
, mStateManagerType(-1)
, mOwner(owner)
, mDebugName(nullptr)
, mTotalSize(0)
, mCharSize(0)
, mAnimGraphSize(0)
, mPoseSize(0)
, mEventDataSize(0)
, mRenderSize(0)
, mActorInfoSize(0)
, mStateDataSize(0)
, mMemory(nullptr)
, mCharMemory(nullptr)
, mAnimGraph(nullptr)
, mPose(nullptr)
, mEventData(nullptr)
, mRender(nullptr)
, mActorInfo(nullptr)
, mStateData(nullptr) {}

bool CChar::InitConstruct(CCharConstruct& construct) {
  construct.mCharSize = sizeof(CChar);
  return true;
}

// Also the size of what follows it.
bool CCharExtData::InitConstruct(CCharConstruct& construct) {
  construct.mActorInfoSize = sizeof(CCharExtData);
  return CCharDebugData::InitConstruct(construct);
}

bool CCharDebugData::InitConstruct(CCharConstruct& construct) {
  construct.mStateDataSize = sizeof(CCharDebugData);
  return true;
}

CCharDebugData* CCharDebugData::New(CCharConstruct& construct) {
  return new (construct.mStateData) CCharDebugData(construct);
}

CChar* CChar::New(CCharConstruct& construct) { return new (construct.mCharMemory) CChar(construct); }

int CCharConstruct::PtrOffset(const void* from, const void* to) const {
  return to != nullptr ? static_cast< int >(reinterpret_cast< long >(to) - reinterpret_cast< long >(from)) : 0;
}

CChar* CCharConstruct::New(const rstl::optional_object< CObjectId >& area) {
  if (!CChar::InitConstruct(*this) || !CAnimGraph::InitConstruct(*this) || !CCharPose::InitConstruct(*this)) {
    return nullptr;
  }
  bool hasEvents = false;
  if (!CEventData::InitConstruct(*this, hasEvents) || !CCharRender::InitConstruct(*this) ||
      !CCharExtData::InitConstruct(*this)) {
    return nullptr;
  }
  mTotalSize = mCharSize + mAnimGraphSize + mPoseSize + mEventDataSize + mRenderSize + mActorInfoSize + mStateDataSize;
  char* at = static_cast< char* >(
      CMemory::Alloc(mTotalSize, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"));
  mMemory = at;
  mCharMemory = reinterpret_cast< CChar* >(at);
  at += mCharSize;
  mAnimGraph = reinterpret_cast< CAnimGraph* >(at);
  at += mAnimGraphSize;
  mPose = reinterpret_cast< CCharPose* >(at);
  at += mPoseSize;
  if (hasEvents) {
    mEventData = reinterpret_cast< CEventData* >(at);
    at += mEventDataSize;
  }
  mRender = reinterpret_cast< CCharRender* >(at);
  at += mRenderSize;
  mActorInfo = at;
  at += mActorInfoSize;
  mStateData = at;

  mAnimGraph = CAnimGraph::New(*this);
  mPose = CCharPose::New(*this);
  if (hasEvents) {
    mEventData = CEventData::New(*this, area);
  }
  new (mRender) CCharRender(*this);
  new (mActorInfo) CCharExtData(*this);
  mStateData = CCharDebugData::New(*this);
  mCharMemory = CChar::New(*this);
  return mCharMemory;
}

rstl::ncrc_ptr< CChar > CCharConstruct::NewRC(const rstl::optional_object< CObjectId >& area) {
  return rstl::ncrc_ptr< CChar >(New(area));
}

CCharConstruct::~CCharConstruct() {}
