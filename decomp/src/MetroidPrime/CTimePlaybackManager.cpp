#include "MetroidPrime/CTimePlaybackManager.hpp"

#include "Kyoto/Animation/CAnimTime.hpp"
#include "Kyoto/Math/CMath.hpp"

CTimePlaybackManager::CTimePlaybackManager()
: mTime(0.f), mMinTime(0.f), mMaxTime(0.f), mDirection(kD_Forward), mPlaying(false), mLooping(false) {}

CTimePlaybackManager::CTimePlaybackManager(EPlaying playing, EDirection direction, ELoop loop, float minTime,
                                           float maxTime)
: mTime(0.f)
, mMinTime(minTime)
, mMaxTime(maxTime)
, mDirection(direction)
, mPlaying(playing == kP_Yes)
, mLooping(loop == kL_Yes) {}

CTimePlaybackManager::~CTimePlaybackManager() {}

CTimePlaybackManager::EResult CTimePlaybackManager::Update(float dt) {
  if (!mPlaying) {
    return kR_None;
  }
  EResult result = kR_None;
  if (mLooping) {
    if (mDirection == kD_Forward) {
      mTime += dt;
      if (mTime > mMaxTime) {
        mTime -= mMaxTime - mMinTime;
        result = kR_LoopedAtEnd;
      }
    } else {
      mTime -= dt;
      if (mTime < 0.f) {
        mTime += mMaxTime - mMinTime;
        result = kR_LoopedAtBeginning;
      }
    }
    mTime = CAnimTime::RoundSeconds(mTime);
  } else if (mDirection == kD_Forward) {
    mTime = CAnimTime::RoundSeconds(mTime + dt);
    if (mTime >= mMaxTime) {
      mTime = mMaxTime;
      mPlaying = false;
      result = kR_ReachedEnd;
    }
  } else {
    mTime = CAnimTime::RoundSeconds(mTime - dt);
    if (mTime <= 0.f) {
      mTime = 0.f;
      mPlaying = false;
      result = kR_ReachedBeginning;
    }
  }
  return result;
}

CTimePlaybackManager::EResult CTimePlaybackManager::SetTime(float time) {
  EResult result = kR_None;
  if (mTime > mMinTime && time <= mMinTime) {
    if (mDirection == kD_Backward && !mLooping) {
      mPlaying = false;
    }
    result = kR_ReachedBeginning;
  }
  if (mTime < mMaxTime && time >= mMaxTime) {
    if (mDirection == kD_Forward && !mLooping) {
      mPlaying = false;
    }
    result = kR_ReachedEnd;
  }
  mTime = time;
  return result;
}

// A loop starts again with every whole number.
float CTimePlaybackManager::CalculateTimeForPhase(float phase) const {
  const float t = mLooping ? phase - float(int(phase)) : CMath::Clamp(0.f, phase, 1.f);
  return mMinTime + t * (mMaxTime - mMinTime);
}

CTimePlaybackManager::EResult CTimePlaybackManager::SetPhase(float phase) {
  return SetTime(CalculateTimeForPhase(phase));
}
