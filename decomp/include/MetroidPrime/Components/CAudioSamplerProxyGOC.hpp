#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrMIDIControllerActionPayload;
struct SLdrMIDINoteActionPayload;
class CMIDIEvent;
class ISlot;

// Plays the notes that it is sent, or those of a channel of the music, on the audio manager's sampler. The names of the
// fields are guesses.
class CAudioSamplerProxyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioSamplerProxyGOC);

  CAudioSamplerProxyGOC(SGOComponentInfo& info);
  ~CAudioSamplerProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_AllNotesOff(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NoteOn(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDINoteActionPayload& payload);
  void OnAction_ResetControllers(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NoteOff(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDINoteActionPayload& payload);
  void OnAction_ControllerChange(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIControllerActionPayload& payload);
  void PlayNote(const CAudioMIDI::SNote& note);

  static NScriptMsg::EScriptAction GetNoteOnAction();
  static NScriptMsg::EScriptAction GetNoteOffAction();
  static NScriptMsg::EScriptAction GetControllerChangeAction();

  void EstablishMIDICallback(CStateManager& mgr);
  uint AdjustNoteNumber(uint note) const;
  uint AdjustChannel(uint channel) const;
  void StopNote(const CAudioMIDI::SNote& note);
  void OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event);

private:
  rstl::single_ptr< ISlot > mCallback;
};
CHECK_SIZEOF(CAudioSamplerProxyGOC, 0x80);
