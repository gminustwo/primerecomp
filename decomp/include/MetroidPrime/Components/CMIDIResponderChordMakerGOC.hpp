#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IMIDIResponderGOC.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "types.h"

struct SLdrChordIntervalEntry;

class CMIDIResponderChordMakerGOC : public IMIDIResponderGOC {
public:
  COMPONENT_CASTS(CMIDIResponderChordMakerGOC);

  CMIDIResponderChordMakerGOC(SGOComponentInfo& info);
  ~CMIDIResponderChordMakerGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void Enter(CStateManager& mgr, TUniqueId id) override;
  void Leave(CStateManager& mgr, TUniqueId id) override;
  void ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) override;
  void ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) override;
  void ProcessMetaMessages(CStateManager& mgr, TUniqueId id, const CAudioMIDI::CMetaMessage& message) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReleaseChord(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg);

  bool AcceptingNotes() const;

  void StartChord(CStateManager& mgr, const CMIDIEvent& event);

  void StopChord(CStateManager& mgr, const CMIDIEvent& event);

  void StopCurrentChord(CStateManager& mgr);

  CAudioMIDI::SNote NoteFromInterval(const SLdrChordIntervalEntry& interval) const;

private:
  inline bool HasChord() const { return mNote.mChannel != 0xff; }

  NMIDIResponderUtil::CResponderList mResponders;
  bool mEnabled;
  CAudioMIDI::SNote mNote; // the one the chord is built on
  uint mSequence;
};
CHECK_SIZEOF(CMIDIResponderChordMakerGOC, 0x80);
