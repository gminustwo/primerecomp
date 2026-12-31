#pragma once

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/deque.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Compares when the player presses and releases with the notes and beats of a song.
class CMIDIMatcherGOC : public CGameObjectComponent {
public:
  // From a note's or beat's announcement until it can't be hit anymore. The names are guesses.
  struct CTimeWindow {
    float mLength;   // it can be hit during this time
    float mDelay;    // until then, from the announcement
    float mTimeLeft; // 0 when it's over or was hit
    float mCenter;   // the best moment
    bool mOpened;

    inline CTimeWindow()
    : mLength(0.f)
    , mDelay(0.f)
    , mTimeLeft(0.f)
    , mCenter(0.f)
    , mOpened(false) {}

    inline void SetTiming(float before, float end, float delay) {
      mLength = end - before;
      mDelay = end - delay;
      mTimeLeft = 0.f;
      mCenter = end;
    }
    inline void Announce(float time) {
      mTimeLeft = mDelay - time;
      mOpened = false;
    }
    inline bool IsOpen() const { return mTimeLeft > 0.f && mTimeLeft < mLength; }
  };

  COMPONENT_CASTS(CMIDIMatcherGOC);

  CMIDIMatcherGOC(SGOComponentInfo& info);
  ~CMIDIMatcherGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Release(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Press(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  float NotifyPressEvent(CStateManager& mgr);

  float NotifyReleaseEvent(CStateManager& mgr);
  void CalculateTiming();
  void ConnectCallbacks(CStateManager& mgr);
  void DetachCallbacks();
  void CloseWindows(CStateManager& mgr, rstl::deque< CTimeWindow >& windows, NScriptMsg::EScriptEvent closed);
  float TestWindows(CStateManager& mgr, rstl::deque< CTimeWindow >& windows, NScriptMsg::EScriptEvent matched,
                    NScriptMsg::EScriptEvent accurate, NScriptMsg::EScriptEvent inaccurate,
                    NScriptMsg::EScriptEvent missed, NScriptMsg::EScriptEvent closed);
  void NotifyPressAccuracy(CStateManager& mgr, float accuracy, NScriptMsg::EScriptEvent accurate,
                           NScriptMsg::EScriptEvent inaccurate);
  void UpdateWindows(CStateManager& mgr, rstl::deque< CTimeWindow >& windows, float dt, NScriptMsg::EScriptEvent opened,
                     NScriptMsg::EScriptEvent closed);
  void OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event);
  void OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event);

private:
  inline bool HasBeats() const;

  TFrameSignal::slot mThinkSlot;
  bool mActive;
  bool mCloseWindows; // the song stopped or began again
  int mChannel;
  float mDelay;
  rstl::single_ptr< ISlot > mChannelConnection;
  rstl::single_ptr< ISlot > mSystemConnection;
  CTimeWindow mPressWindow;
  CTimeWindow mReleaseWindow;
  CTimeWindow mBeatWindow;
  rstl::deque< CTimeWindow > mPressWindows;
  rstl::deque< CTimeWindow > mReleaseWindows;
  rstl::deque< CTimeWindow > mBeatWindows;
};
CHECK_SIZEOF(CMIDIMatcherGOC, 0x140);
