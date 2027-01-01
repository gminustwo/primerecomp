#include "Kyoto/Particles/CSpawnSystemKeyframeData.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

namespace {

inline CSpawnSystemComponentDescription*
ReadComponent(CInputStream& in,
              const rstl::vector< CSpawnSystemComponentDescription* >& components) {
  const int component = in.ReadInt32();
  return component == -1 ? nullptr : components[component];
}

} // namespace

void CSpawnSystemKeyframeInfo::InitToken(
    CBuildContext& ctx, const CParticleDescription& description,
    const rstl::vector< TLockedToken< CParticleDescription > >& tokens) {
  CBuildContext::InitChildSystemToken(ctx, description, tokens, mId, mType, mToken);
}

const TLockedToken< CParticleDescription >* CSpawnSystemKeyframeInfo::GetToken() const {
  return mToken;
}

CSpawnSystemKeyframeEntry::CSpawnSystemKeyframeEntry(
    CBuildContext& ctx, CInputStream& in,
    const rstl::vector< CSpawnSystemComponentDescription* >& components)
: mFrame(in.ReadInt32()) {
  const int count = in.ReadInt32();
  mInfos.reserve(count);
  for (int i = 0; i < count; ++i) {
    mInfos.emplace_back(ctx, in, components);
  }
}

SIntDataAttribute::SIntDataAttribute(CBuildContext& ctx, CInputStream& in) : mIsConstant(false) {
  mElement = CParticleDataFactory::GetIntElement(ctx, in).get();
  if (mElement == nullptr) {
    return;
  }
  if (mElement->IsConstant(nullptr)) {
    int value = 0;
    if (mElement->GetConstValue(value)) {
      mValue = value;
      mIsConstant = true;
      delete mElement;
      mElement = nullptr;
    }
  }
  if (!mIsConstant) {
    mAddress = ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Int,
                                 ctx.NewUndefinedIntAddress(NEvaluator::kVC_System), nullptr);
  }
}

CSpawnSystemKeyframeData::CSpawnSystemKeyframeData(
    uint version, NParticle::EKeyframeDataType type, int endFrame, CBuildContext& ctx,
    CInputStream& in, const rstl::vector< CSpawnSystemComponentDescription* >& components)
: mVersion(version)
, mType(type)
, mEndFrame(endFrame)
, mLoopStart(in.ReadInt32())
, mLoopDuration(ctx, in) {
  const int count = in.ReadInt32();
  mEntries.reserve(count);
  for (int i = 0; i < count; ++i) {
    mEntries.emplace_back(ctx, in, components);
  }
}

CSpawnSystemKeyframeData::~CSpawnSystemKeyframeData() {}

void CSpawnSystemKeyframeData::InitAllSpawnedSystemTokens(
    CBuildContext& ctx, const CParticleDescription& description,
    const rstl::vector< TLockedToken< CParticleDescription > >& tokens) {
  for (CSpawnSystemKeyframeEntry& entry : mEntries) {
    for (CSpawnSystemKeyframeInfo& info : entry.mInfos) {
      info.InitToken(ctx, description, tokens);
    }
  }
}

CSpawnSystemKeyframeInfo::CSpawnSystemKeyframeInfo(
    CBuildContext& ctx, CInputStream& in,
    const rstl::vector< CSpawnSystemComponentDescription* >& components)
: mId(in), mType(in.ReadUint32()), mComponent(ReadComponent(in, components)), mToken(nullptr) {
  mOccurrences.Init(ctx, in);
}

CSpawnSystemKeyframeInfo::CSpawnSystemKeyframeInfo(CSpawnSystemKeyframeInfo&& other)
: mId(other.mId)
, mType(other.mType)
, mComponent(other.mComponent)
, mOccurrences(rstl::move(other.mOccurrences))
, mToken(other.mToken) {}

CSpawnSystemKeyframeInfo::~CSpawnSystemKeyframeInfo() {}

void CSpawnSystemKeyframeData::Update(NEvaluator::CVarContext& ctx, int frame, FSpawn spawn,
                                      void* user) {
  if (frame == 0) {
    UpdateLoopDuration(ctx, 0);
  }
  const int duration =
      mLoopDuration.mIsConstant ? mLoopDuration.mValue : ctx.Var< int >(mLoopDuration.mAddress);
  if (mEndFrame < frame && mLoopDuration.mIsConstant && mLoopDuration.mValue < 1) {
    return;
  }
  bool looped = false;
  if (const CSpawnSystemKeyframeEntry::TInfos* const infos =
          GetSpawnedSystemsAtFrame(frame, duration, looped)) {
    spawn(ctx, infos, user);
  }
  if (looped) {
    bool ignored = false;
    if (const CSpawnSystemKeyframeEntry::TInfos* const infos =
            GetSpawnedSystemsAtFrame(mLoopStart, duration, ignored)) {
      spawn(ctx, infos, user);
    }
    UpdateLoopDuration(ctx, frame);
  }
}

void CSpawnSystemKeyframeData::UpdateLoopDuration(NEvaluator::CVarContext& ctx, int frame) {
  if (!mLoopDuration.mIsConstant) {
    mLoopDuration.mElement->GetValue(ctx, frame, ctx.Var< int >(mLoopDuration.mAddress));
  }
}

const CSpawnSystemKeyframeEntry::TInfos*
CSpawnSystemKeyframeData::GetSpawnedSystemsAtFrame(int frame, int loopDuration,
                                                   bool& looped) const {
  if (mEndFrame < frame && !IsLooping()) {
    return nullptr;
  }
  int at = frame;
  if (loopDuration >= 1 && frame >= mLoopStart) {
    at = (frame - mLoopStart) % loopDuration + mLoopStart;
  }
  if (mLoopStart < frame && at == mLoopStart) {
    looped = true;
    at = mLoopStart + loopDuration; // the end of the loop before it
  }
  for (const CSpawnSystemKeyframeEntry& entry : mEntries) {
    if (entry.mFrame == at) {
      return &entry.mInfos;
    }
  }
  return nullptr;
}

bool CSpawnSystemKeyframeData::IsLooping() const {
  return !mLoopDuration.mIsConstant || mLoopDuration.mValue > 0;
}

bool CSpawnSystemKeyframeData::HasSystemsRemaining(int frame) const {
  if (IsLooping()) {
    return true;
  }
  if (mEndFrame > frame) {
    for (const CSpawnSystemKeyframeEntry& entry : mEntries) {
      if (entry.mFrame >= frame) {
        return true;
      }
    }
  }
  return false;
}

void CSpawnSystemKeyframeData::FinalizeRef(CBuildContext& ctx) {
  if (mLoopDuration.mElement != nullptr) {
    mLoopDuration.mElement->FinalizeRef(ctx);
  }
  if (mLoopDuration.mAddress.mHasId) {
    mLoopDuration.mAddress = ctx.FinalizeRef(mLoopDuration.mAddress, 0xffff);
  }
  for (CSpawnSystemKeyframeEntry& entry : mEntries) {
    for (CSpawnSystemKeyframeInfo& info : entry.mInfos) {
      info.Occurrences().FinalizeRef(ctx);
    }
  }
}

void CSpawnSystemKeyframeData::ClearCompile() {
  if (mLoopDuration.mElement != nullptr) {
    mLoopDuration.mElement->ClearCompile();
  }
  for (CSpawnSystemKeyframeEntry& entry : mEntries) {
    for (CSpawnSystemKeyframeInfo& info : entry.mInfos) {
      info.Occurrences().ClearCompile();
    }
  }
}
