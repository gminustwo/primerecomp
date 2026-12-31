#include "MetroidPrime/Components/CGibManagerGOC.hpp"

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGibManager.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

COMPONENT_CASTS_SOURCE(CGibManagerGOC, 0x6221a411)

COMPONENT_TYPE_SOURCE(CGibManagerGOC, 0x6221a411)

COMPONENT_INTERFACE_SOURCE(CGibManagerGOC, 0x6221a411)

void CGibManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CGibManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CGibManagerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
}

void CGibManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mBeforeThinkSlot.Disconnect();
  mAfterThinkSlot.Disconnect();
}

CGibManagerGOC::CGibManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CGibManagerGOC::Think)
, mBeforeThinkSlot(*this, &CGibManagerGOC::BeforeThink)
, mAfterThinkSlot(*this, &CGibManagerGOC::AfterThink)
, mRetronomeTracks(21)
, mMIDIChannels(16)
, mTimeSinceGib(0.f)
, mTimeSinceMusicGib(0.f)
, mGibCount(0)
, mMusicGibCount(0) {
  for (STrackInfo& track : mRetronomeTracks) {
    track.mManager = this;
  }
  for (STrackInfo& channel : mMIDIChannels) {
    channel.mManager = this;
  }
}

CGibManagerGOC::~CGibManagerGOC() {}

void CGibManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mgr.GameData()->SetGibManagerId(GetUniqueId());
}

void CGibManagerGOC::BeforeThink(CStateManager& mgr, float dt) {
  mTimeSinceGib += dt;
  mTimeSinceMusicGib += dt;
  for (STrackInfo& track : mRetronomeTracks) {
    track.mTime += dt;
    for (SGibRequest& request : track.mRequests) {
      request.mTime += dt;
    }
  }
  for (STrackInfo& channel : mMIDIChannels) {
    channel.mTime += dt;
    for (SGibRequest& request : channel.mRequests) {
      request.mTime += dt;
    }
  }
}

void CGibManagerGOC::Think(CStateManager& mgr, float dt) {
  if (mgr.GetDisplayManager()->GetCameraManager()->IsInCinematicCamera()) {
    // The music doesn't play then.
    for (STrackInfo& track : mRetronomeTracks) {
      if (!track.mRequests.empty()) {
        for (const SGibRequest& request : track.mRequests) {
          RequestGib(request.mId, request.mCallback);
        }
        track.mRequests.clear();
      }
    }
    for (STrackInfo& channel : mMIDIChannels) {
      if (!channel.mRequests.empty()) {
        for (const SGibRequest& request : channel.mRequests) {
          RequestGib(request.mId, request.mCallback);
        }
        channel.mRequests.clear();
      }
    }
  }
  for (auto it = mRequests.begin(); it != mRequests.end() && CanGibNow();) {
    if (mgr.GetObjectManager().GetComponentById(it->mId) != nullptr) {
      it->mCallback(mgr);
      ++mGibCount;
    }
    it = mRequests.erase(it);
  }
}

void CGibManagerGOC::AfterThink(CStateManager& mgr, float dt) {
  if (!mMusicRequests.empty()) {
    for (SGibRequest& request : mMusicRequests) {
      if (mgr.GetObjectManager().GetComponentById(request.mId) != nullptr) {
        request.mCallback(mgr);
      } else {
        --mGibCount;
      }
    }
    mMusicRequests.clear();
    for (STrackInfo& track : mRetronomeTracks) {
      track.mCount = 0;
    }
    for (STrackInfo& channel : mMIDIChannels) {
      channel.mCount = 0;
    }
  }
  if (mGibCount > 0) {
    mTimeSinceGib = 0.f;
    mGibCount = 0;
  }
  if (mMusicGibCount > 0) {
    mTimeSinceMusicGib = 0.f;
    mMusicGibCount = 0;
  }
}

bool CGibManagerGOC::CanGibNow() {
  const SLdrGibManager& properties = Properties< SLdrGibManager >();
  return mGibCount < properties.x8_ && mTimeSinceGib >= properties.xc_;
}

bool CGibManagerGOC::CanMusicGibNow(STrackInfo& track) {
  const SLdrGibManager& properties = Properties< SLdrGibManager >();
  return mMusicGibCount < properties.x10_ && mTimeSinceMusicGib >= properties.x18_ && track.mCount < properties.x14_;
}

void CGibManagerGOC::RequestGib(TUniqueId id, TFunctorR< void, CStateManager& > callback) {
  rstl::reserve_more(mRequests, 1);
  mRequests.emplace_back(SGibRequest(id, callback, rstl::single_ptr< ISlot >(), nullptr, nullptr));
}

void CGibManagerGOC::RequestGibViaRetronome(CStateManager& mgr, TUniqueId id, const SLdrRetronomeCommonOptions& options,
                                            TFunctorR< void, CStateManager& > callback) {
  STrackInfo& track = mRetronomeTracks[options.mTrack];
  rstl::single_ptr< ISlot > connection = mgr.GameData()->ConnectToMusicChannelRetronomeSignal(
      FRetronomeCallback(&track, &STrackInfo::RetronomeEventCallback), NMusicManager::ERetronomeTrack(options.mTrack),
      options.mOffset, NMusicManager::GetRetronomeEventMaskFromScriptData(options.mEvents));
  rstl::reserve_more(track.mRequests, 1);
  track.mRequests.emplace_back(SGibRequest(id, callback, rstl::move(connection), &options, nullptr));
}

