#pragma once

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NRetronomeOptions.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Lets only so many creatures fall to pieces at once, or lets them do it with the music.
class CGibManagerGOC : public CGameObjectComponent {
  struct SGibRequest;
  struct STrackInfo;

public:
  COMPONENT_CASTS(CGibManagerGOC);

  CGibManagerGOC(SGOComponentInfo& info);
  ~CGibManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterThink(CStateManager& mgr, float dt);
  void BeforeThink(CStateManager& mgr, float dt);
  void Think(CStateManager& mgr, float dt);
  void RetronomeEventCallback(STrackInfo& track, NAxal::EEventType event, uint value);
  void MidiEventCallback(STrackInfo& channel, const CMIDIEvent& event);
  bool NotesMatch(const CMIDIEvent& event, const SLdrRetronomeMIDIOptions& options);
  bool CanGibNow();
  bool CanMusicGibNow(STrackInfo& track);
  void RequestGib(TUniqueId id, TFunctorR< void, CStateManager& > callback);
  void RequestGibViaRetronome(CStateManager& mgr, TUniqueId id, const SLdrRetronomeCommonOptions& options,
                              TFunctorR< void, CStateManager& > callback);
  void RequestGibViaMIDI(CStateManager& mgr, TUniqueId id, const SLdrRetronomeMIDIOptions& options,
                         TFunctorR< void, CStateManager& > callback);
  void MusicGibNow(STrackInfo& track, SGibRequest&& request);

private:
  struct SGibRequest {
    inline SGibRequest(TUniqueId id, const TFunctorR< void, CStateManager& >& callback,
                       rstl::single_ptr< ISlot > connection, const SLdrRetronomeCommonOptions* retronome,
                       const SLdrRetronomeMIDIOptions* midi)
    : mId(id)
    , mCallback(callback)
    , mConnection(rstl::move(connection))
    , mRetronomeOptions(retronome)
    , mMIDIOptions(midi)
    , mTime(0.f) {}

    TUniqueId mId;
    TFunctorR< void, CStateManager& > mCallback;
    rstl::single_ptr< ISlot > mConnection;
    const SLdrRetronomeCommonOptions* mRetronomeOptions;
    const SLdrRetronomeMIDIOptions* mMIDIOptions;
    float mTime; // since it was asked for
  };

  // One of the music's tracks or MIDI channels.
  struct STrackInfo {
    inline STrackInfo()
    : mManager(nullptr)
    , mLastEvent(CMIDIEvent::kT_None)
    , mCount(0)
    , mTime(0.f) {}

    void RetronomeEventCallback(NAxal::EEventType event, uint value, const NAxal::SRetronomeBeatSettings& settings);
    void MidiEventCallback(CStateManager& mgr, const CMIDIEvent& event);

    CGibManagerGOC* mManager;
    rstl::vector< SGibRequest > mRequests;
    CMIDIEvent mLastEvent;
    int mCount;  // in this frame
    float mTime; // since the last event
  };

  TFrameSignal::slot mThinkSlot;
  TFrameSignal::slot mBeforeThinkSlot;
  TFrameSignal::slot mAfterThinkSlot;
  rstl::reserved_vector< STrackInfo, 21 > mRetronomeTracks;
  rstl::reserved_vector< STrackInfo, 16 > mMIDIChannels;
  rstl::vector< SGibRequest > mRequests;
  rstl::vector< SGibRequest > mMusicRequests; // their time has come
  float mTimeSinceGib;
  float mTimeSinceMusicGib;
  int mGibCount; // in this frame
  int mMusicGibCount;
};
CHECK_SIZEOF(CGibManagerGOC, 0x840);
