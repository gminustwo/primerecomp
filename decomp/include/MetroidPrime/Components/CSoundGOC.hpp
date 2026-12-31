#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CRetronomeRecorder.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CMIDIEvent;
class CAudioSoundEffect;

class CSoundGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSoundGOC);

  CSoundGOC(SGOComponentInfo& info);
  ~CSoundGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_PlayImmediate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Mute(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnMute(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleMute(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayAtStartTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);

  void Think(CStateManager& mgr, float dt);
  void UpdateEffects(const CStateManager& mgr, float dt);

  static NScriptMsg::EScriptEvent GetSoundStartedEvent();
  static NScriptMsg::EScriptEvent GetSoundCompletedEvent();
  void StartListeningToBeats(CStateManager& mgr);
  CTransform4f CalculateTransformWithOffset() const;
  void FindAllLinkedObjects(CStateManager& mgr);
  void UpdateThinkHandle();
  void StopSound(CStateManager& mgr);
  bool HasDeleter() const;
  void StopListeningToBeats(CStateManager& mgr);
  void UpdateEffectsHandle();
  void RequestPlaySound(CStateManager& mgr);
  void PlaySound(CStateManager& mgr, float startTime);
  void DisposeOfCurrentSound(CStateManager& mgr);
  void SweepDecayedSounds(CStateManager& mgr);
  void ProcessAmbientVolumeRegions(CStateManager& mgr);
  bool AllowAmbientRegions() const;
  void UpdateAmbientVolumeRegionWithCamera();
  void UpdateAmbientRegionVolume();
  CAudioHandle GetAudioHandle() const;
  void SetVolume(float volume);
  void SetPitchBend(float bend);
  void SetVoiceFilter(const NAxal::SFilterSettings& filter);
  void StartSound(float startTime);
  rstl::single_ptr< ISlot > ConnectToRetronomeSignal(FRetronomeCallback callback, float offset, ulong eventTypes);
  static int ModulateByMusicVolume(int volume);
  bool HasTransformation() const;
  void OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event);

private:
  // The names are guesses.
  inline bool IsPlayingOrDecaying() const { return mHandle.IsValid() || !mDecayingSounds.empty(); }
  inline bool ShouldThink() const {
    return (mHandle.IsValid() || mRecorder.HasListeners() || !mRegions.empty() || !mDecayingSounds.empty() || mWaiting) &&
           IsReallyActive();
  }

  TFrameSignal::slot mThinkSlot;
  TRenderFrameSignal::slot mUpdateEffectsSlot;
  CRetronomeRecorder mRecorder;
  rstl::reserved_vector< NAxal::SAcousticBounds, 3 > mRegions; // where the sound can be heard
  const NAxal::SAcousticBounds* mCurrentRegion;                // which one the camera is in, or null
  CAudioHandle mHandle;
  float mVolume;
  float mRegionVolume;
  CTransform4f mLastTransform;
  float mDelay; // until it starts on its own
  rstl::growable_reserved_vector< CAudioHandle, 8 > mDecayingSounds; // still heard, but no longer the current one
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mSound;
  CRandom16 mRandom;
  bool mLooped : 1;
  bool mWaiting : 1;
  bool mGenerated : 1; // deletes itself in the end
  bool mListenLater : 1; // to the beat, once the sound has started
  bool mStartWhenActive : 1;
  bool mWaitsForFirstBeat : 1;
  ushort mBeatsLeft;
  ushort mBeatsCounted;
  rstl::single_ptr< ISlot > mBeatConnection;
  char x348_[0x38]; // this class doesn't use it
};
CHECK_SIZEOF(CSoundGOC, 0x380);