void CGibManagerGOC::RequestGibViaMIDI(CStateManager& mgr, TUniqueId id, const SLdrRetronomeMIDIOptions& options,
                                       TFunctorR< void, CStateManager& > callback) {
  STrackInfo& channel = mMIDIChannels[options.mChannel - 1];
  // Whether the note that was just played does.
  bool lastEventFits = false;
  if (!(options.mWaitTime > 0.f) && channel.mLastEvent.GetType() != CMIDIEvent::kT_None) {
    lastEventFits = channel.mTime <= options.mOffset && channel.mLastEvent.GetChannel() == options.mChannel &&
                    NotesMatch(channel.mLastEvent, options) && CanMusicGibNow(channel);
  }
  const bool playing = mgr.MusicManager()->IsPlayingMIDIData();
  if (options.mWaitTime > 0.f || playing ? lastEventFits : CanMusicGibNow(channel)) {
    MusicGibNow(channel, SGibRequest(id, callback, rstl::single_ptr< ISlot >(), nullptr, &options));
  } else {
    rstl::single_ptr< ISlot > connection = mgr.MusicManager()->RegisterMIDIChannelCallback(
        mgr, options.mOffset, options.mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(&channel, &STrackInfo::MidiEventCallback));
    rstl::reserve_more(channel.mRequests, 1);
    channel.mRequests.emplace_back(SGibRequest(id, callback, rstl::move(connection), nullptr, &options));
  }
}

bool CGibManagerGOC::NotesMatch(const CMIDIEvent& event, const SLdrRetronomeMIDIOptions& options) {
  if (event.GetType() == CMIDIEvent::kT_NoteOn) {
    if (!options.mNoteOn) {
      return false;
    }
  } else if (event.GetType() != CMIDIEvent::kT_NoteOff || !options.mNoteOff) {
    return false;
  }
  if (options.mOnlyThoseChannels) {
    const TSLdrVector< int >& channels = options.mChannels;
    if (rstl::find(channels.begin(), channels.end(), event.GetNote().mChannel + 1) == channels.end()) {
      return false;
    }
  }
  if (options.mOnlyThoseKeys) {
    const TSLdrVector< int >& keys = options.mKeys;
    return rstl::find(keys.begin(), keys.end(), int(event.GetNote().mKey)) != keys.end();
  }
  return true;
}

void CGibManagerGOC::MusicGibNow(STrackInfo& track, SGibRequest&& request) {
  ++mMusicGibCount;
  ++track.mCount;
  rstl::reserve_more(mMusicRequests, 1);
  mMusicRequests.emplace_back(rstl::move(request));
}

void CGibManagerGOC::RetronomeEventCallback(STrackInfo& track, NAxal::EEventType event, uint value) {
  const int pulse = NMusicManager::GetRetronomePulseType(event, value);
  for (auto it = track.mRequests.begin(); it != track.mRequests.end() && CanMusicGibNow(track);) {
    if ((NMusicManager::GetRetronomeEventMaskFromScriptData(it->mRetronomeOptions->mEvents) & 1ul << event) != 0 &&
        (!it->mRetronomeOptions->mOnlyThatPulse || pulse == it->mRetronomeOptions->mPulse) && !(it->mTime < 0.5f)) {
      MusicGibNow(track, rstl::move(*it));
      it = track.mRequests.erase(it);
    } else {
      ++it;
    }
  }
}

void CGibManagerGOC::MidiEventCallback(STrackInfo& channel, const CMIDIEvent& event) {
  for (auto it = channel.mRequests.begin(); it != channel.mRequests.end() && CanMusicGibNow(channel);) {
    if (NotesMatch(event, *it->mMIDIOptions) && !(it->mTime < it->mMIDIOptions->mWaitTime)) {
      MusicGibNow(channel, rstl::move(*it));
      it = channel.mRequests.erase(it);
    } else {
      ++it;
    }
  }
}

void CGibManagerGOC::STrackInfo::RetronomeEventCallback(NAxal::EEventType event, uint value,
                                                        const NAxal::SRetronomeBeatSettings& settings) {
  mManager->RetronomeEventCallback(*this, event, value);
  mTime = 0.f;
}

void CGibManagerGOC::STrackInfo::MidiEventCallback(CStateManager& mgr, const CMIDIEvent& event) {
  mManager->MidiEventCallback(*this, event);
  mTime = 0.f;
  if (event.GetType() == CMIDIEvent::kT_NoteOn || event.GetType() == CMIDIEvent::kT_NoteOff) {
    mLastEvent = event;
  }
}

COMPONENT_CONSTRUCT(CGibManagerGOC)
COMPONENT_SIZE(CGibManagerGOC)
