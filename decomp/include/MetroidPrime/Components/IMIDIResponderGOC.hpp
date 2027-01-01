#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CMIDIEvent;

// Gets the notes and beats of a playing song, and may pass them on to others.
class IMIDIResponderGOC : public CGameObjectComponent {
public:
  inline IMIDIResponderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IMIDIResponderGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;

  virtual void Enter(CStateManager& mgr, TUniqueId id);
  virtual void Leave(CStateManager& mgr, TUniqueId id);
  virtual void ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) = 0;
  virtual void ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) = 0;
  virtual void ProcessMetaMessages(CStateManager& mgr, TUniqueId id, const CAudioMIDI::CMetaMessage& message);
};
