#pragma once

#include "rstl/TSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CStateManager;

// Somebody wants game time to run at another speed: it blends in, holds and blends out. The names of the fields are
// guesses.
class CTimeScaleRequest {
public:
  enum ERequestCompletionReason { kRCR_Unknown0, kRCR_Unknown1 }; // it was over, or it was stopped
  enum EState { kS_BlendIn, kS_Hold, kS_BlendOut };
  typedef TFunctorR< void, CStateManager&, ERequestCompletionReason > TCompleteCallback;

  // The duration includes both blends. It starts from the scale there is now.
  CTimeScaleRequest(float scale, float duration, float blendIn, float blendOut, float currentScale);

  void UpdateTime(float dt, float currentScale);
  bool ReadyToExpire() const;
  float BlendTimeScale();
  float GetFilteredBlendScalar() const;
  void ForceBlendOut(float currentScale);
  rstl::single_ptr< ISlot > ConnectToOnRequestCompleteSignal(const TCompleteCallback& callback);
  void Emit(CStateManager& mgr, ERequestCompletionReason reason);

  inline uint GetId() const { return mId; }
  inline EState GetState() const { return mState; }

private:
  static uint sNextId;

  uint mId;
  float mScale; // not 0
  float mDuration;
  float mBlendIn;
  float mBlendOut;
  float mFrom;
  float mTo;
  float mCurrent;
  float mTimeLeft; // of the state
  EState mState;
  TSignalR< void, CStateManager&, ERequestCompletionReason > mOnComplete;
};
CHECK_SIZEOF(CTimeScaleRequest, 0x50);

// How fast game time runs next to real time: the slowest of the requests counts.
class CTimeDilationManager {
public:
  CTimeDilationManager();

  uint RequestTimeScale(float scale, float duration, float blendIn, float blendOut); // it gives the id, or 0
  void ForceBlendOutTimeScale(uint id);
  void StopTimeScale(CStateManager& mgr, uint id);
  int GetTimeScaleState(uint id) const;
  void Update(CStateManager& mgr, float dt);
  rstl::single_ptr< ISlot > ConnectToOnRequestCompleteSignal(uint id,
                                                             const CTimeScaleRequest::TCompleteCallback& callback);

  inline float GetTimeScale() const { return mTimeScale; }
  inline float GetTimeStep() const { return mTimeStep; }

private:
  CTimeScaleRequest* TimeScaleRequestById(uint id);
  const CTimeScaleRequest* GetTimeScaleRequestById(uint id) const;

  float mTimeScale;
  float mTimeStep;
  rstl::reserved_vector< CTimeScaleRequest, 8 > mRequests;
};
CHECK_SIZEOF(CTimeDilationManager, 0x290);
