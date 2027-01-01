#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CParticleEventKeyframeData::CParticleEventInfo::CParticleEventInfo(CBuildContext& ctx,
                                                                   CInputStream& in)
: mId(in), mType(in.ReadUint32()), mUnused((in.ReadInt32(), 0)), mOccurrences(ctx, in) {
  LoadToken(ctx);
}

void CParticleEventKeyframeData::CParticleEventInfo::LoadToken(CBuildContext& ctx) {
  mToken = ctx.GetToken(CObjectTag(mType, mId, ctx.mTag.GetRequester(), nullptr));
  if (mToken.valid()) {
    mToken->Lock();
  }
}

CParticleEventKeyframeData::CParticleEventInfo::CParticleEventInfo(CParticleEventInfo&& other)
: mId(other.mId)
, mType(other.mType)
, mToken(rstl::move(other.mToken))
, mUnused(other.mUnused)
, mOccurrences(rstl::move(other.mOccurrences)) {}

CParticleEventKeyframeData::CParticleEventInfo::~CParticleEventInfo() {
  if (mToken.valid()) {
    mToken->Unlock();
  }
}

void CParticleEventKeyframeData::CParticleEventInfo::Compile(CBuildContext& ctx) {
  mOccurrences.Compile(ctx);
}

void CParticleEventKeyframeData::CParticleEventInfo::FinalizeRef(CBuildContext& ctx) {
  mOccurrences.FinalizeRef(ctx);
}

void CParticleEventKeyframeData::CParticleEventInfo::ClearCompile() { mOccurrences.ClearCompile(); }

// The game inlines this; the name is a guess.
static inline CParticleEventKeyframeData::TEvents ReadEvents(CBuildContext& ctx, CInputStream& in) {
  const int count = in.ReadInt32();
  CParticleEventKeyframeData::TEvents events;
  events.reserve(count);
  for (int i = 0; i < count; ++i) {
    events.emplace_back(ctx, in);
  }
  return events;
}

CParticleEventKeyframeData::CParticleEventKeyframeData(CBuildContext& ctx, int firstLoopFrame,
                                                       CInputStream& in)
: mFirstLoopFrame(firstLoopFrame), mLoopLength(in.ReadInt32()) {
  const int frameCount = in.ReadInt32();
  mFrames.reserve(frameCount);
  for (int i = 0; i < frameCount; ++i) {
    const int frame = in.ReadInt32();
    rstl::pair< int, TEvents > events(frame, ReadEvents(ctx, in));
    mFrames.push_back(rstl::move(events));
  }
}

void CParticleEventKeyframeData::Compile(CBuildContext& ctx) {
  for (rstl::pair< int, TEvents >& frame : mFrames) {
    for (CParticleEventInfo& event : frame.second) {
      event.Compile(ctx);
    }
  }
}

void CParticleEventKeyframeData::FinalizeRef(CBuildContext& ctx) {
  for (rstl::pair< int, TEvents >& frame : mFrames) {
    for (CParticleEventInfo& event : frame.second) {
      event.FinalizeRef(ctx);
    }
  }
}

void CParticleEventKeyframeData::ClearCompile() {
  for (rstl::pair< int, TEvents >& frame : mFrames) {
    for (CParticleEventInfo& event : frame.second) {
      event.ClearCompile();
    }
  }
}

const CParticleEventKeyframeData::TEvents*
CParticleEventKeyframeData::GetParticleEventsAtFrame(int frame, bool& looped) const {
  if (frame > mFirstLoopFrame && mLoopLength == 0) {
    return nullptr;
  }
  int place = mLoopLength != 0 ? int(uint(frame) % uint(mLoopLength)) : frame;
  if (frame > 0 && place == 0) {
    looped = true;
    place = mLoopLength;
  }
  for (const rstl::pair< int, TEvents >& each : mFrames) {
    if (each.first == place) {
      return &each.second;
    }
  }
  return nullptr;
}

CParticleSystemAudioEventsDescription::CParticleSystemAudioEventsDescription() = default;
CParticleSystemAudioEventsDescription::~CParticleSystemAudioEventsDescription() = default;

void CParticleSystemAudioEventsDescription::Compile(CBuildContext& ctx) {
  for (const rstl::single_ptr< CParticleEventKeyframeData >& event : mEvents) {
    event->Compile(ctx);
  }
}

void CParticleSystemAudioEventsDescription::FinalizeRef(CBuildContext& ctx) {
  for (const rstl::single_ptr< CParticleEventKeyframeData >& event : mEvents) {
    event->FinalizeRef(ctx);
  }
}

void CParticleSystemAudioEventsDescription::ClearCompile() {
  for (const rstl::single_ptr< CParticleEventKeyframeData >& event : mEvents) {
    event->ClearCompile();
  }
}
