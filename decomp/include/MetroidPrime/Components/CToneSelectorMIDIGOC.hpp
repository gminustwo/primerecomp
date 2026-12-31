#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IToneSelectorGOC.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrMIDIChannelActionPayload;
struct SLdrMIDIValueOverride;

class CMIDIEvent;

class CToneSelectorMIDIGOC : public IToneSelectorGOC {
public:
  COMPONENT_CASTS(CToneSelectorMIDIGOC);

  CToneSelectorMIDIGOC(SGOComponentInfo& info);
  ~CToneSelectorMIDIGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ReleaseLastNote(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SendCurrentNote(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PortamentoNextNote(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EndNotesPlaying(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SendCurrentNoteIfNotPlaying(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SendCurrentNoteUsingSoneme(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIValueOverride& payload);
  void OnAction_SetChannel(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIChannelActionPayload& payload);
  void OnAction_BeginNotesPlaying(CStateManager& mgr, const CScriptMsg& msg);

  SToneSelection GetToneSelection(const CStateManager& mgr, int index) const override;

  void Think(CStateManager& mgr, float dt);

  void AttachMIDI(CStateManager& mgr);
  void DetachMIDI();
  void CancelCurrentNote(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void RestartNoteCutoffTimer();
  NScriptMsg::SOriginator GetOriginator(const CStateManager& mgr, const CScriptMsg& msg) const;
  void SendSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event);
  void SelectCurrentNote(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void ReleaseLastNote(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void SendMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event);
  void SelectCurrentSoneme(CStateManager& mgr, const NScriptMsg::SOriginator& originator, int soneme);
  CAudioMIDI::SNote GetSelectedNote(const CStateManager& mgr) const;
  void OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event);
  void OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event);

private:
  // The names are guesses.
  enum EState : int { kS_Playing, kS_Stopped };

  TFrameSignal::slot mThinkSlot;
  NMIDIResponderUtil::CResponderList mResponders;
  rstl::vector< TUniqueId > mTransmitters;
  rstl::single_ptr< ISlot > mChannelConnection;
  rstl::single_ptr< ISlot > mSystemConnection;
  int mChannel;
  CAudioMIDI::SNote mNote; // the last one of the song
  CAudioMIDI::SNote mPlayingNote;
  bool mIsPlaying;
  float mStopTime; // when it was last released
  uchar mSoneme;   // which part of a voice, from the song
  float mCutoffTime;
  EState mState;
};
CHECK_SIZEOF(CToneSelectorMIDIGOC, 0x100);
