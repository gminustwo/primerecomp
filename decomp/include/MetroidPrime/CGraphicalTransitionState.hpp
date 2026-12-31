#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CStateManager;
struct SLdrTransitionActionPayload;

namespace NGameInstanceState {
// The picture that covers the screen from one part of the game to another. The names of the fields are guesses.
class CGraphicalTransitionState {
public:
  enum EPhase { kP_None, kP_Unknown1, kP_Covered };

  CGraphicalTransitionState();

  void SetTransitionAvailable(bool available);
  float GetTransitionOnTime(const CDataEnumValue& transition) const; // 0 for an unknown one

  // The game inlines these; the names are guesses.
  inline bool IsScreenCovered() const { return mPhase == kP_Covered; }
  inline bool IsAvailable() const { return mAvailable; }
  inline bool IsOpen() const { return mIsOpen; }
  inline const CDataEnumValue& GetCurrent() const { return mCurrent; }
  inline bool IsInTransition() const { return mCurrent.IsValid() || mPhase != kP_None; }
  inline void AddOnTime(const CDataEnumValue& transition, const float& time) {
    const ulong count = ulong(long(mOnTimes.size())) + 1;
    if (count > ulong(long(mOnTimes.capacity()))) {
      ulong capacity = mOnTimes.capacity() == 0 ? 1 : ulong(long(mOnTimes.capacity())) << 1;
      while (capacity < count) {
        capacity <<= 1;
      }
      mOnTimes.reserve(capacity);
    }
    mOnTimes.insert_sorted(transition, time);
  }
  inline void SetCurrent(const CDataEnumValue& transition, bool isOpen) {
    mCurrent = transition;
    mIsOpen = isOpen;
  }
  inline void SetPhase(EPhase phase) { mPhase = phase; }

private:
  rstl::key_value_vector< CDataEnumValue, float > mOnTimes;
  CDataEnumValue mCurrent;
  bool mAvailable;
  bool mIsOpen;
  EPhase mPhase;
};
CHECK_SIZEOF(CGraphicalTransitionState, 0x38);

// What was asked of it. The names of the fields are guesses.
class CGraphicalTransitionRequests {
public:
  enum ERequest {
    kR_Open,
    kR_Close,
    kR_Swap, // for the one after it
    kR_Kill,
  };
  struct SRequest {
    inline SRequest(const CDataEnumValue& transition, ERequest request, NGameFlow::EGameFlowMessages message)
    : mTransition(transition), mRequest(request), mMessage(message) {}

    CDataEnumValue mTransition;
    ERequest mRequest;
    NGameFlow::EGameFlowMessages mMessage;
  };
  typedef rstl::reserved_vector< SRequest, 4 > TRequests;

  CGraphicalTransitionRequests();

  void OpenTransition(const CDataEnumValue& transition, NGameFlow::EGameFlowMessages message);
  void OpenTransition(const SLdrTransitionActionPayload& payload, NGameFlow::EGameFlowMessages message);
  void CloseCurrentTransition(bool skip);
  void SwapCurrentTransition(const CDataEnumValue& transition, bool close);
  void SwapCurrentTransition(const SLdrTransitionActionPayload& payload, bool close);
  void KillCurrentTransition();
  void ClearCompletedTransitions();
  void ClearSwappedTransition();
  bool ConsumeCreateCinematicSkip(const CStateManager& mgr);
  bool ConsumeDestroyCinematicSkip(const CStateManager& mgr);
  TRequests& CommandQueue(const CStateManager& mgr);

  inline void CreateCinematicSkip() { mCreateCinematicSkip = true; }
  inline TRequests& Requests() { return mRequests; } // the name is a guess

private:
  TRequests mRequests;
  bool mCreateCinematicSkip;
  bool mDestroyCinematicSkip;
};
CHECK_SIZEOF(CGraphicalTransitionRequests, 0x38);
} // namespace NGameInstanceState
