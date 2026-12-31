#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrMIDIChannelActionPayload;

class CMIDIRetronomeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMIDIRetronomeGOC);

  CMIDIRetronomeGOC(SGOComponentInfo& info);
  ~CMIDIRetronomeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetChannel(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIChannelActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void StartListening(CStateManager& mgr);
  void StopListening(CStateManager& mgr);
  void OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event);
  void OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event);
  void OnNoteEvent(CStateManager& mgr, NScriptMsg::EScriptEvent event, const CAudioMIDI::SNote& note);
  void OnCC(CStateManager& mgr, uchar channel, uchar controller, uint value);
  void OnMIDIRhythmEvent(CStateManager& mgr, const CMIDIEvent& event);
  NScriptMsg::EScriptEvent GetConditionalEvent(NScriptMsg::EScriptEvent event) const;

private:
  NMIDIResponderUtil::CResponderList mResponders;
  uint mChannel; // none is all of them
  rstl::single_ptr< ISlot > mChannelConnection;
  rstl::single_ptr< ISlot > mSystemConnection;
};
CHECK_SIZEOF(CMIDIRetronomeGOC, 0x80);
