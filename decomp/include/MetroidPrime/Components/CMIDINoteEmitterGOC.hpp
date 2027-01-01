#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "types.h"

// // Plays one note, as if it came from a song.
class CMIDINoteEmitterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMIDINoteEmitterGOC);

  CMIDINoteEmitterGOC(SGOComponentInfo& info);
  ~CMIDINoteEmitterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SendNoteOn(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SendNoteOff(CStateManager& mgr, const CScriptMsg& msg);

  void CacheScriptData();

private:
  NMIDIResponderUtil::CResponderList mResponders;
  CAudioMIDI::SNote mNote;
};
CHECK_SIZEOF(CMIDINoteEmitterGOC, 0x80);
