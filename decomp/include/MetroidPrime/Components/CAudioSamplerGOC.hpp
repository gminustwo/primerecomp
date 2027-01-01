#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CAudioSamplerVoice.hpp"
#include "Kyoto/Audio/ISampleBankResource.hpp"
#include "Kyoto/Audio/SAudioSamplerChannelParameters.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrMIDIControllerActionPayload;
struct SLdrMIDINamedControllerActionPayload;
struct SLdrMIDINoteActionPayload;
struct SLdrMIDIValueOverride;
struct SLdrRealActionPayload;
class CMIDIEvent;

class CAudioSamplerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioSamplerGOC);

  CAudioSamplerGOC(SGOComponentInfo& info);
  ~CAudioSamplerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_AllNotesOff(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetVelocityOverride(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIValueOverride& payload);
  void OnAction_NamedControllerChange(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDINamedControllerActionPayload& payload);
  void OnAction_SetExpressionOverride(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIValueOverride& payload);
  void OnAction_NoteOff(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDINoteActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetSonemeOverride(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIValueOverride& payload);
  void OnAction_SetPitchWheel(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_ControllerChange(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIControllerActionPayload& payload);
  void OnAction_ResetControllers(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NoteOn(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDINoteActionPayload& payload);

  // Plays a note; returns how many sounds that makes.
  int NoteOn(const CStateManager& mgr, const CAudioMIDI::SNote& note, TUniqueId source);
  void NoteOff(const CAudioMIDI::SNote& note);
  void SetCC(EControllerMessage message, uint value);
  void SetPitchWheel(float pitch);
  void SetMuted(bool muted);
  void SetVolume(float volume);
  void SetPan(float pan);
  void SetSurroundPan(float pan);
  void AcceptMIDIEvent(CStateManager& mgr, const CMIDIEvent& event, TUniqueId id);

  void Think(CStateManager& mgr, float dt);
  bool ShouldThink() const;
  void StopAllVoices();
  void ForceStopAllVoices();
  bool HasPlayingSounds() const;
  bool HasPlayingNotes() const;
  uint AdjustNoteNumber(int key) const;
  float GetSamplerVolume() const;

private:
  typedef rstl::vector< CAudioSamplerVoice > TVoices;
  struct SBank {
    float mVolume; // in decibels
    const ISampleBankResource* mBank;
  };

  void LoadInternalSampleBanks();
  void UpdateSampleBankList(CStateManager& mgr);
  TVoices& VoiceVectorForKey(uint key);
  void ForceStopVoices(TVoices& voices);
  void StopVoices(TVoices& voices);
  void DampenVoices(TVoices& voices);
  void SustainVoices(TVoices& voices);
  void UpdateVoicesPitch(TVoices& voices);
  void PlayNote3D(TVoices& voices, const CAudioMIDI::SNote& note, const CGameObjectComponent* source, uint x4,
                  uint x8) const;
  void PlayNote2D(TVoices& voices, const CAudioMIDI::SNote& note, const CGameObjectComponent* source, uint x4,
                  uint x8) const;
  inline void UpdateThinkSlot() { mThinkSlot.SetActive(ShouldThink()); }

  TFrameSignal::slot mThinkSlot;
  rstl::vector< SBank > mBanks;
  rstl::vector< rstl::optional_object< TLockedToken< ISampleBankResource > > > mInternalBanks;
  SAudioSamplerChannelParameters mParameters;
  TVoices mFadingVoices; // stopped or sustained, but still to be heard
  struct TKeyedVoices : rstl::key_value_vector< uint, TVoices > {}; // the constructor clears all its bytes
  TKeyedVoices mVoices; // by key
  int mVelocityOverride; // -1: none
  int mSonemeOverride;
  int mExpressionOverride;
};
CHECK_SIZEOF(CAudioSamplerGOC, 0x240);
